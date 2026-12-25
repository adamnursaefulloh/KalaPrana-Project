#pragma once
#include <pgmspace.h>

// FILE OTOMATIS dari web/index.html, jangan diedit manual.
const char PAGE[] PROGMEM = R"KALA(<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="color-scheme" content="dark">
<title>Kalaprana</title>
<style>
:root{--bg:#0e1014;--card:#171a21;--card2:#1d2129;--line:#272c36;--text:#e8eaed;--muted:#8b93a1;--accent:#4cc9a6;--ink:#06261d;--warn:#ffb454;--bad:#ff6b6b}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
body{margin:0;background:var(--bg);color:var(--text);font:16px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif}
.wrap{max-width:460px;margin:0 auto;padding:18px 16px 96px}
header{display:flex;align-items:center;justify-content:space-between;gap:10px}
.brand{display:flex;align-items:center;gap:10px}
h1{font-size:22px;margin:0;letter-spacing:.3px}
.sub{color:var(--muted);font-size:13px;margin:2px 0 14px}
.badge{font-size:12px;padding:4px 10px;border-radius:99px;border:1px solid var(--line);color:var(--muted);white-space:nowrap}
.badge.on{color:var(--accent);border-color:var(--accent)}
.badge.demo{color:var(--warn);border-color:var(--warn)}
.note{display:none;font-size:13px;color:var(--warn);background:#2a2216;border:1px solid #4a3a1c;border-radius:10px;padding:10px 12px;margin-bottom:12px}
.card{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:16px;margin-bottom:14px}
.card h2{font-size:12px;font-weight:600;color:var(--muted);text-transform:uppercase;letter-spacing:.8px;margin:0 0 12px}
.row{display:flex;justify-content:space-between;align-items:baseline;gap:12px}
.lbl{color:var(--muted);font-size:14px}
.big{font-size:30px;font-weight:600;font-variant-numeric:tabular-nums}
.big.dev{color:var(--accent)}
.hint{color:var(--muted);font-size:13px;margin-top:8px}
.tiles{display:grid;grid-template-columns:1fr 1fr;gap:10px}
.tile{background:var(--card2);border-radius:10px;padding:10px 12px}
.tile b{display:block;font-size:20px;font-weight:600;font-variant-numeric:tabular-nums}
.tile span{font-size:12px;color:var(--muted)}
.bar{height:5px;border-radius:3px;background:#2b303a;margin-top:6px;overflow:hidden}
.bar i{display:block;height:100%;width:0;background:var(--accent);transition:width .4s}
button{width:100%;padding:13px;border:0;border-radius:10px;font-family:inherit;font-size:16px;font-weight:600;background:var(--accent);color:var(--ink);margin-top:14px;cursor:pointer}
button.alt{background:var(--card2);color:var(--text);border:1px solid var(--line)}
button.danger{background:#2a1a1c;color:var(--bad);border:1px solid #4a2428}
button:active{transform:scale(.98)}
button:disabled{opacity:.5}
.two{display:grid;grid-template-columns:1fr 1fr;gap:10px}
.two button{margin-top:10px}
label.f{display:block;font-size:13px;color:var(--muted);margin-top:12px}
input[type=time],input[type=text],input[type=password],input[type=number],select{width:100%;padding:12px;margin-top:6px;border-radius:10px;border:1px solid var(--line);background:#11141a;color:var(--text);font-family:inherit;font-size:16px}
select{appearance:none;-webkit-appearance:none}
input:focus,select:focus,button:focus-visible{outline:2px solid var(--accent);outline-offset:1px}
input[type=range]{width:100%;margin:10px 0 0;accent-color:var(--accent)}
.switch{position:relative;display:flex;align-items:center;justify-content:space-between;gap:12px;margin-top:14px;cursor:pointer}
.switch input{position:absolute;opacity:0;width:0;height:0}
.track{flex:none;width:46px;height:26px;border-radius:99px;background:#2b303a;position:relative;transition:background .2s}
.track::after{content:"";position:absolute;top:3px;left:3px;width:20px;height:20px;border-radius:50%;background:#fff;transition:transform .2s}
.switch input:checked+.track{background:var(--accent)}
.switch input:checked+.track::after{transform:translateX(20px)}
.switch input:focus-visible+.track{outline:2px solid var(--accent);outline-offset:2px}
.check{display:flex;align-items:center;gap:8px;margin-top:10px;font-size:14px;color:var(--muted)}
table{width:100%;border-collapse:collapse;font-size:14px}
td{padding:7px 0;border-top:1px solid var(--line);vertical-align:top}
td:first-child{color:var(--muted);width:42%;padding-right:8px}
.sec{font-size:13px;color:var(--accent);margin:14px 0 2px;font-weight:600}
#toast{position:fixed;left:16px;right:16px;bottom:20px;max-width:428px;margin:0 auto;padding:12px 14px;border-radius:10px;font-size:15px;opacity:0;transform:translateY(12px);pointer-events:none;transition:all .25s;background:#222833;border:1px solid var(--line);z-index:9}
#toast.show{opacity:1;transform:none}
#toast.ok{border-color:var(--accent);color:var(--accent)}
#toast.bad{border-color:var(--bad);color:var(--bad)}
</style>
</head>
<body>
<div class="wrap">
  <header>
    <div class="brand">
      <svg width="44" height="22" viewBox="0 0 44 22" aria-hidden="true"><polyline points="0,12 10,12 14,3 19,20 24,8 28,12 44,12" fill="none" stroke="#4cc9a6" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"/></svg>
      <h1>Kalaprana</h1>
    </div>
    <span class="badge" id="badge">Menghubungkan</span>
  </header>
  <p class="sub">waktu &amp; denyut</p>
  <div class="note" id="demoNote">Mode demo: halaman ini belum tersambung ke jam, datanya hanya contoh.</div>

  <section class="card">
    <h2>Jam</h2>
    <div class="row"><span class="lbl">Jam HP</span><span class="big" id="phone">--:--:--</span></div>
    <div class="row" style="margin-top:6px"><span class="lbl">Jam Kalaprana</span><span class="big dev" id="dev">--:--:--</span></div>
    <div class="hint" id="diff">Menghubungkan ke jam...</div>
    <label class="check"><input type="checkbox" id="followTz" checked> Ikuti zona waktu HP saat sinkron</label>
    <button id="bSync">Sinkron sekarang</button>
  </section>

  <section class="card">
    <h2>Status jam</h2>
    <div class="tiles">
      <div class="tile"><span>Baterai</span><b id="tBat">--</b><div class="bar"><i id="tBatBar"></i></div></div>
      <div class="tile"><span>BPM terakhir</span><b id="tBpm">--</b></div>
      <div class="tile"><span>Cuaca</span><b id="tWx">--</b></div>
      <div class="tile"><span>Skor game</span><b id="tHs">--</b></div>
    </div>
    <div class="hint" id="wxAge"></div>
  </section>

  <section class="card">
    <h2>Alarm</h2>
    <input type="time" id="at" value="07:00" aria-label="Jam alarm">
    <label class="switch"><span>Alarm aktif</span><input type="checkbox" id="aon"><span class="track"></span></label>
    <div class="hint">Di jam: layar 1, tahan sentuhan untuk menyalakan/mematikan alarm.</div>
    <button id="bAlarm">Simpan alarm</button>
  </section>

  <section class="card">
    <h2>Tampilan &amp; suara</h2>
    <label class="f" for="br">Kecerahan layar: <b id="brV">50%</b></label>
    <input type="range" id="br" min="1" max="255" value="128">
    <label class="f" for="to">Layar mati setelah: <b id="toV">15 detik</b></label>
    <input type="range" id="to" min="5" max="120" step="5" value="15">
    <label class="switch"><span>Suara buzzer</span><input type="checkbox" id="snd" checked><span class="track"></span></label>
    <label class="switch"><span>Jam 24 jam (layar 1)</span><input type="checkbox" id="h24" checked><span class="track"></span></label>
    <label class="switch"><span>Suhu dalam Fahrenheit</span><input type="checkbox" id="fh"><span class="track"></span></label>
    <button id="bDisp">Simpan tampilan</button>
  </section>

  <section class="card">
    <h2>Zona waktu &amp; lokasi cuaca</h2>
    <label class="f" for="tz">Zona waktu</label>
    <select id="tz"></select>
    <label class="f" for="city">Kota (isi otomatis koordinat)</label>
    <select id="city"></select>
    <div class="two">
      <div><label class="f" for="lat">Lintang</label><input type="number" id="lat" step="0.0001" inputmode="decimal"></div>
      <div><label class="f" for="lon">Bujur</label><input type="number" id="lon" step="0.0001" inputmode="decimal"></div>
    </div>
    <button class="alt" id="bGeo">Pakai lokasi HP</button>
    <div class="hint">Koordinat dipakai layar 4 untuk mengambil cuaca dari Open-Meteo (butuh WiFi rumah).</div>
    <button id="bLoc">Simpan zona &amp; lokasi</button>
  </section>

  <section class="card">
    <h2>WiFi rumah (sinkron otomatis &amp; cuaca)</h2>
    <label class="f" for="ss">Nama WiFi</label>
    <input type="text" id="ss" placeholder="Nama WiFi" autocomplete="off" autocapitalize="off">
    <label class="f" for="pw">Password</label>
    <input type="password" id="pw" placeholder="Password" autocomplete="off">
    <label class="check"><input type="checkbox" id="show"> Tampilkan password</label>
    <div class="hint">WiFi harus 2,4 GHz. Kosongkan nama lalu simpan untuk menghapus.</div>
    <button id="bWifi">Simpan WiFi</button>
  </section>

  <section class="card">
    <h2>Kontrol di jam</h2>
    <table>
      <tr><td>Tombol kiri (pin 3)</td><td>Layar sebelumnya. Tahan: kembali ke layar 1</td></tr>
      <tr><td>Tombol kanan (pin 10)</td><td>Layar berikutnya. Tahan 2 detik: web setup ini</td></tr>
      <tr><td>Sentuh</td><td>Aksi layar yang sedang tampil</td></tr>
    </table>
    <div class="sec">1. Beranda</div>
    <table>
      <tr><td>Sentuh 1x</td><td>Ganti info bawah (cuaca, BPM, baterai, WiFi)</td></tr>
      <tr><td>Tahan</td><td>Alarm nyala / mati</td></tr>
    </table>
    <div class="sec">2. Detak jantung</div>
    <table>
      <tr><td>Sentuh 1x</td><td>Mulai / batalkan pengukuran</td></tr>
      <tr><td>Sentuh 2x</td><td>Riwayat hasil</td></tr>
    </table>
    <div class="sec">3. Jam analog</div>
    <table>
      <tr><td>Sentuh 1x</td><td>Ganti gaya jam</td></tr>
      <tr><td>Tahan</td><td>Jarum detik nyala / mati</td></tr>
    </table>
    <div class="sec">4. Cuaca</div>
    <table>
      <tr><td>Sentuh 1x</td><td>Perbarui jam &amp; cuaca lewat WiFi</td></tr>
      <tr><td>Sentuh 2x</td><td>Detail (lembap, angin)</td></tr>
    </table>
    <div class="sec">5. Mata robot</div>
    <table>
      <tr><td>Sentuh 1x</td><td>Bingung</td></tr>
      <tr><td>Sentuh 2x</td><td>Kaget</td></tr>
      <tr><td>Sentuh 3x</td><td>Marah</td></tr>
      <tr><td>Sentuh 4x</td><td>Jatuh cinta</td></tr>
      <tr><td>Tahan</td><td>Senang</td></tr>
    </table>
    <div class="sec">6. Game dino</div>
    <table>
      <tr><td>Sentuh</td><td>Lompat (tahan = lompat lebih tinggi), ulang saat game over</td></tr>
    </table>
  </section>

  <section class="card">
    <h2>Sistem</h2>
    <div class="two">
      <button class="alt" id="bBeep">Tes bunyi</button>
      <button class="alt" id="bBpm">Hapus BPM</button>
      <button class="alt" id="bHs">Reset skor game</button>
      <button class="danger" id="bBoot">Restart jam</button>
    </div>
    <div class="hint" id="fw"></div>
  </section>
</div>
<div id="toast" role="status" aria-live="polite"></div>

<script>
(function(){
'use strict';
var DEMO = !/^192\.168\.4\.1$/.test(location.hostname) && location.search.indexOf('live') < 0;

function $(id){ return document.getElementById(id); }
function p2(n){ return (n < 10 ? '0' : '') + n; }
function fmt(s){ s = ((s % 86400) + 86400) % 86400; return p2(Math.floor(s / 3600)) + ':' + p2(Math.floor((s % 3600) / 60)) + ':' + p2(s % 60); }
function human(s){ s = Math.abs(s); if (s < 60) return s + ' detik'; var m = Math.floor(s / 60); if (m < 60) return m + ' menit ' + (s % 60) + ' detik'; return Math.floor(m / 60) + ' jam ' + (m % 60) + ' menit'; }
function tzName(m){ var a = Math.abs(m), h = Math.floor(a / 60), mm = a % 60; return 'UTC' + (m < 0 ? '-' : '+') + h + (mm ? ':' + p2(mm) : ''); }

var WX = {0:'Cerah',1:'Dominan cerah',2:'Berawan sebagian',3:'Mendung',45:'Berkabut',48:'Berkabut',51:'Gerimis',53:'Gerimis',55:'Gerimis',56:'Gerimis',57:'Gerimis',61:'Hujan',63:'Hujan',65:'Hujan lebat',66:'Hujan lebat',67:'Hujan lebat',71:'Salju',73:'Salju',75:'Salju',77:'Salju',80:'Hujan sesaat',81:'Hujan sesaat',82:'Hujan deras',85:'Salju sesaat',86:'Salju sesaat',95:'Badai petir',96:'Badai & es',99:'Badai & es'};

var TZS = [[-480,'Pasifik AS'],[-300,'Timur AS'],[0,'London'],[60,'Eropa tengah'],[120,'Eropa timur'],[180,'Moskow'],[330,'India'],[420,'WIB, Bangkok'],[480,'WITA, Singapura'],[540,'WIT, Tokyo'],[600,'Sydney'],[720,'Selandia Baru']];
var CITIES = [['Pilih kota...',null,null],['Jakarta',-6.2088,106.8456],['Bandung',-6.9175,107.6191],['Semarang',-6.9667,110.4167],['Yogyakarta',-7.7956,110.3695],['Surabaya',-7.2575,112.7521],['Denpasar',-8.6705,115.2126],['Medan',3.5952,98.6722],['Palembang',-2.9761,104.7754],['Pontianak',-0.0263,109.3425],['Balikpapan',-1.2379,116.8529],['Makassar',-5.1477,119.4327],['Jayapura',-2.5337,140.7181],['Bangkok',13.7563,100.5018]];

/* ---------- jam palsu untuk mode demo ---------- */
var demo = { off: -754000, ah: 7, am: 0, aon: 0, ssid: '', tz: 420, lat: -6.2088, lon: 106.8456, br: 128, to: 15, snd: 1, h24: 1, f: 0, hs: 87, bpm: 72, bat: 76 };
function demoApi(path){
  var u = new URL(path, 'http://demo.local'), q = u.searchParams, r = { ok: true, msg: 'OK' };
  var p = u.pathname;
  if (p === '/status'){
    var d = new Date(Date.now() + demo.off);
    r = { valid: 1, epoch: Math.floor((Date.now() + demo.off) / 1000), h: d.getHours(), m: d.getMinutes(), s: d.getSeconds(), tz: demo.tz, ah: demo.ah, am: demo.am, aon: demo.aon, ssid: demo.ssid, bat: demo.bat, bv: 3.91, bpm: demo.bpm, wt: 28.4, wc: 2, wage: 420, lat: demo.lat, lon: demo.lon, br: demo.br, to: demo.to, snd: demo.snd, h24: demo.h24, f: demo.f, hs: demo.hs, fw: '1.0.0 (demo)' };
  } else if (p === '/set'){ demo.off = 0; if (q.get('tz')) demo.tz = +q.get('tz'); r.msg = 'Jam disinkronkan';
  } else if (p === '/alarm'){ demo.ah = +q.get('h'); demo.am = +q.get('m'); demo.aon = +q.get('on'); r.msg = demo.aon ? 'Alarm aktif ' + p2(demo.ah) + ':' + p2(demo.am) : 'Alarm dimatikan';
  } else if (p === '/wifi'){ demo.ssid = q.get('ssid') || ''; r.msg = demo.ssid ? 'WiFi tersimpan' : 'WiFi dihapus';
  } else if (p === '/cfg'){ ['tz','lat','lon','br','to','snd','h24','f'].forEach(function(k){ if (q.has(k)) demo[k] = +q.get(k); }); r.msg = 'Pengaturan tersimpan';
  } else if (p === '/act'){ var a = q.get('do'); if (a === 'reseths') demo.hs = 0; if (a === 'clearbpm') demo.bpm = 0; r.msg = {beep:'Bip',reseths:'Skor game direset',clearbpm:'Riwayat BPM dihapus',reboot:'Jam restart...'}[a] || 'OK';
  }
  return new Promise(function(res){ setTimeout(function(){ res(r); }, 220); });
}
function api(path){
  if (DEMO) return demoApi(path);
  return fetch(path, { cache: 'no-store' }).then(function(r){ return r.json(); });
}

/* ---------- tampilan ---------- */
var tt;
function toast(msg, ok){ var t = $('toast'); t.textContent = msg; t.className = 'show ' + (ok ? 'ok' : 'bad'); clearTimeout(tt); tt = setTimeout(function(){ t.className = ''; }, 3000); }
function badge(s){ var b = $('badge'); if (s === 'on'){ b.textContent = 'Terhubung'; b.className = 'badge on'; } else if (s === 'demo'){ b.textContent = 'Mode demo'; b.className = 'badge demo'; } else { b.textContent = 'Terputus'; b.className = 'badge'; } }
function fail(){ toast('Gagal mengirim ke jam', false); }
function done(r){ toast(r.msg, r.ok); return r; }

var dev = null, loaded = false, autoDone = false, fails = 0;

function tick(){
  var d = new Date();
  $('phone').textContent = p2(d.getHours()) + ':' + p2(d.getMinutes()) + ':' + p2(d.getSeconds());
  $('dev').textContent = (dev && dev.valid) ? fmt(dev.sec + Math.floor((performance.now() - dev.at) / 1000)) : '--:--:--';
}

function fillForm(r){
  $('at').value = p2(r.ah) + ':' + p2(r.am);
  $('aon').checked = !!r.aon;
  $('br').value = r.br; $('to').value = r.to;
  $('snd').checked = !!r.snd; $('h24').checked = !!r.h24; $('fh').checked = !!r.f;
  $('lat').value = r.lat; $('lon').value = r.lon;
  $('ss').value = r.ssid || '';
  var sel = $('tz'), has = false, i;
  for (i = 0; i < sel.options.length; i++) if (+sel.options[i].value === r.tz) has = true;
  if (!has){ var o = document.createElement('option'); o.value = r.tz; o.textContent = tzName(r.tz); sel.appendChild(o); }
  sel.value = r.tz;
  sliders();
}

function refresh(){
  return api('/status').then(function(r){
    fails = 0;
    badge(DEMO ? 'demo' : 'on');
    dev = { valid: !!r.valid, sec: r.h * 3600 + r.m * 60 + r.s, at: performance.now() };
    if (r.valid){
      var df = Math.round(r.epoch - Date.now() / 1000);
      $('diff').textContent = (Math.abs(df) <= 1 ? 'Sudah pas' : 'Beda ' + human(df) + ', tekan sinkron') + '  (' + tzName(r.tz) + ')';
    } else { $('diff').textContent = 'Jam belum pernah diatur, tekan sinkron'; }
    $('tBat').textContent = r.bat >= 0 ? r.bat + '%' : '--';
    $('tBatBar').style.width = (r.bat >= 0 ? r.bat : 0) + '%';
    $('tBpm').textContent = r.bpm > 0 ? r.bpm : '--';
    $('tWx').textContent = r.wage >= 0 ? Math.round(r.f ? r.wt * 1.8 + 32 : r.wt) + (r.f ? 'F ' : 'C ') + (WX[r.wc] || '') : '--';
    $('tHs').textContent = r.hs;
    $('wxAge').textContent = r.wage >= 0 ? 'Cuaca diperbarui ' + human(r.wage) + ' lalu' : (r.bat < 0 ? 'Baterai: divider belum terpasang' : 'Cuaca belum diambil (layar 4, sentuh)');
    $('fw').textContent = 'Firmware ' + r.fw + (r.bat >= 0 ? '  |  ' + r.bv + ' V' : '');
    if (!loaded){ loaded = true; fillForm(r); }
    if (!DEMO && !autoDone){ autoDone = true; syncNow(true); }
  }).catch(function(){
    fails++; badge('off');
    $('diff').textContent = 'Tidak tersambung ke jam';
    if (fails === 2) toast('Tidak tersambung. Cek WiFi Kalaprana.', false);
  });
}

function syncNow(auto){
  var b = $('bSync'); b.disabled = true;
  var url = '/set?ms=' + Date.now() + ($('followTz').checked ? '&tz=' + (-new Date().getTimezoneOffset()) : '');
  return api(url).then(function(r){ toast(auto && r.ok ? 'Jam otomatis disinkron' : r.msg, r.ok); return refresh(); }).catch(fail).then(function(){ b.disabled = false; });
}

function sliders(){
  $('brV').textContent = Math.round($('br').value / 2.55) + '%';
  $('toV').textContent = $('to').value + ' detik';
}

/* ---------- isi pilihan ---------- */
(function(){
  var tz = $('tz'), city = $('city');
  TZS.forEach(function(z){ var o = document.createElement('option'); o.value = z[0]; o.textContent = tzName(z[0]) + '  ' + z[1]; tz.appendChild(o); });
  CITIES.forEach(function(c, i){ var o = document.createElement('option'); o.value = i; o.textContent = c[0]; city.appendChild(o); });
  tz.value = 420;
})();

/* ---------- tombol ---------- */
$('bSync').onclick = function(){ syncNow(false); };
$('bAlarm').onclick = function(){
  var v = ($('at').value || '07:00').split(':');
  api('/alarm?h=' + (+v[0]) + '&m=' + (+v[1]) + '&on=' + ($('aon').checked ? 1 : 0)).then(done).then(refresh).catch(fail);
};
$('br').oninput = sliders; $('to').oninput = sliders;
$('bDisp').onclick = function(){
  api('/cfg?br=' + $('br').value + '&to=' + $('to').value + '&snd=' + ($('snd').checked ? 1 : 0) + '&h24=' + ($('h24').checked ? 1 : 0) + '&f=' + ($('fh').checked ? 1 : 0)).then(done).then(refresh).catch(fail);
};
$('city').onchange = function(){ var c = CITIES[+this.value]; if (c && c[1] !== null){ $('lat').value = c[1]; $('lon').value = c[2]; } };
$('bGeo').onclick = function(){
  if (!navigator.geolocation){ toast('Browser tidak mendukung lokasi', false); return; }
  navigator.geolocation.getCurrentPosition(function(p){ $('lat').value = p.coords.latitude.toFixed(4); $('lon').value = p.coords.longitude.toFixed(4); toast('Lokasi HP dipakai', true); },
    function(){ toast('Lokasi diblokir browser, pilih kota atau isi manual', false); }, { timeout: 8000 });
};
$('bLoc').onclick = function(){
  var lat = parseFloat($('lat').value), lon = parseFloat($('lon').value);
  if (isNaN(lat) || isNaN(lon)){ toast('Isi lintang dan bujur dulu', false); return; }
  api('/cfg?tz=' + $('tz').value + '&lat=' + lat + '&lon=' + lon).then(done).then(refresh).catch(fail);
};
$('bWifi').onclick = function(){
  api('/wifi?ssid=' + encodeURIComponent($('ss').value) + '&pass=' + encodeURIComponent($('pw').value)).then(done).catch(fail);
};
$('show').onchange = function(){ $('pw').type = this.checked ? 'text' : 'password'; };
function act(a){ return function(){ if ((a === 'reboot' || a === 'reseths' || a === 'clearbpm') && !confirm('Yakin?')) return; api('/act?do=' + a).then(done).then(refresh).catch(fail); }; }
$('bBeep').onclick = act('beep'); $('bBpm').onclick = act('clearbpm'); $('bHs').onclick = act('reseths'); $('bBoot').onclick = act('reboot');

/* ---------- mulai ---------- */
if (DEMO){ $('demoNote').style.display = 'block'; badge('demo'); }
tick(); setInterval(tick, 500);
refresh(); setInterval(refresh, 4000);
})();
</script>
</body>
</html>
)KALA";
