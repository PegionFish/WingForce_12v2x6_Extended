// WingForce 主题 tab（M1）：内置主题卡片一键切换、恢复默认、存储降级提示。
'use strict';
(function () {
var DEFAULT_ID = 'dark-industrial';
var RADIUS_LABELS = [[0, '直角'], [5, '小圆角'], [10, '中圆角'], [Infinity, '大圆角']];
var DENSITY_LABELS = { compact: '紧凑', normal: '标准', spacious: '宽松' };
var SHADOW_LABELS = { sm: '阴影', md: '阴影', lg: '阴影', glow: '发光' };

function bind() {
var T = window.WFTheme;
var panel = document.getElementById('panel-theme');
var tabBtn = document.querySelector('#tabs button[data-tab="theme"]');
if (!T || !panel || typeof T.validate !== 'function' || typeof T.presets !== 'function') {
  if (tabBtn) tabBtn.hidden = true;
  panel.hidden = true;
  return;
}
var grid = panel.querySelector('.theme-grid');
if (!grid) return;
var revertBtn = document.getElementById('theme-revert');
var cards = [];
var currentId = '';
var hintShown = false;
var hintEl = null;

function notify(text, cls) {
  try { if (typeof window.WFToast === 'function') window.WFToast(text, cls); } catch (e) {  }
}

function showHint() {
  if (hintShown) return;
  hintShown = true;
  if (!hintEl) {
    hintEl = document.createElement('div');
    hintEl.className = 'alert warn';
    hintEl.textContent = '主题不会被保存，刷新后恢复默认';
    panel.insertBefore(hintEl, grid);
  }
  hintEl.hidden = false;
}

function tokenOf(pack, name) {
  var toks = pack.tokens || {};
  if (toks[name] != null) return toks[name];
  try {
    var reg = T.registry && T.registry.tokens && T.registry.tokens[name];
    if (reg && reg.default != null) return reg.default;
  } catch (e) {  }
  return '';
}

function shapeTags(pack) {
  var out = [];
  var r = parseFloat(tokenOf(pack, 'radius-md'));
  if (isFinite(r)) {
    var label = '大圆角';
    for (var i = 0; i < RADIUS_LABELS.length; i++) {
      if (r <= RADIUS_LABELS[i][0]) { label = RADIUS_LABELS[i][1]; break; }
    }
    out.push(label);
  }
  var d = tokenOf(pack, 'density');
  if (DENSITY_LABELS[d]) out.push(DENSITY_LABELS[d]);
  var s = tokenOf(pack, 'shadow');
  if (SHADOW_LABELS[s]) out.push(SHADOW_LABELS[s]);
  return out.join(' · ');
}

function refresh() {
  var id = DEFAULT_ID;
  try { var a = T.active(); if (a && typeof a.id === 'string') id = a.id; } catch (e) {  }
  currentId = id;
  for (var i = 0; i < cards.length; i++) {
    var c = cards[i], on = (c.id === id);
    c.btn.setAttribute('aria-pressed', on ? 'true' : 'false');
    c.badge.hidden = !on;
  }
  if (revertBtn) revertBtn.disabled = (id === DEFAULT_ID);
}

function failed() {
  try { T.revert(); } catch (e) {  }
  notify('切换失败，已恢复默认', 'err');
  refresh();
}

function pick(pack) {
  if (pack.id === currentId) return;
  var p;
  try { p = Promise.resolve(T.apply(pack.id)); } catch (e) { p = Promise.reject(e); }
  p.then(function (res) {
    if (res && res.ok) {
      notify('已切换：' + pack.name, 'ok');
      refresh();
    } else failed();
  }, failed);
}

function makeCard(pack) {
  var btn = document.createElement('button');
  btn.type = 'button';
  btn.className = 'card theme-card';
  btn.setAttribute('data-preset', pack.id);
  btn.setAttribute('aria-pressed', 'false');

  var top = document.createElement('span'); top.className = 'theme-top';
  var name = document.createElement('span'); name.className = 'theme-name'; name.textContent = pack.name;
  var badge = document.createElement('span'); badge.className = 'badge ok'; badge.textContent = '当前'; badge.hidden = true;
  top.appendChild(name); top.appendChild(badge); btn.appendChild(top);

  if (pack.desc) {
    var desc = document.createElement('span'); desc.className = 'theme-desc muted small'; desc.textContent = pack.desc;
    btn.appendChild(desc);
  }
  var sw = pack.preview && pack.preview.swatches;
  if (sw && sw.length) {
    var row = document.createElement('span'); row.className = 'theme-swatches';
    for (var i = 0; i < sw.length; i++) {
      var dot = document.createElement('span'); dot.className = 'theme-swatch';
      dot.setAttribute('aria-hidden', 'true'); dot.style.background = sw[i]; row.appendChild(dot);
    }
    btn.appendChild(row);
  }
  var tags = document.createElement('span'); tags.className = 'theme-tags muted small'; tags.textContent = shapeTags(pack);
  btn.appendChild(tags);

  btn.addEventListener('click', function () { pick(pack); });
  cards.push({ id: pack.id, btn: btn, badge: badge });
  grid.appendChild(btn);
}

function render() {
  var list;
  try { list = T.presets(); } catch (e) { list = null; }
  if (!Array.isArray(list)) return;
  for (var i = 0; i < list.length; i++) {
    var pack = null;
    try { var v = T.validate(list[i]); if (v && v.ok && v.pack) pack = v.pack; } catch (e) { pack = null; }
    if (pack) makeCard(pack);
  }
  refresh();
}

function onRevert() {
  if (currentId === DEFAULT_ID) return;
  try { T.revert(); } catch (e) {  }
  notify('已恢复默认', 'ok');
  refresh();
}

if (revertBtn) revertBtn.addEventListener('click', onRevert);
try {
  T.onChange(function (type) {
    if (type === 'storage-degraded') { showHint(); return; }
    if (type === 'apply' || type === 'revert') refresh();
  });
} catch (e) {  }
render();
var ok = true;
try { ok = T.storageOk(); } catch (e) { ok = true; }
if (ok === false) showHint();
}

function start() { try { bind(); } catch (e) {  } }
if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', start);
else start();
})();
