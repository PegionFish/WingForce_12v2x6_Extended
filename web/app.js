// WingForce 12V-2X6 Extended WebUI — vanilla JS SPA, no external libraries, offline-capable.
'use strict';
(function () {
const API = '/api/v1';
const WS_URL = (location.protocol === 'https:' ? 'wss' : 'ws') + '://' + location.host + '/api/v1/ws';
const WS_BACKOFF_MS = [1000, 2000, 4000, 8000, 16000, 30000];
const STATUS_POLL_MS = 5000, TELEMETRY_POLL_MS = 1000, OTA_MAX_BYTES = 3342336; 
const TABS = ['dashboard', 'history', 'config', 'test', 'ota', 'network'];
const CH_COLORS = ['#4fc3f7', '#ffb74d', '#81c784', '#e57373', '#ba68c8', '#f06292'];
const CONFIG_FIELD_KEYS = ['ScreenRotation', 'ShuntResistance', 'CurrCorrectRate', 'FanControlType', 'FanOnTMP',
'AlarmTMP', 'AlarmCurrent', 'AlarmTimeOut', 'ProtectionCurr', 'ProtectionTMP',
'sampling_profile', 'wifi_ssid', 'wifi_password', 'ap_always', 'ntp_enabled', 'mqtt_enabled'];
const EVENT_LABELS = { warning_on: '报警触发', warning_off: '报警解除', protection_on: '保护触发', protection_off: '保护解除',
sensor_fault: '传感器故障', sensor_recovered: '传感器恢复', fan_on: '风扇开启', fan_off: '风扇关闭', ota_state: 'OTA 状态变化' };
const WIFI_ERRORS = [
['WIFI_NO_AP_FOUND', '扫描不到目标 SSID', '确认是 2.4 GHz；确认未隐藏；靠近路由器'],
['WIFI_AUTH_FAIL', '密码错误 / 加密方式不匹配', '重新输入；确认 WPA2-PSK（WPA3-only 未验证）'],
['WIFI_DHCP_TIMEOUT', '关联成功但拿不到 IP', '检查路由器 DHCP；检查 MAC 过滤'],
['WIFI_CONNECT_TIMEOUT', '关联超时', '信号弱；改信道；靠近路由器'],
['WIFI_SCAN_BUSY', '扫描正在进行', '等待 2–5 s 后重试'],
['WIFI_AP_WINDOW_EXPIRED', '配网窗口已关闭', '重新上电或串口 WF:PROVISION'],
['WIFI_STORAGE_FAILED', 'NVS 写入失败', '检查 NVS 分区；重试'],
['WIFI_INTERNAL', '未预期错误', '记录串口日志后重试']
];
const WIFI_ERROR_HELP = {};
WIFI_ERRORS.forEach((a) => { WIFI_ERROR_HELP[a[0]] = { meaning: a[1], hint: a[2] }; });
const OTA_ERROR_HINTS = {
INVALID_IMAGE: '镜像头非法或不是本芯片固件', OTA_BUSY: '已有上传在进行', PAYLOAD_TOO_LARGE: '超过分区上限 3,342,336 B',
UNSUPPORTED_MEDIA_TYPE: '需 multipart/form-data（字段 firmware）', OTA_WRITE_FAILED: 'Update 写入失败，见 error.detail',
OTA_UNAVAILABLE: 'Update.begin() 失败 / 无可用目标分区', TOO_MANY_REQUESTS: '触发限流，稍后重试'
};
const state = {
tab: 'dashboard', status: null, statusBusy: false, statusProblem: null, lastStatusProblemCode: null, statusTimer: null,
telemetry: null, telemetryBusy: false, telemetryError: null, telemetryPollTimer: null, events: [], lastUptimeMs: 0,
ws: null, wsConnected: false, wsAttempt: 0, wsTimer: null, wsHello: null,
configLoaded: false, configOriginal: null, configBusy: false, configCooldownUntil: 0,
history: { samples: [], loaded: false, busy: false, sig: '', pendingAuto: false },
actionBusy: false, actionCooldownUntil: 0,
wifiBusy: false, wifiPending: null,
scanBusy: false, scanCooldownUntil: 0, scanCooldownTimer: null,
otaUploading: false, otaState: null, otaPollTimer: null, otaPollCount: 0, otaPollFails: 0
};
function $(sel, root) { return (root || document).querySelector(sel); }
function setText(selOrEl, text) { const el = typeof selOrEl === 'string' ? $(selOrEl) : selOrEl; if (el) el.textContent = text; }
function num(v, dec) { if (v === null || v === undefined || v === '') return '—'; const n = Number(v); return Number.isFinite(n) ? n.toFixed(dec) : '—'; }
function byteLen(s) { try { return new TextEncoder().encode(s).length; } catch (e) { return unescape(encodeURIComponent(s)).length; } }
function formatUptime(ms) {
if (!Number.isFinite(ms) || ms < 0) return '—';
let s = Math.floor(ms / 1000), d = Math.floor(s / 86400); s %= 86400;
const h = Math.floor(s / 3600); s %= 3600; const m = Math.floor(s / 60); s %= 60;
const p = [];
if (d) p.push(d + ' 天');
if (h || d) p.push(h + ' 时');
if (m || h || d) p.push(m + ' 分');
p.push(s + ' 秒');
return p.join(' ');
}
function makeError(status, statusText, body) {
const e = { status: status || 0, code: 'HTTP_' + (status || 0), message: statusText || '', field: null, detail: null };
const er = body && body.error;
if (er && typeof er === 'object') {
if (er.code) e.code = String(er.code);
if (er.message) e.message = String(er.message);
if (er.field) e.field = String(er.field);
if (er.detail !== undefined && er.detail !== null) e.detail = typeof er.detail === 'string' ? er.detail : JSON.stringify(er.detail);
}
return e;
}
function errString(err) {
if (!err) return '未知错误';
const code = err.code || 'UNKNOWN';
let s = code;
if (err.status && code !== ('HTTP_' + err.status)) s += ' · HTTP ' + err.status;
if (err.message) s += '：' + err.message;
if (err.field) s += ' [field: ' + err.field + ']';
if (err.detail) s += ' — ' + err.detail;
return s;
}
async function apiJson(path, options) {
let res;
try { res = await fetch(API + path, options || {}); }
catch (e) {
return { ok: false, status: 0, body: null, error: { status: 0, code: 'NETWORK_ERROR', message: '无法连接设备（' + (e && e.message ? e.message : 'network error') + '）', field: null, detail: null } };
}
let body = null;
const text = await res.text().catch(() => '');
if (text) { try { body = JSON.parse(text); } catch (e) { body = null; } }
if (res.ok) return { ok: true, status: res.status, data: body, body: body };
return { ok: false, status: res.status, error: makeError(res.status, res.statusText, body), body: body };
}
function toast(text, cls, ms) {
const root = $('#toasts');
if (!root) return;
const el = document.createElement('div');
el.className = 'toast ' + (cls || 'info');
el.textContent = text;
el.title = '点击关闭';
el.addEventListener('click', () => { if (el.parentNode) el.parentNode.removeChild(el); });
root.appendChild(el);
while (root.children.length > 5) root.removeChild(root.firstChild);
setTimeout(() => { if (el.parentNode) el.parentNode.removeChild(el); }, ms || 4500);
}
function pushEvent(text, level) {
state.events.unshift({ text: text, level: level || 'info' });
if (state.events.length > 40) state.events.pop();
renderEvents();
}
function renderEvents() {
const root = $('#d-events');
if (!root) return;
root.textContent = '';
if (!state.events.length) { root.textContent = '暂无事件'; return; }
state.events.forEach((ev) => {
const div = document.createElement('div');
div.className = 'ev ev-' + (ev.level || 'info');
div.textContent = ev.text;
root.appendChild(div);
});
}
function eventLevel(name) {
if (name === 'protection_on' || name === 'sensor_fault') return 'err';
if (name === 'warning_on' || name === 'warning_off' || name === 'protection_off') return 'warn';
if (name === 'sensor_recovered' || name === 'fan_off') return 'ok';
return 'info';
}
function registerServiceWorker() {
if (!('serviceWorker' in navigator)) return;
const go = () => { navigator.serviceWorker.register('/sw.js').catch(() => {  }); };
if (document.readyState === 'complete') go(); else window.addEventListener('load', go);
}
function setConn(text, cls) {
const el = $('#conn-indicator');
if (el) { el.textContent = text; el.className = 'conn' + (cls ? ' ' + cls : ''); }
setText('#d-stream-mode', state.wsConnected ? '· WS 实时推送（telemetry 与 GET /telemetry 同构）' : '· 轮询 /telemetry 1s（WS 断开回退）');
}
function wsConnect() {
if (typeof WebSocket === 'undefined') { setConn('不支持 WebSocket · 轮询模式', 'warn'); startTelemetryPolling(); return; }
let ws;
try { ws = new WebSocket(WS_URL); } catch (e) { scheduleWsReconnect(); return; }
state.ws = ws;
setConn('WS 连接中…', 'warn');
ws.onopen = () => {
if (state.ws !== ws) return;
state.wsConnected = true; state.wsAttempt = 0;
stopTelemetryPolling();
setConn('WS 已连接', 'ok');
};
ws.onmessage = (ev) => handleWsMessage(ev.data);
ws.onerror = () => { try { ws.close(); } catch (e) {  } };
ws.onclose = () => {
if (state.ws !== ws) return;
state.ws = null; state.wsConnected = false;
startTelemetryPolling();
scheduleWsReconnect();
};
}
function scheduleWsReconnect() {
if (state.wsTimer) return;
const base = WS_BACKOFF_MS[Math.min(state.wsAttempt, WS_BACKOFF_MS.length - 1)];
state.wsAttempt++;
const delay = Math.round(base * (0.8 + Math.random() * 0.4)); 
setConn('WS 断开 · ' + (delay / 1000).toFixed(1) + 's 后重连（轮询模式）', 'warn');
state.wsTimer = setTimeout(() => { state.wsTimer = null; wsConnect(); }, delay);
}
function handleWsMessage(raw) {
let d;
try { d = JSON.parse(raw); } catch (e) { return; }
if (!d || typeof d !== 'object') return;
if (d.type === 'hello') onWsHello(d);
else if (d.type === 'telemetry') handleTelemetry(d);
else if (d.type === 'event') onWsEvent(d);
else if (d.type === 'error') onWsError(d);
}
function onWsHello(d) {
state.wsHello = d;
const up = Number(d.uptime_ms);
if (Number.isFinite(up)) {
if (state.lastUptimeMs && up + 5000 < state.lastUptimeMs) {
toast('检测到设备重启（uptime_ms 回退）；历史缓冲已重置', 'warn');
state.history.loaded = false; state.history.samples = []; state.otaState = null;
kickStatus();
}
state.lastUptimeMs = up;
}
setConn('WS 已连接' + (d.rate_hz !== undefined ? ' · 推送 ' + d.rate_hz + ' Hz' : ''), 'ok');
}
function onWsEvent(d) {
const name = String(d.event || 'event');
let text = '[' + (d.uptime_ms !== undefined ? (Number(d.uptime_ms) / 1000).toFixed(1) + ' s' : '--') + '] ' + (EVENT_LABELS[name] || name);
if (d.seq !== undefined) text += ' · seq ' + d.seq;
if (d.detail !== undefined && d.detail !== null) {
let detail = '';
try { detail = typeof d.detail === 'string' ? d.detail : JSON.stringify(d.detail); } catch (e) { detail = String(d.detail); }
if (detail.length > 140) detail = detail.slice(0, 140) + '…';
if (detail) text += ' · ' + detail;
}
const level = eventLevel(name);
pushEvent(text, level);
if (['protection_on', 'warning_on', 'sensor_fault', 'protection_off', 'warning_off', 'sensor_recovered'].indexOf(name) >= 0) {
toast(text, level === 'err' ? 'err' : (level === 'warn' ? 'warn' : 'ok'), 6000);
}
if (name === 'ota_state' && state.tab === 'ota') refreshOtaState();
kickStatus();
}
function onWsError(d) {
const e = (d && d.error) || {};
const text = 'WS 错误：' + (e.code || 'UNKNOWN') + (e.message ? ' — ' + e.message : '');
pushEvent(text, 'err');
toast(text, 'err', 5000);
}
function startTelemetryPolling() {
if (state.telemetryPollTimer) return;
fetchTelemetryOnce();
state.telemetryPollTimer = setInterval(fetchTelemetryOnce, TELEMETRY_POLL_MS);
setText('#d-stream-mode', '· 轮询 /telemetry 1s（WS 断开回退）');
}
function stopTelemetryPolling() {
if (state.telemetryPollTimer) { clearInterval(state.telemetryPollTimer); state.telemetryPollTimer = null; }
state.telemetryError = null;
renderTelemetryMeta();
}
async function fetchTelemetryOnce() {
if (state.telemetryBusy) return;
state.telemetryBusy = true;
try {
const r = await apiJson('/telemetry', { cache: 'no-store' });
if (r.ok && r.data) { state.telemetryError = null; handleTelemetry(r.data); }
else { state.telemetryError = r.error; renderTelemetryMeta(); }
} finally { state.telemetryBusy = false; }
}
function handleTelemetry(d) {
if (!d || typeof d !== 'object') return;
const up = Number(d.uptime_ms);
if (Number.isFinite(up)) {
if (state.lastUptimeMs && up + 5000 < state.lastUptimeMs) {
toast('检测到设备重启（uptime_ms 回退）；历史缓冲已重置', 'warn');
state.history.loaded = false; state.history.samples = []; state.otaState = null;
kickStatus();
}
state.lastUptimeMs = up;
}
state.telemetry = d; state.telemetryError = null;
renderTelemetry(d); renderTelemetryMeta(); updateBanner();
}
function renderTelemetry(t) {
const chs = Array.isArray(t.channels) ? t.channels : [];
for (let i = 0; i < 6; i++) {
const n = i + 1;
let ch = chs[i] || null;
if (ch && ch.ch !== undefined && ch.ch !== n) { const f = chs.find((c) => c && c.ch === n); if (f) ch = f; }
const card = $('#ch-card-' + n), badge = $('#ch-valid-' + n);
if (!ch) {
setText('#ch-v-' + n, '—'); setText('#ch-i-' + n, '—'); setText('#ch-p-' + n, '—');
if (badge) { badge.textContent = '无数据'; badge.className = 'badge muted'; }
if (card) card.classList.add('invalid');
continue;
}
const valid = ch.valid !== false;
setText('#ch-v-' + n, num(ch.v, 3)); setText('#ch-i-' + n, num(ch.i, 3)); setText('#ch-p-' + n, num(ch.p, 2));
if (badge) { badge.textContent = valid ? '有效' : '无效'; badge.className = 'badge ' + (valid ? 'ok' : 'bad'); }
if (card) card.classList.toggle('invalid', !valid);
}
setText('#d-total', num(t.total_power_w, 2));
setText('#d-cable', num(t.cable_temp_c, 3));
setText('#d-board', num(t.board_temp_c, 3));
setText('#test-telemetry', 'seq ' + (t.seq !== undefined ? t.seq : '—') + ' · uptime ' + (t.uptime_ms !== undefined ? t.uptime_ms : '—') +
' ms · profile ' + (t.profile || '—') + ' · sense_cut ' + (t.sense_cut ? 'true' : 'false'));
}
function renderTelemetryMeta() {
if (state.telemetryError) {
const e = state.telemetryError;
let msg = '遥测获取失败：' + errString(e);
if (e.code === 'SENSOR_UNAVAILABLE') msg += '（全部传感器离线；不会自动切断 SENSE）';
else if (e.code === 'TOO_MANY_REQUESTS') msg += '（触发限流）';
setText('#d-meta', msg);
return;
}
const t = state.telemetry;
if (!t) { setText('#d-meta', '等待遥测数据…'); setText('#d-quality', '—'); return; }
setText('#d-meta', 'seq ' + (t.seq !== undefined ? t.seq : '—') + ' · profile ' + (t.profile || '—') + ' · uptime ' +
(t.uptime_ms !== undefined ? t.uptime_ms : '—') + ' ms · temp_age_ms ' + (t.temp_age_ms !== undefined ? t.temp_age_ms : '—'));
setText('#d-quality', '通道偏斜 skew_ms ' + (t.skew_ms !== undefined ? t.skew_ms : '—') + ' · sense_cut ' + (t.sense_cut ? 'true' : 'false') +
' · 温度 cable ' + num(t.cable_temp_c, 3) + ' / board ' + num(t.board_temp_c, 3) + ' °C');
}
function statusInterval() { return state.tab === 'test' ? 1000 : (state.wifiPending ? 1500 : STATUS_POLL_MS); }
function scheduleStatus(delayMs) {
if (state.statusTimer) { clearTimeout(state.statusTimer); state.statusTimer = null; }
const wait = delayMs === undefined ? statusInterval() : delayMs;
state.statusTimer = setTimeout(async () => {
state.statusTimer = null;
await refreshStatus();
if (!state.statusTimer) scheduleStatus();
}, wait);
}
function kickStatus() { scheduleStatus(0); }
function setStatusProblem(err) {
state.statusProblem = err;
const el = $('#d-status-note');
if (el) {
if (err) {
el.textContent = '状态轮询失败：' + errString(err) + (err.code === 'NETWORK_ERROR' ? '（设备可能重启/切换网络）' : '');
el.className = 'alert warn'; el.hidden = false;
} else { el.hidden = true; el.textContent = ''; }
}
const code = err ? err.code : null;
if (code !== state.lastStatusProblemCode) {
state.lastStatusProblemCode = code;
if (err && code !== 'NETWORK_ERROR') toast('状态轮询错误：' + code + (err.message ? ' — ' + err.message : ''), 'warn');
}
}
function clearStatusProblem() {
state.statusProblem = null; state.lastStatusProblemCode = null;
const el = $('#d-status-note');
if (el) { el.hidden = true; el.textContent = ''; }
}
async function refreshStatus() {
if (state.statusBusy) return false;
state.statusBusy = true;
try {
const r = await apiJson('/status', { cache: 'no-store' });
if (r.ok && r.data && typeof r.data === 'object') {
state.status = r.data; clearStatusProblem(); renderStatus();
return true;
}
if (r.status === 503 && r.body && typeof r.body === 'object') {
const st = (r.body.status && typeof r.body.status === 'object') ? r.body.status
: ((r.body.sampling || r.body.wifi || r.body.alarm) ? r.body : null);
if (st) { state.status = st; renderStatus(); }
setStatusProblem(r.error);
return !!st;
}
setStatusProblem(r.error);
if (state.wifiPending && r.error && r.error.code === 'NETWORK_ERROR') {
setText('#wifi-state', '无法访问设备（可能已离开当前热点，等待切换网络）…');
showWifiMessage('info', '无法访问设备（可能已切换网络/正在重启）：配网成功后设备会离开当前热点，请手机/电脑切回原 WiFi，再访问屏幕/IP 显示的地址。');
renderWifiPendingBox();
}
return false;
} finally { state.statusBusy = false; }
}
function renderStatus() {
const st = state.status;
if (!st || typeof st !== 'object') return;
updateBanner();
renderDashboardStatus(st);
renderTestStatus(st);
renderNetworkStatus(st);
renderOtaInfo(st);
renderHistoryInfo(st);
renderConfigProfileLocks(st);
handleWifiPending();
if (state.tab === 'history' && state.history.pendingAuto && state.status && !state.history.loaded && !state.history.busy) {
state.history.pendingAuto = false;
loadHistory();
}
}
function updateBanner() {
const st = state.status || {}, a = st.alarm || {}, sensors = st.sensors || {}, t = state.telemetry || {};
const el = $('#banner');
if (!el) return;
const protection = !!(a.protection || a.sense_cut || t.sense_cut);
const warning = !!(a.warning || a.test_warning || sensors.fault || Number(a.warning_count) > 0);
if (protection) {
const p = [];
if (a.protection) p.push('保护已触发');
if (a.sense_cut || t.sense_cut) p.push('SENSE 已切断（GPIO8 LOW）');
if (a.test_protection) p.push('保护测试开启');
el.className = 'banner red';
el.textContent = '⛔ ' + p.join(' · ') + ' — 数据已冻结（/telemetry 保持最后一条）。请到「保护测试」页执行 release_protection 解除保护。';
el.hidden = false;
} else if (warning) {
const p = [];
if (a.warning) p.push('报警中' + (a.warning_count !== undefined ? '（warning_count=' + a.warning_count + '）' : ''));
if (sensors.fault) p.push('传感器故障（不自动切断 SENSE）');
if (a.test_warning) p.push('报警测试开启');
el.className = 'banner orange';
el.textContent = '⚠ ' + p.join(' · ') + ' — 请检查传感器 / 阈值；保护未触发。';
el.hidden = false;
} else { el.hidden = true; el.textContent = ''; el.className = 'banner'; }
}
function renderDashboardStatus(st) {
const fan = st.fan || {}, modeNames = { 0: '自动', 1: '常关', 2: '常开' };
setText('#d-fan', (fan.on ? '开启（转动中）' : '关闭') + ' · 模式：' + (modeNames[fan.mode] !== undefined ? modeNames[fan.mode] : ('mode=' + fan.mode)));
const smp = st.sampling || {};
let sText = (smp.profile || '—') + ' · 目标 ' + num(smp.target_hz, 1) + ' Hz · 实测 ' + num(smp.measured_hz, 1) + ' Hz · I2C ' +
(smp.i2c_hz !== undefined ? smp.i2c_hz : '—') + ' Hz';
if (smp.mode) sText += ' · ' + smp.mode;
if (Array.isArray(smp.unlocked_profiles)) sText += ' · 已解锁 [' + smp.unlocked_profiles.join(', ') + ']';
setText('#d-sampling', sText);
renderAlarmChips(st.alarm || {});
const sn = st.sensors || {};
const parts = [['INA3221 0x40', sn.ina3221_0x40], ['INA3221 0x41', sn.ina3221_0x41], ['TMP117 0x49 Cable', sn.tmp117_0x49], ['TMP117 0x48 Board', sn.tmp117_0x48]]
.map(([name, on]) => name + ' ' + (on ? '在线' : '离线'));
setText('#d-sensors', parts.join(' · ') + ' · fault=' + (sn.fault ? 'true（只报警，不切 SENSE）' : 'false'));
setText('#d-uptime', formatUptime(Number(st.uptime_ms)) + (st.uptime_ms !== undefined ? '（uptime_ms=' + st.uptime_ms + '）' : ''));
const fw = st.firmware || {};
setText('#d-firmware', (fw.version || '—') + ' · build ' + (fw.build || '—') + ' · Arduino ' + (fw.arduino || '—') + ' · IDF ' + (fw.idf || '—'));
const w = st.wifi || {};
setText('#d-wifi', 'mode ' + (w.mode || '—') + ' · ' + (w.connected ? '已连接' : '未连接') + ' · SSID ' + (w.ssid || '—') +
' · IP ' + (w.ip || '—') + ' · RSSI ' + (w.rssi_dbm === null || w.rssi_dbm === undefined ? '—' : w.rssi_dbm + ' dBm') +
' · auth ' + (w.auth || '—') + ' · mDNS ' + (w.mdns || '—'));
const dv = st.device || {};
setText('#d-device', (dv.chip || '—') +
' · Flash ' + (dv.flash_bytes !== undefined ? dv.flash_bytes + ' B' : '—') +
' · PSRAM ' + (dv.psram_bytes !== undefined ? dv.psram_bytes + ' B' : '—') +
' · FreeHeap ' + (dv.free_heap_bytes !== undefined ? dv.free_heap_bytes + ' B' : '—') +
' · Sketch ' + (dv.sketch_bytes !== undefined ? dv.sketch_bytes + ' B' : '—'));
}
function renderAlarmChips(a) {
const root = $('#d-alarm');
if (!root) return;
root.textContent = '';
const count = Number(a.warning_count) || 0;
const chips = [
['报警 warning：' + (a.warning ? '是' : '否'), !!a.warning, 'warn'],
['保护 protection：' + (a.protection ? '是' : '否'), !!a.protection, 'bad'],
['SENSE 切断 sense_cut：' + (a.sense_cut ? '是' : '否'), !!a.sense_cut, 'bad'],
['测试报警 test_warning：' + (a.test_warning ? '是' : '否'), !!a.test_warning, 'warn'],
['测试保护 test_protection：' + (a.test_protection ? '是' : '否'), !!a.test_protection, 'warn'],
['warning_count：' + count + (count >= 10 ? '（≥10 翻转蜂鸣/红框）' : ''), count > 0, count >= 10 ? 'bad' : 'warn']
];
chips.forEach(([label, active, cls]) => {
const span = document.createElement('span');
span.className = 'badge ' + (active ? cls : 'muted');
span.textContent = label;
root.appendChild(span);
});
}
function setFlag(sel, val) {
const el = $(sel);
if (!el) return;
el.textContent = val ? '是（触发）' : '否';
el.className = 'flag ' + (val ? 'bad' : 'ok');
}
function renderTestStatus(st) {
const a = (st && st.alarm) || {}, sn = (st && st.sensors) || {};
setFlag('#test-warning', a.warning);
setFlag('#test-protection', a.protection);
setFlag('#test-sense-cut', a.sense_cut);
setFlag('#test-test-warning', a.test_warning);
setFlag('#test-test-protection', a.test_protection);
const count = Number(a.warning_count) || 0;
setText('#test-warning-count', String(count) + (count >= 10 ? '（≥10：翻转蜂鸣与红框）' : ''));
setText('#test-fault', sn.fault ? '存在传感器故障（sensors.fault=true；只报警/标记故障，不自动切断 SENSE）' : '无 (false)');
const frozen = $('#test-frozen');
if (frozen) {
if (a.protection) {
frozen.className = 'alert err';
frozen.textContent = '保护已触发：固件停止刷新数据并保留最终状态（数据冻结），解除保护前 /telemetry 会一直是最后一条。点击「解除保护（release_protection）」恢复 SENSE。';
frozen.hidden = false;
} else { frozen.hidden = true; frozen.textContent = ''; }
}
}
function historyInfoText(st) {
if (!st || !st.history) return '等待 /status 的 history 信息…';
const cap = Number(st.history.capacity_samples) || 0, ret = Number(st.history.retention_ms) || 0;
let info = '环形缓冲容量 capacity_samples = ' + cap + ' 条；保留时长 retention_ms = ' + ret + ' ms（约 ' + (ret / 1000).toFixed(1) + ' s）。';
if (cap === 0) info += ' ⚠ capacity_samples = 0：历史缓冲可能未分配（/history 会返回 503 BUFFER_UNAVAILABLE）。';
else if (ret > 0 && ret < 60000) info += ' ⚠ 缓冲已降级：无 PSRAM 或内存紧张时设备只分配小缓冲，当前仅可保留约 ' + (ret / 1000).toFixed(1) + ' s（有 PSRAM 时 60 s @100 Hz 约需 300 KB）。';
return info;
}
function renderHistoryInfo(st) {
st = st || state.status;
setText('#h-info', historyInfoText(st));
if (!st || !st.history) return;
const cap = Number(st.history.capacity_samples) || 0, ret = Number(st.history.retention_ms) || 0, sig = cap + '|' + ret;
if (sig === state.history.sig) return;
const sel = $('#h-range');
if (!sel) return;
const prev = sel.value;
sel.textContent = '';
const opts = [];
[10, 30, 60].forEach((s) => { if (ret >= s * 1000) opts.push([String(s), '最近 ' + s + ' 秒']); });
opts.push(['all', '全部可用（约 ' + (ret / 1000).toFixed(1) + ' 秒 / ' + cap + ' 条）']);
opts.forEach(([val, label]) => { const o = document.createElement('option'); o.value = val; o.textContent = label; sel.appendChild(o); });
let hasPrev = false;
opts.forEach(([val]) => { if (val === prev) hasPrev = true; });
sel.value = hasPrev ? prev : (ret >= 10000 ? '10' : 'all');
state.history.sig = sig;
}
function showHistoryError(msg) { const el = $('#h-error'); if (el) { el.className = 'alert err'; el.textContent = msg; el.hidden = false; } }
function hideHistoryError() { const el = $('#h-error'); if (el) { el.hidden = true; el.textContent = ''; } }
async function onShowHistory() {
if (!state.status) await refreshStatus();
renderHistoryInfo();
if (!state.history.loaded && state.status) loadHistory();
else if (!state.status) state.history.pendingAuto = true;
requestAnimationFrame(() => drawHistoryCharts());
}
async function loadHistory() {
if (state.history.busy) return;
state.history.pendingAuto = false;
hideHistoryError();
const btn = $('#h-load');
if (!state.status) await refreshStatus();
const st = state.status;
if (!st || !st.history) { showHistoryError('无法读取 /status 的 history 信息，请稍后重试。'); return; }
const cap = Math.max(0, Number(st.history.capacity_samples) || 0);
const retMs = Math.max(0, Number(st.history.retention_ms) || 0);
const range = ($('#h-range') && $('#h-range').value) || 'all';
let query;
if (range === 'all' || retMs <= 0) {
query = '/history?limit=' + Math.max(1, Math.min(5000, cap || 1000)) + '&order=asc';
} else {
const sec = Number(range);
const est = retMs > 0 ? Math.ceil(cap * (sec * 1000 / retMs)) : cap;
const limit = Math.max(1, Math.min(5000, est + 5));
const latest = (state.telemetry && Number.isFinite(Number(state.telemetry.uptime_ms))) ? Number(state.telemetry.uptime_ms) : Number(st.uptime_ms || 0);
query = '/history?from_ms=' + Math.round(Math.max(0, latest - sec * 1000)) + '&limit=' + limit + '&order=asc';
}
state.history.busy = true;
if (btn) btn.disabled = true;
setText('#h-state', '加载中…（' + query + '）');
try {
const r = await apiJson(query, { cache: 'no-store' });
if (!r.ok) {
const code = r.error.code;
let msg = '加载历史失败：' + errString(r.error);
if (code === 'BUFFER_UNAVAILABLE') msg += '（历史缓冲未分配：设备可能无 PSRAM 且未分配缓冲，可查看上方 history 信息）';
else if (code === 'INVALID_RANGE') msg += '（from_ms > to_ms）';
else if (code === 'LIMIT_EXCEEDED') msg += '（limit 超过上限 5000）';
else if (code === 'PAYLOAD_TOO_LARGE') msg += '（响应体过大，请缩小时间范围）';
else if (code === 'TOO_MANY_REQUESTS') msg += '（限流 ≤ 2 req/s，稍后重试）';
showHistoryError(msg);
setText('#h-state', '加载失败（' + code + '）');
return;
}
const d = r.data || {};
const samples = Array.isArray(d.samples) ? d.samples : [];
state.history.samples = samples; state.history.loaded = true;
const count = d.count !== undefined ? d.count : samples.length;
let stext = '已加载 ' + samples.length + ' 条（count=' + count + '）' + (d.truncated ? ' · ⚠ truncated=true（响应已截断，仅返回子集，请缩小时间范围）' : '');
if (samples.length) {
const o = d.oldest_uptime_ms !== undefined ? d.oldest_uptime_ms : samples[0].uptime_ms;
const n = d.newest_uptime_ms !== undefined ? d.newest_uptime_ms : samples[samples.length - 1].uptime_ms;
stext += ' · uptime ' + o + '–' + n + ' ms';
if (samples.length > 1500) stext += ' · 绘图已抽稀（≤1500 点）';
}
if (d.count !== undefined && d.count !== samples.length) stext += ' · ⚠ count 与 samples 长度不一致';
setText('#h-state', stext);
drawHistoryCharts();
} finally {
state.history.busy = false;
if (btn) { btn.disabled = true; setTimeout(() => { btn.disabled = false; }, 550); } 
}
}
function buildLegends() {
const html = CH_COLORS.map((c, i) => '<span class="lg"><i class="swatch c' + (i + 1) + '"></i>CH' + (i + 1) + '</span>').join('');
const lv = $('#h-legend-v'), li = $('#h-legend-i');
if (lv) lv.innerHTML = html;
if (li) li.innerHTML = html;
}
function niceStep(range, target) {
const rough = range / Math.max(1, target);
const mag = Math.pow(10, Math.floor(Math.log(rough) / Math.LN10));
const norm = rough / mag;
return (norm <= 1 ? 1 : norm <= 2 ? 2 : norm <= 2.5 ? 2.5 : norm <= 5 ? 5 : 10) * mag;
}
function axisNum(v, step) {
if (step >= 1 && Math.abs(step - Math.round(step)) < 1e-9) return v.toFixed(0);
return v.toFixed(Math.min(4, Math.max(0, Math.ceil(-Math.log10(step)) + 1)));
}
function drawHistoryCharts() {
const s = state.history.samples || [];
drawLineChart($('#h-canvas-v'), s, 'v', 'V');
drawLineChart($('#h-canvas-i'), s, 'i', 'A');
}
function drawLineChart(canvas, samples, field, unit) {
if (!canvas) return;
const w = canvas.clientWidth, h = canvas.clientHeight || 220;
if (w <= 0) return; 
const dpr = window.devicePixelRatio || 1, pw = Math.round(w * dpr), ph = Math.round(h * dpr);
if (canvas.width !== pw || canvas.height !== ph) { canvas.width = pw; canvas.height = ph; }
const ctx = canvas.getContext('2d');
if (!ctx) return;
ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
ctx.clearRect(0, 0, w, h);
ctx.fillStyle = '#0c131a'; ctx.fillRect(0, 0, w, h);
ctx.font = '11px system-ui, -apple-system, "Segoe UI", sans-serif';
ctx.textBaseline = 'middle';
if (!samples.length) {
ctx.fillStyle = '#8ea1b3'; ctx.textAlign = 'center';
ctx.fillText('暂无数据：请选择时间范围并点击「加载历史」', w / 2, h / 2);
return;
}
const stride = Math.max(1, Math.ceil(samples.length / 1500)), picked = [];
for (let i = 0; i < samples.length; i += stride) picked.push(samples[i]);
if (picked[picked.length - 1] !== samples[samples.length - 1]) picked.push(samples[samples.length - 1]);
const t0 = Number(picked[0].uptime_ms) || 0, points = [];
let minY = Infinity, maxY = -Infinity, maxX = 0;
for (let i = 0; i < picked.length; i++) {
const s = picked[i];
const x = Math.max(0, ((Number(s.uptime_ms) || 0) - t0) / 1000);
if (x > maxX) maxX = x;
const vals = [null, null, null, null, null, null];
const chs = Array.isArray(s.channels) ? s.channels : [];
for (let j = 0; j < 6; j++) {
const ch = chs[j];
if (ch && ch.valid !== false) {
const v = Number(ch[field]);
if (Number.isFinite(v)) {
vals[j] = v;
if (v < minY) minY = v;
if (v > maxY) maxY = v;
}
}
}
points.push({ x: x, vals: vals });
}
if (!Number.isFinite(minY) || !Number.isFinite(maxY)) {
ctx.fillStyle = '#8ea1b3'; ctx.textAlign = 'center';
ctx.fillText('无有效 ' + unit + ' 数据', w / 2, h / 2);
return;
}
if (maxX <= 0) maxX = 1;
if (minY === maxY) { const pad = Math.max(Math.abs(minY) * 0.05, 0.5); minY -= pad; maxY += pad; }
else { const pad = (maxY - minY) * 0.08; minY -= pad; maxY += pad; }
const yStep = niceStep(maxY - minY, 4);
let yMin = Math.floor(minY / yStep) * yStep, yMax = Math.ceil(maxY / yStep) * yStep;
if (yMax <= yMin) yMax = yMin + yStep;
const padL = 48, padR = 10, padT = 12, padB = 26, plotW = w - padL - padR, plotH = h - padT - padB;
if (plotW < 40 || plotH < 20) return;
const xPix = (x) => padL + (x / maxX) * plotW;
const yPix = (y) => padT + (1 - (y - yMin) / (yMax - yMin)) * plotH;
ctx.lineWidth = 1; ctx.strokeStyle = '#1c2835'; ctx.fillStyle = '#8ea1b3'; ctx.textAlign = 'right';
const tickCount = Math.min(12, Math.ceil((yMax - yMin) / yStep));
for (let i = 0; i <= tickCount; i++) {
const yv = yMin + i * yStep;
if (yv > yMax + yStep * 1e-6) break;
const py = Math.round(yPix(yv)) + 0.5;
ctx.beginPath(); ctx.moveTo(padL, py); ctx.lineTo(padL + plotW, py); ctx.stroke();
ctx.fillText(axisNum(yv, yStep), padL - 6, py);
}
ctx.save(); ctx.translate(12, padT + plotH / 2); ctx.rotate(-Math.PI / 2); ctx.textAlign = 'center'; ctx.fillText(unit, 0, 0); ctx.restore();
ctx.textAlign = 'center'; ctx.textBaseline = 'top';
for (let i = 0; i <= 4; i++) {
const px = padL + (i / 4) * plotW, xv = (i / 4) * maxX;
ctx.strokeStyle = '#1c2835';
ctx.beginPath(); ctx.moveTo(Math.round(px) + 0.5, padT); ctx.lineTo(Math.round(px) + 0.5, padT + plotH); ctx.stroke();
ctx.fillStyle = '#8ea1b3';
ctx.fillText((maxX >= 10 ? xv.toFixed(0) : xv.toFixed(1)) + ' s', px, padT + plotH + 7);
}
ctx.textBaseline = 'middle';
for (let j = 0; j < 6; j++) {
ctx.strokeStyle = CH_COLORS[j]; ctx.lineWidth = 1.5; ctx.lineJoin = 'round'; ctx.lineCap = 'round';
ctx.beginPath();
let penDown = false, count = 0, sx = 0, sy = 0;
for (let i = 0; i < points.length; i++) {
const v = points[i].vals[j];
if (v === null) { penDown = false; continue; }
const px = xPix(points[i].x), py = yPix(v);
if (!penDown) { ctx.moveTo(px, py); penDown = true; } else ctx.lineTo(px, py);
sx = px; sy = py; count++;
}
ctx.stroke();
if (count === 1) { ctx.fillStyle = CH_COLORS[j]; ctx.beginPath(); ctx.arc(sx, sy, 2.5, 0, Math.PI * 2); ctx.fill(); }
}
}
function showConfigMessage(cls, text) { const el = $('#cfg-msg'); if (el) { el.className = 'alert ' + (cls || 'info'); el.textContent = text; el.hidden = false; } }
function initConfigProfileLabels() {
const sel = $('#cfg-profile-select');
if (!sel) return;
Array.prototype.forEach.call(sel.options, (o) => { if (o.value === 'performance' || o.value === 'experimental') o.dataset.base = o.textContent; });
}
function renderConfigProfileLocks(st) {
const sel = $('#cfg-profile-select');
if (!sel) return;
const unlocked = (st && st.sampling && Array.isArray(st.sampling.unlocked_profiles)) ? st.sampling.unlocked_profiles : null;
Array.prototype.forEach.call(sel.options, (o) => {
if (o.value !== 'performance' && o.value !== 'experimental') return;
const base = o.dataset.base || o.textContent;
if (unlocked) {
const ok = unlocked.indexOf(o.value) >= 0;
o.disabled = !ok;
o.textContent = base + (ok ? '（已解锁）' : ' 🔒 未解锁');
}
});
if (unlocked) {
let note = 'sampling.unlocked_profiles = [' + unlocked.join(', ') + ']';
if (unlocked.indexOf('performance') < 0) note += ' — performance / experimental 需 400 kHz 实测通过后解锁（写入返回 409 PROFILE_LOCKED）';
setText('#cfg-profile-note', note);
} else setText('#cfg-profile-note', '未读取到 sampling.unlocked_profiles（档位以设备 409 PROFILE_LOCKED 校验为准）');
}
function fillConfigForm(cfg) {
const form = $('#config-form');
if (!form || !cfg) return;
CONFIG_FIELD_KEYS.forEach((key) => {
const el = form.elements[key];
if (!el) return;
if (key === 'wifi_password') { el.value = ''; return; } 
if (el.type === 'checkbox') { el.checked = !!cfg[key]; return; }
const v = cfg[key];
el.value = (v === null || v === undefined) ? '' : String(v);
});
state.configOriginal = Object.assign({}, cfg);
setText('#cfg-wifi-note', 'wifi_configured: ' + (cfg.wifi_configured ? 'true（已存凭据）' : 'false（无凭据）') +
' · wifi_password 为只写字段：GET /config 永不返回，留空则不修改；清除凭据请用「网络」页的 wifi_clear。');
}
async function fetchConfig() {
const r = await apiJson('/config', { cache: 'no-store' });
if (!r.ok) return { ok: false, error: r.error };
const data = r.data || {};
const cfg = (data.config && typeof data.config === 'object') ? data.config : data;
if (!cfg || typeof cfg !== 'object' || Array.isArray(cfg) || !Object.prototype.hasOwnProperty.call(cfg, 'ScreenRotation')) {
return { ok: false, error: { status: r.status, code: 'BAD_RESPONSE', message: '配置响应缺少 config 对象', field: null, detail: null } };
}
return { ok: true, config: cfg };
}
async function loadConfig() {
if (state.configBusy) return;
state.configBusy = true;
const msg = $('#cfg-msg'); if (msg) { msg.hidden = true; msg.textContent = ''; }
setText('#cfg-state', '读取中…');
try {
const r = await fetchConfig();
if (!r.ok) { showConfigMessage('err', '读取配置失败：' + errString(r.error)); setText('#cfg-state', '读取失败'); return; }
fillConfigForm(r.config);
setText('#cfg-raw', JSON.stringify(r.config, null, 2));
setText('#cfg-state', '已读取 ' + new Date().toLocaleTimeString());
state.configLoaded = true;
} finally { state.configBusy = false; }
}
async function submitConfig(ev) {
if (ev) ev.preventDefault();
const form = $('#config-form');
if (!form || state.configBusy || Date.now() < state.configCooldownUntil) return;
const orig = state.configOriginal;
if (!orig) { showConfigMessage('err', '尚未读取配置，请先点击「重新读取」'); return; }
const payload = {}, localErrors = [];
CONFIG_FIELD_KEYS.forEach((key) => {
const el = form.elements[key];
if (!el) return;
if (key === 'wifi_password') { if (el.value !== '') payload.wifi_password = el.value; return; }
if (key === 'wifi_ssid') {
const o = orig.wifi_ssid === null || orig.wifi_ssid === undefined ? '' : String(orig.wifi_ssid);
if (el.value !== '' && el.value !== o) payload.wifi_ssid = el.value;
return;
}
if (el.type === 'checkbox') { if (!!el.checked !== !!orig[key]) payload[key] = !!el.checked; return; }
if (el.tagName === 'SELECT') {
const v = el.dataset.type === 'int' ? parseInt(el.value, 10) : el.value;
if (v !== orig[key] && String(v) !== String(orig[key])) payload[key] = v;
return;
}
const raw = el.value.trim();
if (raw === '') { localErrors.push(key + ' 不能为空'); return; }
const v = Number(raw);
if (!Number.isFinite(v)) { localErrors.push(key + ' 不是合法数值'); return; }
const o = Number(orig[key]);
if (!(Number.isFinite(o) && Math.abs(v - o) < 1e-9)) payload[key] = v;
});
if (localErrors.length) { showConfigMessage('err', '本地校验失败：' + localErrors.join('；') + '（未发送请求）'); return; }
const keys = Object.keys(payload);
if (!keys.length) { showConfigMessage('info', '没有修改任何字段（PUT 只发送变更键，未发送请求）。'); return; }
state.configBusy = true;
const btn = $('#cfg-submit');
if (btn) btn.disabled = true;
setText('#cfg-state', '提交中…（仅发送 ' + keys.length + ' 个变更键）');
try {
const r = await apiJson('/config', { method: 'PUT', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(payload) });
if (r.ok) {
const d = r.data || {}, applied = Array.isArray(d.applied) ? d.applied : [], rejected = Array.isArray(d.rejected) ? d.rejected : [];
if (r.status === 202 || (d.pending && String(d.pending).indexOf('wifi') >= 0)) {
showConfigMessage('ok', '已接受（HTTP ' + r.status + '，202 Accepted）：已提交 ' + keys.join(', ') + '；pending=' + (d.pending || 'wifi_reconnect') +
'。设备正在验证 WiFi 连接（通常 5–15 s）；配网成功后设备会离开当前热点，请手机/电脑切回原 WiFi，再访问屏幕/IP 显示的地址。');
} else {
showConfigMessage('ok', '已保存（HTTP ' + r.status + '）。已生效 applied：' + (applied.length ? applied.join(', ') : '(响应未返回 applied)') +
(rejected.length ? '；被拒绝 rejected：' + rejected.join(', ') : ''));
}
setText('#cfg-applied', 'applied = ' + JSON.stringify(applied) + (rejected.length ? ' · rejected = ' + JSON.stringify(rejected) : ''));
let cfg = (d.config && typeof d.config === 'object') ? d.config : null;
if (!cfg) { const f = await fetchConfig(); if (f.ok) cfg = f.config; }
if (cfg) { fillConfigForm(cfg); setText('#cfg-raw', JSON.stringify(cfg, null, 2)); }
else setText('#cfg-raw', '（刷新配置失败：PUT 响应未含 config，且 GET /config 失败）');
form.elements.wifi_password.value = '';
setText('#cfg-state', '已保存于 ' + new Date().toLocaleTimeString());
kickStatus();
} else {
const e = r.error;
let text = '保存失败：' + errString(e);
if (e.code === 'PROFILE_LOCKED') text += '（该采样档位未解锁，需 400 kHz 实测通过；请选择 compat / balanced）';
else if (e.code === 'VALIDATION_FAILED') text += '（整次写入不生效，请修正字段 ' + (e.field || '?') + ' 后重试）';
else if (e.code === 'TOO_MANY_REQUESTS') text += '（限流 ≤ 1 req/s，稍后重试）';
showConfigMessage('err', text);
setText('#cfg-applied', '');
setText('#cfg-state', '保存失败（' + e.code + '）');
}
} finally {
state.configBusy = false;
state.configCooldownUntil = Date.now() + 1100; 
if (btn) { btn.disabled = true; setTimeout(() => { if (!state.configBusy) btn.disabled = false; }, 1100); }
}
}
function showTestResult(cls, text) { const el = $('#test-result'); if (el) { el.className = 'alert ' + (cls || 'info'); el.textContent = text; el.hidden = false; } }
function updateActionButtons() {
const busy = state.actionBusy || Date.now() < state.actionCooldownUntil;
document.querySelectorAll('#panel-test button[data-action]').forEach((b) => { b.disabled = busy; });
const ep = $('#net-enter-prov'), wc = $('#net-wifi-clear');
if (ep) ep.disabled = busy;
if (wc) wc.disabled = busy;
if (!state.actionBusy && busy) setTimeout(updateActionButtons, Math.max(50, state.actionCooldownUntil - Date.now() + 20));
}
async function runAction(action, enable) {
if (state.actionBusy || Date.now() < state.actionCooldownUntil) return;
if (action === 'protection_test' && enable === true) {
if (!window.confirm('⚠️ 危险操作：保护测试触发会真实拉低 GPIO8（LOW = 切断 SENSE），实际切断显卡的 sense 信号。\n\n拉低 GPIO8 后显卡/电源的实际行为未经验证。请先保存工作、确认没有关键任务在跑。\n\n确定继续触发保护测试（protection_test enable=true）？')) return;
}
state.actionBusy = true; updateActionButtons();
showTestResult('info', '执行中：' + action + (enable !== undefined ? ' enable=' + enable : '') + ' …');
try {
const body = { action: action };
if (enable !== undefined) body.enable = !!enable;
const r = await apiJson('/actions', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) });
if (r.ok) {
const d = r.data || {};
let msg = '动作：' + (d.action || action) + (d.enable !== undefined ? '（enable=' + d.enable + '）' : '') + ' → result=' + (d.result || 'ok');
if (d.alarm && typeof d.alarm === 'object') msg += ' · alarm: warning=' + !!d.alarm.warning + ', test_warning=' + !!d.alarm.test_warning + ', sense_cut=' + !!d.alarm.sense_cut;
showTestResult('ok', msg);
toast('动作已执行：' + (d.action || action), 'ok');
pushEvent('动作 ' + (d.action || action) + (d.enable !== undefined ? ' enable=' + d.enable : '') + ' → ' + (d.result || 'ok'), 'info');
kickStatus();
} else {
const e = r.error;
let msg = '动作失败：' + errString(e);
if (e.code === 'PROTECTION_ACTIVE') msg += '（保护已触发，拒绝再次触发测试；请先执行「解除保护 release_protection」）';
else if (e.code === 'ACTION_BUSY') msg += '（同一动作正在执行，稍后重试）';
else if (e.code === 'UNKNOWN_ACTION') msg += '（动作不在枚举内）';
else if (e.code === 'TOO_MANY_REQUESTS') msg += '（限流 ≤ 2 req/s）';
else if (e.code === 'NVS_BUSY') msg += '（NVS 写入冲突，稍后重试）';
showTestResult('err', msg);
toast('动作失败：' + e.code, 'err');
}
} finally {
state.actionBusy = false; state.actionCooldownUntil = Date.now() + 600; updateActionButtons();
}
}
function renderOtaInfo(st) {
const fw = (st && st.firmware) || {}, dv = (st && st.device) || {};
setText('#ota-fw-version', fw.version || '—');
setText('#ota-fw-build', fw.build || '—');
setText('#ota-fw-arduino', fw.arduino || '—');
setText('#ota-fw-idf', fw.idf || '—');
const parts = [];
if (dv.chip) parts.push(dv.chip);
if (dv.flash_bytes !== undefined) parts.push('Flash ' + dv.flash_bytes + ' B');
if (dv.psram_bytes !== undefined) parts.push('PSRAM ' + dv.psram_bytes + ' B');
if (dv.free_heap_bytes !== undefined) parts.push('FreeHeap ' + dv.free_heap_bytes + ' B');
if (dv.sketch_bytes !== undefined) parts.push('Sketch ' + dv.sketch_bytes + ' B');
setText('#ota-fw-device', parts.length ? parts.join(' · ') : '—');
if (!state.otaState && st && st.ota) renderOtaState(st.ota);
}
function renderOtaState(ota) {
ota = ota || {};
setText('#ota-state', ota.state || '—');
setText('#ota-bytes', (ota.received_bytes !== undefined ? ota.received_bytes : '—') + ' / ' + (ota.total_bytes !== undefined ? ota.total_bytes : '—'));
setText('#ota-partition', ota.target_partition || '—');
setText('#ota-last-error', ota.last_error || '无 (null)');
setText('#ota-can-rollback', ota.can_rollback === undefined || ota.can_rollback === null ? '—' : (ota.can_rollback ? '是 (true)' : '否 (false)'));
}
function showOtaMessage(cls, text) { const el = $('#ota-msg'); if (el) { el.className = 'alert ' + (cls || 'info'); el.textContent = text; el.hidden = false; } }
async function refreshOtaState() {
const r = await apiJson('/ota', { cache: 'no-store' });
if (r.ok && r.data) { state.otaState = r.data; renderOtaState(r.data); setText('#ota-refresh-note', '已刷新 ' + new Date().toLocaleTimeString()); }
else {
setText('#ota-refresh-note', 'GET /ota 失败：' + errString(r.error));
if (state.status && state.status.ota) renderOtaState(state.status.ota);
}
}
function stopOtaPolling() { if (state.otaPollTimer) { clearInterval(state.otaPollTimer); state.otaPollTimer = null; } }
function startOtaPolling() {
stopOtaPolling();
state.otaPollCount = 0; state.otaPollFails = 0;
state.otaPollTimer = setInterval(async () => {
state.otaPollCount++;
const r = await apiJson('/ota', { cache: 'no-store' });
if (r.ok && r.data) {
state.otaPollFails = 0; state.otaState = r.data; renderOtaState(r.data);
setText('#ota-refresh-note', '轮询中 ' + new Date().toLocaleTimeString());
if (r.data.state === 'done' || r.data.state === 'failed' || r.data.state === 'rolled_back') stopOtaPolling();
} else {
state.otaPollFails++;
if (state.otaPollFails >= 3) {
stopOtaPolling();
setText('#ota-refresh-note', '连续 ' + state.otaPollFails + ' 次无法访问设备（设备可能正在重启）');
}
}
if (state.otaPollCount > 90) stopOtaPolling();
}, 1000);
}
function onOtaFileChange() {
const input = $('#ota-file'), file = input && input.files && input.files[0];
if (!file) { setText('#ota-upload-state', '未选择文件'); return; }
setText('#ota-upload-state', '已选择：' + file.name + ' · ' + file.size + ' B' + (file.size > OTA_MAX_BYTES ? ' · ⚠ 超过分区上限 3,342,336 B' : ''));
}
function uploadFirmware() {
const input = $('#ota-file'), file = input && input.files && input.files[0], msg = $('#ota-msg');
if (msg) { msg.hidden = true; msg.textContent = ''; }
if (!file) { showOtaMessage('err', '请先选择 .bin 固件文件'); return; }
if (!/\.bin$/i.test(file.name)) { showOtaMessage('err', '仅支持 .bin 固件文件（当前：' + file.name + '）'); return; }
if (file.size <= 0) { showOtaMessage('err', '文件为空'); return; }
if (file.size > OTA_MAX_BYTES) { showOtaMessage('err', '文件大小 ' + file.size + ' B 超过目标分区上限 ' + OTA_MAX_BYTES + ' B（0x330000）；设备会返回 413 PAYLOAD_TOO_LARGE'); return; }
if (state.otaUploading) return;
state.otaUploading = true;
const btn = $('#ota-upload'), bar = $('#ota-bar');
if (btn) btn.disabled = true;
if (bar) bar.style.width = '0%';
setText('#ota-upload-state', '上传中 0% …（' + file.name + '，' + file.size + ' B）');
startOtaPolling();
const fd = new FormData();
fd.append('firmware', file, file.name);
const xhr = new XMLHttpRequest();
xhr.open('POST', API + '/ota', true);
xhr.upload.onprogress = (ev) => {
if (ev.lengthComputable) {
const pct = Math.min(100, Math.round((ev.loaded / ev.total) * 100));
if (bar) bar.style.width = pct + '%';
setText('#ota-upload-state', '上传中 ' + pct + '%（' + ev.loaded + ' / ' + ev.total + ' B）');
} else setText('#ota-upload-state', '上传中… ' + ev.loaded + ' B');
};
xhr.onload = () => {
state.otaUploading = false; if (btn) btn.disabled = false;
let data = null;
try { data = JSON.parse(xhr.responseText); } catch (e) { data = null; }
if (xhr.status >= 200 && xhr.status < 300) {
if (bar) bar.style.width = '100%';
if (data) { state.otaState = data; renderOtaState(data); }
const rebootMs = (data && Number(data.reboot_in_ms)) ? Number(data.reboot_in_ms) : 1500;
let text = '上传成功（HTTP ' + xhr.status + '）' + (data && data.state ? '，state=' + data.state : '') +
(data && data.target_partition ? '，target_partition=' + data.target_partition : '') +
(data && data.can_rollback !== undefined ? '，can_rollback=' + data.can_rollback : '') +
'。设备将在约 ' + rebootMs + ' ms 后自动重启并切换分区：请等待约 10 秒后重新访问设备；若新固件 verifyOta() 自检失败将自动回滚。';
if (data && data.last_error) text += ' last_error=' + data.last_error;
showOtaMessage('ok', text);
setText('#ota-upload-state', '上传完成，等待设备重启…');
toast('固件上传成功，设备即将重启', 'ok', 6000);
pushEvent('OTA 上传成功：' + (data && data.state ? data.state : 'done') + ' → 设备约 ' + rebootMs + ' ms 后重启', 'ok');
startOtaPolling(); 
} else {
const e = makeError(xhr.status, xhr.statusText, data);
let text = '上传失败：' + errString(e);
if (OTA_ERROR_HINTS[e.code]) text += '（' + OTA_ERROR_HINTS[e.code] + '）';
showOtaMessage('err', text);
setText('#ota-upload-state', '上传失败（HTTP ' + xhr.status + '）');
toast('OTA 上传失败：' + e.code, 'err', 6000);
refreshOtaState();
}
};
xhr.onerror = () => {
state.otaUploading = false; if (btn) btn.disabled = false;
showOtaMessage('err', '上传中断 / 网络错误（设备可能重启或连接断开）。若上传已完成，请等待设备重启后重新访问。');
setText('#ota-upload-state', '上传中断'); stopOtaPolling();
};
xhr.onabort = () => {
state.otaUploading = false; if (btn) btn.disabled = false;
showOtaMessage('warn', '上传已中止'); setText('#ota-upload-state', '已中止'); stopOtaPolling();
};
xhr.send(fd);
}
function renderNetworkStatus(st) {
const w = (st && st.wifi) || {};
setText('#net-mode', w.mode || '—');
setText('#net-connected', w.connected ? '已连接 (true)' : '未连接 (false)');
setText('#net-ssid', w.ssid || '—');
setText('#net-ip', w.ip || '—');
setText('#net-mdns', w.mdns || '—');
setText('#net-rssi', (w.rssi_dbm === null || w.rssi_dbm === undefined) ? '—' : w.rssi_dbm + ' dBm');
setText('#net-auth', w.auth || '—');
if (w.last_error) {
const h = WIFI_ERROR_HELP[w.last_error];
setText('#net-last-error', w.last_error + (h ? ' — ' + h.meaning + '；处理：' + h.hint : ''));
} else setText('#net-last-error', '无 (null)');
const extra = [];
if (w.ap_ssid) extra.push('设备上报配网 AP SSID：' + w.ap_ssid);
if (w.provisioning_ap) extra.push('当前处于配网 AP 模式');
if (typeof w.ap_window_remaining_s === 'number') extra.push('配网窗口剩余 ' + w.ap_window_remaining_s + ' s');
if (w.ap_window_open === false) extra.push('配网窗口已关闭（需重新上电 / WF:PROVISION / 进入配网）');
setText('#net-ap-extra', extra.length ? extra.join(' · ') :
'设备未在 status 中上报配网 AP 详情（docs/API.md 只保证 wifi.mode/ssid/ip/mdns/rssi_dbm/connected/auth/last_error）；AP 密码不在任何 API 中，请查看设备屏幕。');
}
function showWifiMessage(cls, text) { const el = $('#wifi-msg'); if (el) { el.className = 'alert ' + (cls || 'info'); el.textContent = text; el.hidden = false; } }
function renderWifiPendingBox() {
const box = $('#wifi-pending');
if (!box) return;
const p = state.wifiPending;
if (!p) { box.hidden = true; box.textContent = ''; return; }
const elapsed = Math.floor((Date.now() - p.startedAt) / 1000), left = Math.max(0, Math.round(p.timeoutMs / 1000) - elapsed);
box.className = 'alert info'; box.hidden = false;
box.textContent = '已提交 SSID「' + p.ssid + '」（202 Accepted）：设备正在验证连接… 已等待 ' + elapsed + ' s（通常 5–15 s，' + left + ' s 后超时）。配网成功后设备会离开当前热点，请手机/电脑切回原 WiFi，再访问屏幕/IP 显示的地址。';
}
function clearWifiPending() { state.wifiPending = null; renderWifiPendingBox(); scheduleStatus(); }
function handleWifiPending() {
const p = state.wifiPending, st = state.status;
if (!p || !st) return;
const w = st.wifi || {}, elapsed = Date.now() - p.startedAt;
if (!w.connected) p.sawDisconnect = true;
const err = w.last_error;
const isBaselineErr = err && p.baselineError && err === p.baselineError && elapsed < 15000;
if (err && !isBaselineErr) {
const h = WIFI_ERROR_HELP[err];
showWifiMessage('err', '配网失败：wifi.last_error = ' + err + (h ? ' — ' + h.meaning + '；处理：' + h.hint : '') + '。可重新提交或参考下方错误码表。');
setText('#wifi-state', '配网失败（' + err + '）');
clearWifiPending();
return;
}
const connectedOk = w.connected && (w.mode === 'STA' || w.mode === 'AP_STA') && (!w.ssid || w.ssid === p.ssid);
if (connectedOk && (!p.baselineConnectedSame || p.sawDisconnect || elapsed > 15000)) {
const ip = w.ip || '(未知 IP)', mdns = w.mdns || '(未知 mDNS)';
showWifiMessage('ok', '配网成功：设备已连接 SSID「' + (w.ssid || p.ssid) + '」，IP ' + ip + '，mDNS ' + mdns +
'。配网成功后设备会离开当前热点，请手机/电脑切回原 WiFi，再访问屏幕/IP 显示的地址：http://' + ip + (mdns !== '(未知 mDNS)' ? ' 或 http://' + mdns : ''));
setText('#wifi-state', '配网成功');
clearWifiPending();
return;
}
if (elapsed > p.timeoutMs) {
showWifiMessage('warn', '等待连接结果超时（' + Math.round(p.timeoutMs / 1000) + ' 秒）：设备未报告 wifi.connected=true 或 last_error。请查看设备屏幕 / 错误码表；若设备已切换网络，请切回原 WiFi 后用新 IP/mDNS 访问。');
setText('#wifi-state', '等待超时');
clearWifiPending();
return;
}
renderWifiPendingBox();
}
async function submitWifi(ev) {
if (ev) ev.preventDefault();
if (state.wifiBusy) return;
const ssidEl = $('#wifi-ssid'), pwEl = $('#wifi-password');
if (!ssidEl || !pwEl) return;
const ssid = ssidEl.value, password = pwEl.value, sl = byteLen(ssid), pl = byteLen(password);
if (ssid === '' || sl > 32) { showWifiMessage('err', 'SSID 必须为 1–32 字节（当前 ' + sl + ' 字节）— error.field = ssid'); return; }
if (password !== '' && (pl < 8 || pl > 63)) { showWifiMessage('err', 'WPA2 密码必须为 8–63 字节（当前 ' + pl + ' 字节），或留空表示开放网络 — error.field = password'); return; }
if (state.wifiPending) { state.wifiPending = null; renderWifiPendingBox(); scheduleStatus(); }
state.wifiBusy = true;
const btn = $('#wifi-submit');
if (btn) btn.disabled = true;
const msgEl = $('#wifi-msg'); if (msgEl) { msgEl.hidden = true; msgEl.textContent = ''; }
setText('#wifi-state', '提交中…');
try {
const r = await apiJson('/wifi', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ ssid: ssid, password: password }) });
if (r.ok) {
const d = r.data || {}, curW = (state.status && state.status.wifi) || {};
state.wifiPending = {
ssid: d.ssid || ssid, startedAt: Date.now(), timeoutMs: 60000,
baselineError: curW.last_error || null,
baselineConnectedSame: !!curW.connected && curW.ssid === (d.ssid || ssid),
sawDisconnect: false
};
pwEl.value = '';
showWifiMessage('ok', '已提交（HTTP ' + r.status + ' Accepted）：pending=' + (d.pending || 'wifi_reconnect') + '，ssid=' + (d.ssid || ssid) + '。设备正在验证连接（通常 5–15 秒）。');
renderWifiPendingBox();
scheduleStatus(1500);
} else {
const e = r.error;
let msg = '提交失败：' + errString(e);
if (e.code === 'VALIDATION_FAILED') msg += '（字段 ' + (e.field || '?') + ' 校验未通过）';
else if (e.code === 'WIFI_AP_WINDOW_EXPIRED') msg += '（配网窗口已关闭：重新上电、串口 WF:PROVISION，或点击下方「进入配网」）';
else if (e.code === 'WIFI_STORAGE_FAILED') msg += '（NVS 写入失败）';
else if (e.code === 'TOO_MANY_REQUESTS') msg += '（触发限流）';
showWifiMessage('err', msg);
setText('#wifi-state', '提交失败（' + e.code + '）');
}
} finally {
state.wifiBusy = false;
if (btn) { btn.disabled = true; setTimeout(() => { if (!state.wifiBusy) btn.disabled = false; }, 600); }
}
}
function updateScanButton() {
const btn = $('#net-scan');
if (!btn) return;
const left = Math.max(0, Math.ceil((state.scanCooldownUntil - Date.now()) / 1000));
btn.disabled = state.scanBusy || left > 0;
btn.textContent = state.scanBusy ? '扫描中…' : (left > 0 ? '重新扫描（' + left + 's）' : '重新扫描');
}
function startScanCooldown(ms) {
state.scanCooldownUntil = Date.now() + ms;
if (state.scanCooldownTimer) clearInterval(state.scanCooldownTimer);
state.scanCooldownTimer = setInterval(() => {
updateScanButton();
if (Date.now() >= state.scanCooldownUntil) {
clearInterval(state.scanCooldownTimer); state.scanCooldownTimer = null; state.scanCooldownUntil = 0; updateScanButton();
}
}, 250);
updateScanButton();
}
function showScanError(text) { const el = $('#net-scan-error'); if (el) { el.className = 'alert err'; el.textContent = text; el.hidden = false; } }
function renderApList(aps) {
const root = $('#net-aps');
if (!root) return;
root.textContent = '';
if (!aps || !aps.length) {
const p = document.createElement('p');
p.className = 'muted small';
p.textContent = '未发现 2.4 GHz AP（请确认路由器提供独立 2.4 GHz SSID、未隐藏，并靠近设备；隐藏 SSID 请手动输入）';
root.appendChild(p);
return;
}
aps.forEach((ap) => {
if (!ap || typeof ap.ssid !== 'string' || ap.ssid === '') return;
const auth = String(ap.auth || 'OPEN');
const row = document.createElement('button');
row.type = 'button'; row.className = 'ap-row';
if (auth === 'WPA2') row.classList.add('recommended');
else if (auth === 'WPA3' || auth === 'WPA2_WPA3') row.classList.add('unverified');
const main = document.createElement('div'); main.className = 'ap-main';
const ssidEl = document.createElement('span'); ssidEl.className = 'ap-ssid'; ssidEl.textContent = ap.ssid;
const badge = document.createElement('span');
let bt = auth, bc = 'muted';
if (auth === 'WPA2') { bt = 'WPA2 · 推荐（WPA2-PSK AES）'; bc = 'ok'; }
else if (auth === 'WPA2_WPA3' || auth === 'WPA3') { bt = auth + ' · 兼容性未验证'; bc = 'warn'; }
else if (auth === 'WEP') { bt = 'WEP · 未承诺/不安全'; bc = 'warn'; }
else if (auth === 'WPA') { bt = 'WPA · 仅 WPA2 已承诺'; bc = 'warn'; }
else if (auth === 'OPEN') { bt = 'OPEN · 开放网络'; bc = 'muted'; }
badge.className = 'badge ' + bc; badge.textContent = bt;
main.appendChild(ssidEl); main.appendChild(badge);
const meta = document.createElement('div'); meta.className = 'ap-meta';
meta.textContent = (Number.isFinite(Number(ap.rssi_dbm)) ? 'RSSI ' + ap.rssi_dbm + ' dBm' : 'RSSI —') +
' · 信道 ' + (ap.channel !== undefined ? ap.channel : '—') + (ap.hidden ? ' · 隐藏' : '');
row.appendChild(main); row.appendChild(meta);
row.addEventListener('click', () => {
const inp = $('#wifi-ssid'); if (inp) inp.value = ap.ssid;
const pw = $('#wifi-password'); if (pw) pw.focus();
setText('#wifi-state', '已选择 SSID：' + ap.ssid + (auth !== 'WPA2' ? '（注意：' + auth + ' 兼容性未验证，建议 WPA2-PSK AES）' : ''));
});
root.appendChild(row);
});
}
async function scanWifi() {
if (state.scanBusy || Date.now() < state.scanCooldownUntil) return;
state.scanBusy = true; updateScanButton();
const errEl = $('#net-scan-error'); if (errEl) { errEl.hidden = true; errEl.textContent = ''; }
setText('#net-scan-state', '扫描中…（2.4 GHz 扫描需 2–5 秒）');
try {
const r = await apiJson('/wifi/scan', { cache: 'no-store' });
if (r.ok) {
const aps = (r.data && Array.isArray(r.data.aps)) ? r.data.aps : [];
renderApList(aps);
setText('#net-scan-state', '扫描完成：' + aps.length + ' 个 AP' +
(r.data && r.data.scanned_at_ms !== undefined ? '（scanned_at_ms=' + r.data.scanned_at_ms + '）' : '') + ' · 最多 20 条，按 RSSI 降序');
startScanCooldown(5000);
} else {
const e = r.error;
let msg = '扫描失败：' + errString(e);
if (e.code === 'WIFI_SCAN_BUSY') { msg += '（已有扫描正在进行，请等待 2–5 秒后重试）'; startScanCooldown(2500); }
else if (e.code === 'TOO_MANY_REQUESTS') { msg += '（限流 ≤ 1 req / 5 s）'; startScanCooldown(5000); }
else if (e.code === 'WIFI_SCAN_FAILED') { msg += '（WiFi 扫描失败；确认设备处于 STA/AP_STA 模式并重试）'; startScanCooldown(5000); }
showScanError(msg);
setText('#net-scan-state', '扫描失败（' + e.code + '）');
}
} finally { state.scanBusy = false; updateScanButton(); }
}
function showNetActionMessage(cls, text) { const el = $('#net-action-msg'); if (el) { el.className = 'alert ' + (cls || 'info'); el.textContent = text; el.hidden = false; } }
async function networkAction(action, confirmText) {
if (confirmText && !window.confirm(confirmText)) return;
if (state.actionBusy || Date.now() < state.actionCooldownUntil) return;
state.actionBusy = true; updateActionButtons();
showNetActionMessage('info', '执行中：' + action + ' …');
try {
const r = await apiJson('/actions', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ action: action }) });
if (r.ok) {
const d = r.data || {};
let msg = '动作 ' + action + ' 已执行：result=' + (d.result || 'ok');
if (action === 'enter_provisioning') msg += '。设备将进入 SoftAP 配网（SSID WingForce-XXXX，地址 http://192.168.4.1）；当前连接会断开，请连接配网 AP 并在设备屏幕查看密码。';
else if (action === 'wifi_clear') msg += '。已清除 WingForceNet WiFi 凭据（WingStudioCable 10 项标定不受影响）；设备将重启/进入配网。';
showNetActionMessage('ok', msg);
toast('动作已执行：' + action, 'ok');
pushEvent('动作 ' + action + ' → ' + (d.result || 'ok'), 'info');
setTimeout(kickStatus, 800);
} else {
const e = r.error;
let msg = '动作 ' + action + ' 失败：' + errString(e);
if (e.code === 'ACTION_BUSY') msg += '（动作执行中，稍后重试）';
else if (e.code === 'UNKNOWN_ACTION') msg += '（动作不在枚举内）';
else if (e.code === 'NVS_BUSY') msg += '（NVS 写入冲突，稍后重试）';
else if (e.code === 'TOO_MANY_REQUESTS') msg += '（限流）';
showNetActionMessage('err', msg);
toast('动作失败：' + e.code, 'err');
}
} finally {
state.actionBusy = false; state.actionCooldownUntil = Date.now() + 600; updateActionButtons();
}
}
function buildWifiErrorTable() {
const root = $('#wifi-error-table');
if (!root) return;
const table = document.createElement('table');
const thead = document.createElement('thead'), hr = document.createElement('tr');
['error.code', '含义', '建议处理'].forEach((h) => { const th = document.createElement('th'); th.textContent = h; hr.appendChild(th); });
thead.appendChild(hr); table.appendChild(thead);
const tbody = document.createElement('tbody');
WIFI_ERRORS.forEach((row) => {
const tr = document.createElement('tr');
row.forEach((text) => { const td = document.createElement('td'); td.textContent = text; tr.appendChild(td); });
tbody.appendChild(tr);
});
table.appendChild(tbody);
root.appendChild(table);
}
function buildChannelCards() {
const root = $('#d-channels');
if (!root) return;
root.textContent = '';
for (let n = 1; n <= 6; n++) {
const card = document.createElement('div');
card.className = 'ch-card'; card.id = 'ch-card-' + n;
const head = document.createElement('div'); head.className = 'ch-head';
const name = document.createElement('span'); name.className = 'ch-name'; name.textContent = 'CH' + n;
const badge = document.createElement('span'); badge.className = 'badge muted'; badge.id = 'ch-valid-' + n; badge.textContent = '—';
head.appendChild(name); head.appendChild(badge); card.appendChild(head);
[['V', 'ch-v-'], ['I', 'ch-i-'], ['P', 'ch-p-']].forEach(([label, idp]) => {
const row = document.createElement('div'); row.className = 'ch-row';
const lab = document.createElement('span'); lab.textContent = label;
const val = document.createElement('b'); val.id = idp + n; val.textContent = '—';
row.appendChild(lab); row.appendChild(val); card.appendChild(row);
});
root.appendChild(card);
}
}
function showTab(name, isInit) {
if (TABS.indexOf(name) < 0) name = 'dashboard';
state.tab = name;
document.querySelectorAll('#tabs button').forEach((b) => { b.classList.toggle('active', b.dataset.tab === name); });
TABS.forEach((t) => { const p = $('#panel-' + t); if (p) p.hidden = (t !== name); });
if (!isInit) {
try { window.history.replaceState(null, '', '#' + name); } catch (e) {  }
kickStatus();
}
if (name === 'history') onShowHistory();
else if (name === 'config') { if (!state.configLoaded) loadConfig(); }
else if (name === 'ota') refreshOtaState();
else if (name === 'network') renderNetworkStatus(state.status);
else if (name === 'test') renderTestStatus(state.status || {});
}
function bindEvents() {
const tabs = $('#tabs');
if (tabs) {
tabs.addEventListener('click', (ev) => {
const btn = ev.target && ev.target.closest ? ev.target.closest('button[data-tab]') : null;
if (btn) showTab(btn.dataset.tab);
});
}
window.addEventListener('hashchange', () => {
const name = (location.hash || '').replace(/^#/, '');
if (TABS.indexOf(name) >= 0 && name !== state.tab) showTab(name);
});
const testPanel = $('#panel-test');
if (testPanel) {
testPanel.addEventListener('click', (ev) => {
const btn = ev.target && ev.target.closest ? ev.target.closest('button[data-action]') : null;
if (!btn) return;
const hasEnable = btn.dataset.enable !== undefined;
runAction(btn.dataset.action, hasEnable ? btn.dataset.enable === 'true' : undefined);
});
}
const form = $('#config-form');
if (form) {
form.addEventListener('submit', submitConfig);
const reloadBtn = $('#cfg-reload'); if (reloadBtn) reloadBtn.addEventListener('click', loadConfig);
}
const wifiForm = $('#wifi-form'); if (wifiForm) wifiForm.addEventListener('submit', submitWifi);
const scanBtn = $('#net-scan'); if (scanBtn) scanBtn.addEventListener('click', scanWifi);
const enterBtn = $('#net-enter-prov');
if (enterBtn) enterBtn.addEventListener('click', () => networkAction('enter_provisioning', '进入配网会切换到 SoftAP（WingForce-XXXX，http://192.168.4.1），当前网络连接将断开。继续？'));
const clearBtn = $('#net-wifi-clear');
if (clearBtn) clearBtn.addEventListener('click', () => networkAction('wifi_clear', '清除 WiFi 凭据只清空 WingForceNet（不影响 WingStudioCable 的 10 项标定），设备将重启/进入配网。继续？'));
const hLoad = $('#h-load'); if (hLoad) hLoad.addEventListener('click', loadHistory);
const hRange = $('#h-range'); if (hRange) hRange.addEventListener('change', hideHistoryError);
const otaUpload = $('#ota-upload'); if (otaUpload) otaUpload.addEventListener('click', uploadFirmware);
const otaFile = $('#ota-file'); if (otaFile) otaFile.addEventListener('change', onOtaFileChange);
const otaRefresh = $('#ota-refresh'); if (otaRefresh) otaRefresh.addEventListener('click', refreshOtaState);
let resizeTimer = null;
window.addEventListener('resize', () => {
if (resizeTimer) clearTimeout(resizeTimer);
resizeTimer = setTimeout(() => { if (state.tab === 'history') drawHistoryCharts(); }, 150);
});
window.addEventListener('online', kickStatus);
document.addEventListener('visibilitychange', () => { if (!document.hidden) kickStatus(); });
}
function init() {
buildChannelCards();
buildLegends();
buildWifiErrorTable();
initConfigProfileLabels();
bindEvents();
registerServiceWorker();
const initial = (location.hash || '').replace(/^#/, '');
const tab = TABS.indexOf(initial) >= 0 ? initial : 'dashboard';
showTab(tab, true);
renderEvents();
renderTelemetryMeta();
updateActionButtons();
kickStatus();
startTelemetryPolling(); 
wsConnect();
}
if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', init);
else init();
})();
