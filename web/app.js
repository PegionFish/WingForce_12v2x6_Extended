// WingForce 12V-2X6 Extended WebUI — vanilla JS SPA, no external libraries, offline-capable.
'use strict';
(function () {
const API = '/api/v1';
const WS_URL = (location.protocol === 'https:' ? 'wss' : 'ws') + '://' + location.host + '/api/v1/ws';
const WS_BACKOFF_MS = [1000, 2000, 4000, 8000, 16000, 30000];
const STATUS_POLL_MS = 5000, TELEMETRY_POLL_MS = 1000, OTA_MAX_BYTES = 3342336; 
const TABS = ['dashboard', 'history', 'config', 'test', 'ota', 'network', 'theme'];
const CH_COLORS = ['#4fc3f7', '#ffb74d', '#81c784', '#e57373', '#ba68c8', '#f06292'];
const TFT_THEME_FALLBACK = ['深色工业', '浅色纸感', '高对比', '灰阶告警', '夜视琥珀', '单色电子纸'];
const TFT_LANG_FALLBACK = ['中文', 'English'];
const CONFIG_FIELD_KEYS = ['ScreenRotation', 'tft_theme', 'tft_lang', 'ShuntResistance', 'CurrCorrectRate', 'FanControlType', 'FanOnTMP',
'AlarmTMP', 'AlarmCurrent', 'AlarmTimeOut', 'ProtectionCurr', 'ProtectionTMP',
'sampling_profile', 'wifi_ssid', 'wifi_password', 'ap_always', 'ntp_enabled', 'mqtt_enabled'];
const EVENT_LABELS = { warning_on: '报警触发', warning_off: '报警解除', protection_on: '保护触发', protection_off: '保护解除',
sensor_fault: '传感器故障', sensor_recovered: '传感器恢复', fan_on: '风扇开启', fan_off: '风扇关闭', ota_state: 'OTA 状态变化' };
const WIFI_ERRORS = [
['WIFI_NO_AP_FOUND', '找不到该 WiFi', '确认是 2.4G、未隐藏、距离近'],
['WIFI_AUTH_FAIL', '密码错误', '确认 WPA2 密码'],
['WIFI_DHCP_TIMEOUT', '获取 IP 超时', '检查路由器 DHCP'],
['WIFI_CONNECT_TIMEOUT', '连接超时', '信号弱或距离远'],
['WIFI_SCAN_BUSY', '正在扫描', '稍后重试'],
['WIFI_AP_WINDOW_EXPIRED', '配网窗口已关闭', '重新上电或进入配网'],
['WIFI_STORAGE_FAILED', '保存失败', '重试'],
['WIFI_INTERNAL', '内部错误', '重试']
];
const WIFI_ERROR_HELP = {};
WIFI_ERRORS.forEach((a) => { WIFI_ERROR_HELP[a[0]] = { meaning: a[1], hint: a[2] }; });
const OTA_ERROR_HINTS = {
INVALID_IMAGE: '固件文件无效', OTA_BUSY: '正在上传', PAYLOAD_TOO_LARGE: '文件过大',
UNSUPPORTED_MEDIA_TYPE: '文件类型不支持', OTA_WRITE_FAILED: '写入失败',
OTA_UNAVAILABLE: '无法写入', TOO_MANY_REQUESTS: '请求过快'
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
setText('#d-stream-mode', state.wsConnected ? '· 实时' : '· 轮询');
}
function wsConnect() {
if (typeof WebSocket === 'undefined') { setConn('离线轮询', 'warn'); startTelemetryPolling(); return; }
let ws;
try { ws = new WebSocket(WS_URL); } catch (e) { scheduleWsReconnect(); return; }
state.ws = ws;
setConn('连接中…', 'warn');
ws.onopen = () => {
if (state.ws !== ws) return;
state.wsConnected = true; state.wsAttempt = 0;
stopTelemetryPolling();
setConn('实时已连接', 'ok');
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
setConn('重连中…', 'warn');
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
toast('设备已重启', 'warn');
state.history.loaded = false; state.history.samples = []; state.otaState = null;
kickStatus();
}
state.lastUptimeMs = up;
}
setConn('实时已连接', 'ok');
}
function onWsEvent(d) {
const name = String(d.event || 'event');
const text = EVENT_LABELS[name] || name;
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
const text = '连接错误：' + (e.code || 'UNKNOWN') + (e.message ? ' — ' + e.message : '');
pushEvent(text, 'err');
toast(text, 'err', 5000);
}
function startTelemetryPolling() {
if (state.telemetryPollTimer) return;
fetchTelemetryOnce();
state.telemetryPollTimer = setInterval(fetchTelemetryOnce, TELEMETRY_POLL_MS);
setText('#d-stream-mode', '· 轮询');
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
toast('设备已重启', 'warn');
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
if (badge) { badge.textContent = '无数据'; badge.className = 'badge muted'; badge.hidden = false; }
if (card) card.classList.add('invalid');
continue;
}
const valid = ch.valid !== false;
setText('#ch-v-' + n, num(ch.v, 3)); setText('#ch-i-' + n, num(ch.i, 3)); setText('#ch-p-' + n, num(ch.p, 2));
if (badge) { badge.textContent = '无效'; badge.className = 'badge bad'; badge.hidden = valid; }
if (card) card.classList.toggle('invalid', !valid);
}
setText('#d-total', num(t.total_power_w, 2));
setText('#d-cable', num(t.cable_temp_c, 3));
setText('#d-board', num(t.board_temp_c, 3));
setText('#test-telemetry', '采样 ' + (t.seq !== undefined ? t.seq : '—') + ' · ' + (t.sense_cut ? 'SENSE 已切断' : 'SENSE 正常'));
}
function renderTelemetryMeta() {
if (state.telemetryError) {
const e = state.telemetryError;
let msg = '遥测失败：' + (e.code === 'SENSOR_UNAVAILABLE' ? '传感器离线' : (e.code === 'TOO_MANY_REQUESTS' ? '请求过快' : errString(e)));
setText('#d-meta', msg);
return;
}
const t = state.telemetry;
if (!t) { setText('#d-meta', '等待数据…'); return; }
setText('#d-meta', '');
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
el.textContent = '状态获取失败：' + errString(err);
el.className = 'alert warn'; el.hidden = false;
} else { el.hidden = true; el.textContent = ''; }
}
const code = err ? err.code : null;
if (code !== state.lastStatusProblemCode) {
state.lastStatusProblemCode = code;
if (err && code !== 'NETWORK_ERROR') toast('状态获取失败', 'warn');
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
setText('#wifi-state', '等待切换网络…');
showWifiMessage('info', '设备正在切换网络，请稍后重新访问。');
renderWifiPendingBox();
}
return false;
} finally { state.statusBusy = false; }
}
function syncTftThemeOptions(st) {
const sel = $('#cfg-tft-theme');
if (!sel) return;
const list = st && Array.isArray(st.tft_themes) ? st.tft_themes.filter((x) => typeof x === 'string') : [];
const names = list.length ? list : TFT_THEME_FALLBACK;
const cur = [];
for (let i = 0; i < sel.options.length; i++) cur.push(sel.options[i].textContent);
if (cur.length === names.length && cur.every((t, i) => t === names[i])) return;
const prev = sel.value;
sel.textContent = '';
names.forEach((name, i) => {
const opt = document.createElement('option');
opt.value = String(i);
opt.textContent = name;
sel.appendChild(opt);
});
let want = prev;
if (want === '' || want === null || want === undefined) {
if (state.configOriginal && state.configOriginal.tft_theme !== undefined && state.configOriginal.tft_theme !== null) want = state.configOriginal.tft_theme;
else if (state.status && state.status.tft_theme !== undefined && state.status.tft_theme !== null) want = state.status.tft_theme;
}
if (want !== '' && want !== null && want !== undefined) sel.value = String(want);
}
function syncTftLangOptions(st) {
const sel = $('#cfg-tft-lang');
if (!sel) return;
const list = st && Array.isArray(st.tft_langs) ? st.tft_langs.filter((x) => typeof x === 'string') : [];
const names = list.length ? list : TFT_LANG_FALLBACK;
const cur = [];
for (let i = 0; i < sel.options.length; i++) cur.push(sel.options[i].textContent);
if (cur.length === names.length && cur.every((t, i) => t === names[i])) return;
const prev = sel.value;
sel.textContent = '';
names.forEach((name, i) => {
const opt = document.createElement('option');
opt.value = String(i);
opt.textContent = name;
sel.appendChild(opt);
});
let want = prev;
if (want === '' || want === null || want === undefined) {
if (state.configOriginal && state.configOriginal.tft_lang !== undefined && state.configOriginal.tft_lang !== null) want = state.configOriginal.tft_lang;
else if (state.status && state.status.tft_lang !== undefined && state.status.tft_lang !== null) want = state.status.tft_lang;
}
if (want !== '' && want !== null && want !== undefined) sel.value = String(want);
}
function renderStatus() {
const st = state.status;
if (!st || typeof st !== 'object') return;
syncTftThemeOptions(st);
syncTftLangOptions(st);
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
if (a.sense_cut || t.sense_cut) p.push('SENSE 已切断');
if (a.test_protection) p.push('保护测试中');
el.className = 'banner red';
el.textContent = '⛔ ' + p.join(' · ') + ' · 数据已冻结，请到“保护测试”页解除保护';
el.hidden = false;
} else if (warning) {
const p = [];
if (a.warning) p.push('报警中');
if (sensors.fault) p.push('传感器异常');
if (a.test_warning) p.push('报警测试中');
el.className = 'banner orange';
el.textContent = '⚠ ' + p.join(' · ');
el.hidden = false;
} else { el.hidden = true; el.textContent = ''; el.className = 'banner'; }
}
function renderDashboardStatus(st) {
const fan = st.fan || {}, modeNames = { 0: '自动', 1: '常关', 2: '常开' };
setText('#d-fan', (fan.on ? '开启' : '关闭') + ' · ' + (modeNames[fan.mode] !== undefined ? modeNames[fan.mode] : '自动'));
const smp = st.sampling || {};
const pnames = { compat: '兼容', balanced: '均衡', performance: '性能', experimental: '实验' };
setText('#d-sampling', (pnames[smp.profile] || smp.profile || '—') + ' · ' + num(smp.target_hz, 0) + ' Hz（实测 ' + num(smp.measured_hz, 0) + ' Hz）');
renderAlarmChips(st.alarm || {});
const sn = st.sensors || {};
const missing = [];
if (!sn.ina3221_0x40) missing.push('INA-40');
if (!sn.ina3221_0x41) missing.push('INA-41');
if (!sn.tmp117_0x49) missing.push('TMP-49');
if (!sn.tmp117_0x48) missing.push('TMP-48');
setText('#d-sensors', missing.length ? '异常：' + missing.join('、') : '全部在线');
setText('#d-uptime', formatUptime(Number(st.uptime_ms)));
const fw = st.firmware || {};
setText('#d-firmware', fw.version || '—');
const w = st.wifi || {};
let wifi = '未连接';
if (w.connected) wifi = '已连接 ' + (w.ssid || '');
else if (w.mode === 'AP' || w.mode === 'AP_STA') wifi = '配网热点 ' + (w.ssid || '');
if (w.connected && w.rssi_dbm !== null && w.rssi_dbm !== undefined) wifi += ' · ' + w.rssi_dbm + ' dBm';
setText('#d-wifi', wifi);
setText('#d-ip', w.ip || '—');
setText('#d-mdns', w.mdns || '—');
const dv = st.device || {};
let dev = dv.chip || '—';
if (dv.flash_bytes) dev += ' · ' + Math.round(dv.flash_bytes / 1048576) + ' MB Flash';
if (dv.psram_bytes) dev += ' · ' + Math.round(dv.psram_bytes / 1048576) + ' MB PSRAM';
setText('#d-device', dev);
}
function renderAlarmChips(a) {
const root = $('#d-alarm');
if (!root) return;
const parts = [];
if (a.protection) parts.push('保护已触发');
else if (a.warning) parts.push('报警中');
if (a.sense_cut) parts.push('SENSE 已切断');
if (a.test_warning) parts.push('报警测试中');
if (a.test_protection) parts.push('保护测试中');
root.textContent = parts.length ? parts.join(' · ') : '正常';
}
function setFlag(sel, val) {
const el = $(sel);
if (!el) return;
el.textContent = val ? '是' : '否';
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
setText('#test-warning-count', String(count));
setText('#test-fault', sn.fault ? '异常（不切断 SENSE）' : '正常');
const frozen = $('#test-frozen');
if (frozen) {
if (a.protection) {
frozen.className = 'alert err';
frozen.textContent = '保护已触发，数据已冻结。请点击“解除保护”恢复。';
frozen.hidden = false;
} else { frozen.hidden = true; frozen.textContent = ''; }
}
}
function historyInfoText(st) {
if (!st || !st.history) return '—';
const cap = Number(st.history.capacity_samples) || 0, ret = Number(st.history.retention_ms) || 0;
if (cap === 0) return '无历史缓冲';
return '保留约 ' + (ret / 1000).toFixed(0) + ' 秒（' + cap + ' 条）';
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
[10, 30, 60].forEach((s) => { if (ret >= s * 1000) opts.push([String(s), s + ' 秒']); });
opts.push(['all', '全部（约 ' + (ret / 1000).toFixed(0) + ' 秒）']);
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
if (!st || !st.history) { showHistoryError('无法读取历史信息'); return; }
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
setText('#h-state', '加载中…');
try {
const r = await apiJson(query, { cache: 'no-store' });
if (!r.ok) {
const code = r.error.code;
let msg = '加载失败：' + errString(r.error);
if (code === 'BUFFER_UNAVAILABLE') msg = '无历史缓冲';
else if (code === 'INVALID_RANGE') msg = '时间范围无效';
else if (code === 'LIMIT_EXCEEDED') msg = '数据过多，请缩小时间范围';
else if (code === 'PAYLOAD_TOO_LARGE') msg = '数据过多，请缩小时间范围';
else if (code === 'TOO_MANY_REQUESTS') msg = '请求过快，请稍后重试';
showHistoryError(msg);
setText('#h-state', '加载失败');
return;
}
const d = r.data || {};
const samples = Array.isArray(d.samples) ? d.samples : [];
state.history.samples = samples; state.history.loaded = true;
let stext = '已加载 ' + samples.length + ' 条' + (d.truncated ? '（已截断）' : '');
setText('#h-state', stext);
drawHistoryCharts();
} finally {
state.history.busy = false;
if (btn) { btn.disabled = true; setTimeout(() => { btn.disabled = false; }, 550); } 
}
}
function themeColors() {
try {
if (window.WFTheme && typeof window.WFTheme.colors === 'function') {
const c = window.WFTheme.colors();
if (Array.isArray(c) && c.length >= 6) return c;
}
} catch (e) {  }
return CH_COLORS;
}
function themeVar(name, fallback) {
try {
if (window.WFTheme && typeof window.WFTheme.cssVar === 'function') {
const v = window.WFTheme.cssVar(name);
if (v) return v;
}
} catch (e) {  }
return fallback;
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
ctx.fillStyle = themeVar('chart-bg', '#0c131a'); ctx.fillRect(0, 0, w, h);
const gridColor = themeVar('chart-grid', '#1c2835');
const axisColor = themeVar('muted', '#8ea1b3');
let axisFont = 'system-ui, -apple-system, "Segoe UI", sans-serif';
try { axisFont = getComputedStyle(document.body).fontFamily || axisFont; } catch (e) {  }
ctx.font = '11px ' + axisFont;
ctx.textBaseline = 'middle';
if (!samples.length) {
ctx.fillStyle = axisColor; ctx.textAlign = 'center';
ctx.fillText('暂无数据，请点击「加载」', w / 2, h / 2);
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
ctx.fillStyle = axisColor; ctx.textAlign = 'center';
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
ctx.lineWidth = 1; ctx.strokeStyle = gridColor; ctx.fillStyle = axisColor; ctx.textAlign = 'right';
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
ctx.strokeStyle = gridColor;
ctx.beginPath(); ctx.moveTo(Math.round(px) + 0.5, padT); ctx.lineTo(Math.round(px) + 0.5, padT + plotH); ctx.stroke();
ctx.fillStyle = axisColor;
ctx.fillText((maxX >= 10 ? xv.toFixed(0) : xv.toFixed(1)) + ' s', px, padT + plotH + 7);
}
ctx.textBaseline = 'middle';
const colors = themeColors();
for (let j = 0; j < 6; j++) {
ctx.strokeStyle = colors[j]; ctx.lineWidth = 1.5; ctx.lineJoin = 'round'; ctx.lineCap = 'round';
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
if (count === 1) { ctx.fillStyle = colors[j]; ctx.beginPath(); ctx.arc(sx, sy, 2.5, 0, Math.PI * 2); ctx.fill(); }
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
o.textContent = base + (ok ? '' : '（未解锁）');
}
});
if (unlocked) {
const names = { compat: '兼容', balanced: '均衡', performance: '性能', experimental: '实验' };
setText('#cfg-profile-note', '可用档位：' + unlocked.map((v) => names[v] || v).join(' / '));
} else setText('#cfg-profile-note', '');
}
function fillConfigForm(cfg) {
const form = $('#config-form');
if (!form || !cfg) return;
CONFIG_FIELD_KEYS.forEach((key) => {
const el = form.elements[key];
if (!el) return;
if (key === 'tft_theme' || key === 'tft_lang') {
if (!el.options || !el.options.length) return;
if (!Object.prototype.hasOwnProperty.call(cfg, key) || cfg[key] === null || cfg[key] === undefined) return;
const tv = String(cfg[key]);
if (!Array.prototype.some.call(el.options, (o) => o.value === tv)) return;
el.value = tv;
return;
}
if (key === 'wifi_password') { el.value = ''; return; } 
if (el.type === 'checkbox') { el.checked = !!cfg[key]; return; }
const v = cfg[key];
el.value = (v === null || v === undefined) ? '' : String(v);
});
state.configOriginal = Object.assign({}, cfg);
setText('#cfg-wifi-note', cfg.wifi_configured ? '已保存 WiFi 凭据' : '尚未配置 WiFi');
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
setText('#cfg-state', '已刷新');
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
if (key === 'tft_theme' || key === 'tft_lang') {
if (!Object.prototype.hasOwnProperty.call(orig, key)) return;
if (el.value === '' || !el.options || !el.options.length) return;
}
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
if (localErrors.length) { showConfigMessage('err', '输入有误：' + localErrors.join('；')); return; }
const keys = Object.keys(payload);
if (!keys.length) { showConfigMessage('info', '没有修改'); return; }
state.configBusy = true;
const btn = $('#cfg-submit');
if (btn) btn.disabled = true;
setText('#cfg-state', '保存中…');
try {
const r = await apiJson('/config', { method: 'PUT', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(payload) });
if (r.ok) {
const d = r.data || {}, applied = Array.isArray(d.applied) ? d.applied : [], rejected = Array.isArray(d.rejected) ? d.rejected : [];
if (r.status === 202 || (d.pending && String(d.pending).indexOf('wifi') >= 0)) {
showConfigMessage('ok', '已保存，正在验证 WiFi 连接；成功后请切回原 WiFi 访问新地址。');
} else {
showConfigMessage('ok', '已保存');
}
setText('#cfg-applied', applied.length ? '已生效：' + applied.join('、') : '');
let cfg = (d.config && typeof d.config === 'object') ? d.config : null;
if (!cfg) { const f = await fetchConfig(); if (f.ok) cfg = f.config; }
if (cfg) { fillConfigForm(cfg); setText('#cfg-raw', JSON.stringify(cfg, null, 2)); }
else setText('#cfg-raw', '刷新失败');
form.elements.wifi_password.value = '';
setText('#cfg-state', '');
kickStatus();
} else {
const e = r.error;
let text = '保存失败：' + errString(e);
if (e.code === 'PROFILE_LOCKED') text += '（档位未解锁）';
else if (e.code === 'VALIDATION_FAILED') text += '（字段 ' + (e.field || '?') + ' 无效）';
else if (e.code === 'TOO_MANY_REQUESTS') text += '（请求过快）';
showConfigMessage('err', text);
setText('#cfg-applied', '');
setText('#cfg-state', '');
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
if (!window.confirm('保护测试会真实拉低 GPIO8、切断显卡 SENSE 信号。确定继续？')) return;
}
state.actionBusy = true; updateActionButtons();
showTestResult('info', '执行中…');
try {
const body = { action: action };
if (enable !== undefined) body.enable = !!enable;
const r = await apiJson('/actions', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) });
if (r.ok) {
const d = r.data || {};
showTestResult('ok', '已执行');
toast('已执行', 'ok');
pushEvent('动作：' + action, 'info');
kickStatus();
} else {
const e = r.error;
let msg = '执行失败：' + errString(e);
if (e.code === 'PROTECTION_ACTIVE') msg = '保护已触发，请先解除保护';
else if (e.code === 'ACTION_BUSY') msg = '操作进行中，请稍后再试';
else if (e.code === 'TOO_MANY_REQUESTS') msg = '请求过快';
showTestResult('err', msg);
toast('执行失败', 'err');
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
if (dv.flash_bytes !== undefined) parts.push(Math.round(dv.flash_bytes / 1048576) + ' MB Flash');
if (dv.psram_bytes) parts.push(Math.round(dv.psram_bytes / 1048576) + ' MB PSRAM');
setText('#ota-fw-device', parts.length ? parts.join(' · ') : '—');
if (!state.otaState && st && st.ota) renderOtaState(st.ota);
}
function renderOtaState(ota) {
ota = ota || {};
const stNames = { idle: '空闲', receiving: '接收中', verifying: '校验中', pending_verify: '待验证', done: '完成', failed: '失败', rolled_back: '已回滚' };
setText('#ota-state', stNames[ota.state] || ota.state || '—');
setText('#ota-bytes', (ota.received_bytes !== undefined ? ota.received_bytes : '—') + ' / ' + (ota.total_bytes !== undefined ? ota.total_bytes : '—'));
setText('#ota-partition', ota.target_partition || '—');
setText('#ota-last-error', ota.last_error || '无');
setText('#ota-can-rollback', ota.can_rollback === undefined || ota.can_rollback === null ? '—' : (ota.can_rollback ? '是' : '否'));
}
function showOtaMessage(cls, text) { const el = $('#ota-msg'); if (el) { el.className = 'alert ' + (cls || 'info'); el.textContent = text; el.hidden = false; } }
async function refreshOtaState() {
const r = await apiJson('/ota', { cache: 'no-store' });
if (r.ok && r.data) { state.otaState = r.data; renderOtaState(r.data); setText('#ota-refresh-note', '已刷新'); }
else {
setText('#ota-refresh-note', '刷新失败');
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
setText('#ota-refresh-note', '轮询中…');
if (r.data.state === 'done' || r.data.state === 'failed' || r.data.state === 'rolled_back') stopOtaPolling();
} else {
state.otaPollFails++;
if (state.otaPollFails >= 3) {
stopOtaPolling();
setText('#ota-refresh-note', '设备正在重启…');
}
}
if (state.otaPollCount > 90) stopOtaPolling();
}, 1000);
}
function onOtaFileChange() {
const input = $('#ota-file'), file = input && input.files && input.files[0];
if (!file) { setText('#ota-upload-state', '未选择文件'); return; }
setText('#ota-upload-state', '已选择：' + file.name + '（' + Math.round(file.size / 1024) + ' KB）' + (file.size > OTA_MAX_BYTES ? ' · 超过上限' : ''));
}
function uploadFirmware() {
const input = $('#ota-file'), file = input && input.files && input.files[0], msg = $('#ota-msg');
if (msg) { msg.hidden = true; msg.textContent = ''; }
if (!file) { showOtaMessage('err', '请先选择固件文件'); return; }
if (!/\.bin$/i.test(file.name)) { showOtaMessage('err', '仅支持 .bin 文件'); return; }
if (file.size <= 0) { showOtaMessage('err', '文件为空'); return; }
if (file.size > OTA_MAX_BYTES) { showOtaMessage('err', '文件超过分区上限'); return; }
if (state.otaUploading) return;
state.otaUploading = true;
const btn = $('#ota-upload'), bar = $('#ota-bar');
if (btn) btn.disabled = true;
if (bar) bar.style.width = '0%';
setText('#ota-upload-state', '上传中 0%…');
startOtaPolling();
const fd = new FormData();
fd.append('firmware', file, file.name);
const xhr = new XMLHttpRequest();
xhr.open('POST', API + '/ota', true);
xhr.upload.onprogress = (ev) => {
if (ev.lengthComputable) {
const pct = Math.min(100, Math.round((ev.loaded / ev.total) * 100));
if (bar) bar.style.width = pct + '%';
setText('#ota-upload-state', '上传中 ' + pct + '%');
} else setText('#ota-upload-state', '上传中…');
};
xhr.onload = () => {
state.otaUploading = false; if (btn) btn.disabled = false;
let data = null;
try { data = JSON.parse(xhr.responseText); } catch (e) { data = null; }
if (xhr.status >= 200 && xhr.status < 300) {
if (bar) bar.style.width = '100%';
if (data) { state.otaState = data; renderOtaState(data); }
const rebootMs = (data && Number(data.reboot_in_ms)) ? Number(data.reboot_in_ms) : 1500;
showOtaMessage('ok', '上传成功，设备将在约 ' + (rebootMs / 1000).toFixed(1) + ' 秒后重启，请等待约 10 秒再访问。');
setText('#ota-upload-state', '上传完成，等待重启…');
toast('上传成功，设备即将重启', 'ok', 6000);
pushEvent('OTA 上传成功', 'ok');
startOtaPolling(); 
} else {
const e = makeError(xhr.status, xhr.statusText, data);
let text = '上传失败：' + errString(e);
if (OTA_ERROR_HINTS[e.code]) text += '（' + OTA_ERROR_HINTS[e.code] + '）';
showOtaMessage('err', text);
setText('#ota-upload-state', '上传失败');
toast('上传失败', 'err', 6000);
refreshOtaState();
}
};
xhr.onerror = () => {
state.otaUploading = false; if (btn) btn.disabled = false;
showOtaMessage('err', '上传中断或网络断开');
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
const modeNames = { STA: 'STA', AP: 'AP 配网热点', AP_STA: 'AP+STA', OFF: '关闭' };
setText('#net-mode', modeNames[w.mode] || w.mode || '—');
setText('#net-connected', w.connected ? '已连接' : '未连接');
setText('#net-ssid', w.ssid || '—');
setText('#net-ip', w.ip || '—');
setText('#net-mdns', w.mdns || '—');
setText('#net-rssi', (w.rssi_dbm === null || w.rssi_dbm === undefined) ? '—' : w.rssi_dbm + ' dBm');
setText('#net-auth', w.auth || '—');
if (w.last_error) {
const h = WIFI_ERROR_HELP[w.last_error];
setText('#net-last-error', h ? h.meaning : w.last_error);
} else setText('#net-last-error', '无');
const extra = [];
if (w.ap_ssid) extra.push('配网热点：' + w.ap_ssid);
if (typeof w.ap_window_remaining_s === 'number') extra.push('剩余 ' + w.ap_window_remaining_s + ' 秒');
setText('#net-ap-extra', extra.length ? extra.join(' · ') : '');
}
function showWifiMessage(cls, text) { const el = $('#wifi-msg'); if (el) { el.className = 'alert ' + (cls || 'info'); el.textContent = text; el.hidden = false; } }
function renderWifiPendingBox() {
const box = $('#wifi-pending');
if (!box) return;
const p = state.wifiPending;
if (!p) { box.hidden = true; box.textContent = ''; return; }
const elapsed = Math.floor((Date.now() - p.startedAt) / 1000);
box.className = 'alert info'; box.hidden = false;
box.textContent = '正在连接 ' + p.ssid + '… 已等待 ' + elapsed + ' 秒';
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
showWifiMessage('err', '连接失败：' + (h ? h.meaning : err));
setText('#wifi-state', '连接失败');
clearWifiPending();
return;
}
const connectedOk = w.connected && (w.mode === 'STA' || w.mode === 'AP_STA') && (!w.ssid || w.ssid === p.ssid);
if (connectedOk && (!p.baselineConnectedSame || p.sawDisconnect || elapsed > 15000)) {
const ip = w.ip || '—', mdns = w.mdns || '';
showWifiMessage('ok', '已连接 ' + (w.ssid || p.ssid) + '，IP ' + ip + (mdns ? '，mDNS ' + mdns : ''));
setText('#wifi-state', '已连接');
clearWifiPending();
return;
}
if (elapsed > p.timeoutMs) {
showWifiMessage('warn', '等待超时，请查看设备状态');
setText('#wifi-state', '超时');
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
if (ssid === '' || sl > 32) { showWifiMessage('err', 'WiFi 名称需为 1–32 字节'); return; }
if (password !== '' && (pl < 8 || pl > 63)) { showWifiMessage('err', '密码需为 8–63 字节，或留空'); return; }
if (state.wifiPending) { state.wifiPending = null; renderWifiPendingBox(); scheduleStatus(); }
state.wifiBusy = true;
const btn = $('#wifi-submit');
if (btn) btn.disabled = true;
const msgEl = $('#wifi-msg'); if (msgEl) { msgEl.hidden = true; msgEl.textContent = ''; }
setText('#wifi-state', '连接中…');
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
showWifiMessage('ok', '已提交，正在验证连接…');
renderWifiPendingBox();
scheduleStatus(1500);
} else {
const e = r.error;
let msg = '连接失败：' + errString(e);
if (e.code === 'VALIDATION_FAILED') msg = '输入无效：' + (e.field || '');
else if (e.code === 'WIFI_AP_WINDOW_EXPIRED') msg = '配网窗口已关闭';
else if (e.code === 'WIFI_STORAGE_FAILED') msg = '保存失败';
else if (e.code === 'TOO_MANY_REQUESTS') msg = '请求过快';
showWifiMessage('err', msg);
setText('#wifi-state', '提交失败');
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
btn.textContent = state.scanBusy ? '扫描中…' : (left > 0 ? '扫描（' + left + 's）' : '扫描');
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
p.textContent = '未发现热点';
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
if (auth === 'WPA2') { bt = 'WPA2'; bc = 'ok'; }
else if (auth === 'WPA2_WPA3' || auth === 'WPA3') { bt = auth + '（未验证）'; bc = 'warn'; }
else if (auth === 'WEP') { bt = 'WEP'; bc = 'warn'; }
else if (auth === 'WPA') { bt = 'WPA'; bc = 'warn'; }
else if (auth === 'OPEN') { bt = '开放'; bc = 'muted'; }
badge.className = 'badge ' + bc; badge.textContent = bt;
main.appendChild(ssidEl); main.appendChild(badge);
const meta = document.createElement('div'); meta.className = 'ap-meta';
meta.textContent = (Number.isFinite(Number(ap.rssi_dbm)) ? '信号 ' + ap.rssi_dbm + ' dBm' : '信号 —') +
' · 信道 ' + (ap.channel !== undefined ? ap.channel : '—');
row.appendChild(main); row.appendChild(meta);
row.addEventListener('click', () => {
const inp = $('#wifi-ssid'); if (inp) inp.value = ap.ssid;
const pw = $('#wifi-password'); if (pw) pw.focus();
setText('#wifi-state', '已选择：' + ap.ssid);
});
root.appendChild(row);
});
}
async function scanWifi() {
if (state.scanBusy || Date.now() < state.scanCooldownUntil) return;
state.scanBusy = true; updateScanButton();
const errEl = $('#net-scan-error'); if (errEl) { errEl.hidden = true; errEl.textContent = ''; }
setText('#net-scan-state', '扫描中…');
try {
const r = await apiJson('/wifi/scan', { cache: 'no-store' });
if (r.ok) {
const aps = (r.data && Array.isArray(r.data.aps)) ? r.data.aps : [];
renderApList(aps);
setText('#net-scan-state', '找到 ' + aps.length + ' 个热点');
startScanCooldown(5000);
} else {
const e = r.error;
let msg = '扫描失败，请重试';
if (e.code === 'WIFI_SCAN_BUSY') { msg = '正在扫描，请稍后'; startScanCooldown(2500); }
else if (e.code === 'TOO_MANY_REQUESTS') { msg = '请求过快，请稍后'; startScanCooldown(5000); }
else if (e.code === 'WIFI_SCAN_FAILED') { startScanCooldown(5000); }
showScanError(msg);
setText('#net-scan-state', '');
}
} finally { state.scanBusy = false; updateScanButton(); }
}
function showNetActionMessage(cls, text) { const el = $('#net-action-msg'); if (el) { el.className = 'alert ' + (cls || 'info'); el.textContent = text; el.hidden = false; } }
async function networkAction(action, confirmText) {
if (confirmText && !window.confirm(confirmText)) return;
if (state.actionBusy || Date.now() < state.actionCooldownUntil) return;
state.actionBusy = true; updateActionButtons();
showNetActionMessage('info', '执行中…');
try {
const r = await apiJson('/actions', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ action: action }) });
if (r.ok) {
let msg = '已执行';
if (action === 'enter_provisioning') msg = '已进入配网，请连接热点 WingForce-XXXX（密码 11111111）';
else if (action === 'wifi_clear') msg = '已清除 WiFi 凭据，设备将重启进入配网';
showNetActionMessage('ok', msg);
toast('已执行', 'ok');
pushEvent('动作：' + action, 'info');
setTimeout(kickStatus, 800);
} else {
const e = r.error;
let msg = '执行失败：' + errString(e);
if (e.code === 'ACTION_BUSY') msg = '操作进行中，请稍后再试';
else if (e.code === 'TOO_MANY_REQUESTS') msg = '请求过快';
showNetActionMessage('err', msg);
toast('执行失败', 'err');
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
['错误码', '原因', '建议'].forEach((h) => { const th = document.createElement('th'); th.textContent = h; hr.appendChild(th); });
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
[['电压', 'ch-v-'], ['电流', 'ch-i-'], ['功率', 'ch-p-']].forEach(([label, idp]) => {
const row = document.createElement('div'); row.className = 'ch-row';
const lab = document.createElement('span'); lab.textContent = label;
const val = document.createElement('b'); val.id = idp + n; val.textContent = '—';
row.appendChild(lab); row.appendChild(val); card.appendChild(row);
});
root.appendChild(card);
}
}
function showTab(name, isInit) {
if (typeof name === 'string' && name.indexOf('wftheme=') === 0) return;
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
if (name.indexOf('wftheme=') === 0) return;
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
if (enterBtn) enterBtn.addEventListener('click', () => networkAction('enter_provisioning', '进入配网会断开当前网络并开启 WingForce-XXXX 热点（密码 11111111）。继续？'));
const clearBtn = $('#net-wifi-clear');
if (clearBtn) clearBtn.addEventListener('click', () => networkAction('wifi_clear', '清除 WiFi 凭据后设备将重启进入配网，不影响电流标定。继续？'));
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
function onThemeChange() {
if (state.tab === 'history') drawHistoryCharts();
if (state.telemetry) renderTelemetry(state.telemetry);
renderTelemetryMeta();
renderEvents();
renderStatus();
}
function init() {
buildChannelCards();
buildLegends();
buildWifiErrorTable();
initConfigProfileLabels();
bindEvents();
registerServiceWorker();
if (window.WFTheme && typeof window.WFTheme.onChange === 'function') {
window.WFTheme.onChange((type) => { if (type === 'apply' || type === 'revert') onThemeChange(); });
}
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
window.WFToast = toast;
})();
