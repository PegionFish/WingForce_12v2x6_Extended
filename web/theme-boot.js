// WingForce theme boot: <head> 内同步执行；只应用运行时预先生成并净化的扁平表 wf.theme.boot，位图永不在此处理。
(function (w, d) {
  'use strict';
  try {
    var ls = w.localStorage;
    if (!ls || !d) return;
    var raw = ls.getItem('wf.theme.boot');
    if (!raw) return;
    var t = JSON.parse(raw);
    if (!t || typeof t !== 'object' || t.v !== 1) return;
    var html = d.documentElement;
    if (!html || !html.style || !html.setAttribute) return;
    var RE_VAR = /^--th-[a-z0-9-]{1,32}$/;
    // 值字符集在合同正则上放行 "-"（system-ui / sans-serif 等字体栈必需），仍拒绝引号、分号、冒号、反斜杠等注入字符
    var RE_VAL = /^[#a-zA-Z0-9 ,.%()\/-]{1,64}$/;
    var RE_ATTR = /^th-[a-z]{1,16}$/;
    var RE_AVAL = /^[a-z0-9-]{1,24}$/;
    var vars = t.vars, attrs = t.attrs, k, v, n = 0;
    if (vars && typeof vars === 'object') {
      for (k in vars) {
        if (!Object.prototype.hasOwnProperty.call(vars, k)) continue;
        if (++n > 128) break;
        if (k === '--th-bg-image' || k === '--th-logo') continue;
        v = vars[k];
        if (RE_VAR.test(k) && typeof v === 'string' && RE_VAL.test(v)) html.style.setProperty(k, v);
      }
    }
    n = 0;
    if (attrs && typeof attrs === 'object') {
      for (k in attrs) {
        if (!Object.prototype.hasOwnProperty.call(attrs, k)) continue;
        if (++n > 64) break;
        v = attrs[k];
        if (RE_ATTR.test(k) && typeof v === 'string' && RE_AVAL.test(v)) html.setAttribute('data-' + k, v);
      }
    }
  } catch (e) {}
})(window, document);
