// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 andreasaccomani - Parologio
#pragma once
#include <Arduino.h>

// Pagina delle impostazioni (statica). I dati arrivano da /api/state,
// ogni modifica va a /api/set e viene salvata subito.
static const char PAGE_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="it"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#0e0f13">
<title>Parologio</title>
<style>
:root{--bg:#0e0f13;--card:#171920;--line:#262934;--tx:#ecedf1;--mut:#8b8f9c;--acc:#ff9a3c;--acc2:#ffcf7a;--ok:#4ad295}
*{box-sizing:border-box}
body{margin:0;background:radial-gradient(1200px 600px at 50% -200px,#2a1a10 0,var(--bg) 60%);background-color:var(--bg);color:var(--tx);
 font:15px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;padding:16px 16px 48px;min-height:100vh}
main{max-width:560px;margin:0 auto}
header{display:flex;align-items:baseline;justify-content:space-between;margin:4px 2px 14px}
h1{font-size:22px;margin:0;letter-spacing:.5px}
h1 span{color:var(--acc)}
#now{color:var(--mut);font-variant-numeric:tabular-nums}
.face{background:#050505;border-radius:18px;padding:18px;box-shadow:0 10px 40px #0008,inset 0 0 0 1px #222;margin-bottom:16px}
.grid{display:grid;grid-template-columns:repeat(var(--gw,12),1fr);gap:2px;aspect-ratio:var(--gw,12)/var(--gh,12);font-weight:700;
 font-size:clamp(12px,4.4vw,24px);text-align:center;align-items:center;font-family:"DIN Alternate","Arial Narrow",system-ui,sans-serif}
.grid i{font-style:normal;color:#1d1d1f;transition:color .25s,text-shadow .25s}
.card{background:var(--card);border:1px solid var(--line);border-radius:16px;padding:14px 16px;margin:12px 0}
.card h2{font-size:13px;text-transform:uppercase;letter-spacing:1.2px;color:var(--mut);margin:0 0 10px;font-weight:600}
.chips{display:flex;flex-wrap:wrap;gap:8px}
.chip{border:1px solid var(--line);background:#1f222b;color:var(--tx);border-radius:999px;padding:8px 14px;font:inherit;cursor:pointer;
 display:flex;gap:6px;align-items:center;transition:.15s}
.chip:hover{border-color:#444}
.chip.on{background:linear-gradient(135deg,var(--acc),#ff6a2b);border-color:transparent;color:#111;font-weight:600}
.row{display:flex;align-items:center;justify-content:space-between;gap:12px;padding:9px 0;border-top:1px solid var(--line)}
.row:first-of-type{border-top:0}
.row label:not(.sw){flex:1}
.row small{display:block;color:var(--mut);font-size:12.5px}
input[type=range]{width:100%;accent-color:var(--acc)}
.rng{padding:8px 0;border-top:1px solid var(--line)}
.rng .top{display:flex;justify-content:space-between;color:var(--mut);font-size:13.5px}
.rng .top b{color:var(--tx);font-variant-numeric:tabular-nums}
.sw{position:relative;width:46px;height:28px;flex:none}
.sw input{opacity:0;width:0;height:0}
.sw span{position:absolute;inset:0;background:#2c2f3a;border-radius:99px;transition:.2s;cursor:pointer}
.sw span:before{content:"";position:absolute;width:22px;height:22px;left:3px;top:3px;background:#fff;border-radius:50%;transition:.2s}
.sw input:checked+span{background:var(--acc)}
.sw input:checked+span:before{transform:translateX(18px)}
input[type=color]{width:46px;height:32px;border:0;background:none;padding:0;cursor:pointer}
select{max-width:55%;background:#1f222b;color:var(--tx);border:1px solid var(--line);border-radius:8px;padding:6px 8px;font:inherit}
.btn{border:0;border-radius:10px;padding:9px 13px;font:inherit;cursor:pointer;background:#262a35;color:var(--tx)}
.btn:hover{background:#30343f}
.btn.small{padding:6px 10px;font-size:13px}
.btn.on{background:linear-gradient(135deg,var(--acc),#ff6a2b);color:#111;font-weight:600}
.ldr{display:flex;gap:8px;align-items:center;flex-wrap:wrap;color:var(--mut);font-size:13.5px;padding-top:8px;border-top:1px solid var(--line)}
.ldr b{color:var(--acc2);font-variant-numeric:tabular-nums}
.hint{color:var(--mut);font-size:12.5px;margin-top:6px}
details summary{cursor:pointer;color:var(--mut);list-style:none}
details.card>summary{display:flex;align-items:center;justify-content:space-between;margin:-14px -16px;padding:14px 16px}
details.card>summary h2{margin:0}
details.card>summary:after{content:"";width:8px;height:8px;border:solid var(--mut);border-width:0 2px 2px 0;transform:rotate(45deg);transition:.2s;margin:-4px 4px 0}
details.card[open]>summary:after{transform:rotate(-135deg);margin-top:4px}
details.card[open]>summary{margin-bottom:-4px}
details.sub{border-top:1px solid var(--line);margin-top:8px;padding-top:8px}
details.sub>summary{font-size:13.5px;padding:4px 0}details.sub[open]>summary{margin-bottom:4px}
details summary::-webkit-details-marker{display:none}
details[open] summary{margin-bottom:10px}
footer{color:var(--mut);font-size:12.5px;text-align:center;margin-top:18px;line-height:1.7}
#toast{opacity:0;position:fixed;left:50%;bottom:18px;transform:translate(-50%,80px);background:#1f2a22;color:var(--ok);border:1px solid #2d4a37;
 padding:8px 16px;border-radius:999px;transition:.25s;font-size:14px}
#toast.show{opacity:1;transform:translate(-50%,0)}
.dis{opacity:.45;pointer-events:none}
.pals{display:grid;grid-template-columns:repeat(auto-fill,minmax(150px,1fr));gap:8px;margin-top:12px}
.pal{border:1px solid var(--line);background:#1f222b;border-radius:12px;padding:8px 10px;cursor:pointer;color:var(--tx);font:inherit;text-align:left}
.pal.on{border-color:var(--acc);box-shadow:0 0 0 1px var(--acc)}
.pal .sw5{display:flex;gap:3px;margin-bottom:6px}.pal .sw5 i{flex:1;height:16px;border-radius:4px}
.pal span{font-size:13.5px}
.grid i.f{opacity:.55}
.ex{display:flex;gap:8px;align-items:center;padding:7px 0;border-top:1px solid var(--line)}
.ex span{flex:1;color:var(--mut);font-size:13.5px}
input[type=text],input[type=number],input[type=password]{background:#1f222b;color:var(--tx);border:1px solid var(--line);border-radius:8px;padding:7px 9px;font:inherit}
.ex.all{flex-direction:column;align-items:stretch;border-top:0}.ex.all input{width:100%;box-sizing:border-box;letter-spacing:1px}
.ex input{width:12.5em;text-transform:uppercase;letter-spacing:2px;font-family:ui-monospace,monospace}
.ev{border-top:1px solid var(--line);padding:9px 0}
.ev>summary{display:flex;align-items:center;gap:10px;color:var(--tx)}
.ev>summary .dot{width:12px;height:12px;border-radius:50%;flex:none;box-shadow:0 0 8px currentColor}
.ev>summary b{font-weight:600;flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;letter-spacing:.5px}
.ev>summary span{color:var(--mut);font-size:13px;white-space:nowrap;font-variant-numeric:tabular-nums}
.ev[open]>summary{margin-bottom:8px}
.evb{display:grid;grid-template-columns:1fr auto;gap:6px 8px}
.evh{color:var(--mut);font-size:12.5px;padding:2px 0 4px}
.ev .w{text-transform:uppercase}
.ev .ln{display:flex;gap:6px;align-items:center;flex-wrap:wrap;color:var(--mut);font-size:13.5px;grid-column:1/3}
.ev input[type=number]{width:3.6em;padding:6px}
.ev .st{grid-column:1/3;font-size:12.5px}.ev .ok{color:var(--ok)}.ev .ko{color:#ffb347}
.warn{background:#2a1f10;border:1px solid #5a3a12;color:#ffcf7a;border-radius:12px;padding:10px 12px;font-size:13.5px;margin:12px 0}
</style></head><body><main>
<header><h1>Paro<span>logio</span></h1><div id="now">--:--</div></header>

<div class="face"><div class="grid" id="grid"></div></div>
<div class="warn" id="otaWarn" style="display:none">Gli aggiornamenti via WiFi sono spenti: scegli una password in <b>Prove e strumenti</b>.</div>

<details class="card" data-c="Atmosfera"><summary><h2>Atmosfera</h2></summary>
 <div class="chips" id="scene"></div>
 <div class="rng" style="margin-top:10px"><div class="top"><span>Intensit&agrave; dello sfondo</span><b id="v_sl"></b></div>
 <input type="range" min="5" max="100" data-k="sl"></div>
</details>

<details class="card" data-c="Colore delle parole"><summary><h2>Colore delle parole</h2></summary>
 <div class="chips" id="cm"></div>
 <div id="palBox" class="pals"></div>
 <div class="row" id="ctRow" style="margin-top:8px"><label>Colore dell'ora</label><input type="color" data-k="ct"></div>
</details>

<details class="card" data-c="Frontale e parole extra"><summary><h2>Frontale e parole extra</h2></summary>
 <div class="row"><label>Frontale stampato<small>lingua e disposizione delle lettere</small></label><select data-k="ly" id="ly"></select></div>
 <div class="ex all"><span>Parole extra (come nel file del frontale)</span>
  <input type="text" id="xw" placeholder="es. AUGURI BUON NATALE ANNO TI AMO"></div>
 <div class="hint">Scrivi le stesse parole usate per stampare il frontale: si dispongono da sole nelle zone libere, "/" passa alla zona successiva. Sotto puoi correggere zona per zona; spazio = lettera di riempimento.</div>
 <details class="sub"><summary>Zona per zona</summary><div id="exBox"></div></details>
</details>

<details class="card" data-c="Giorni speciali"><summary><h2>Giorni speciali</h2></summary>
 <div id="evBox"></div>
 <button class="btn" onclick="addEv()" style="margin-top:8px">+ Aggiungi</button>
 <div class="hint">Le parole devono esistere nelle zone extra. In quei giorni si accendono insieme all'ora; la melodia suona alle 10 e alle 20.</div>
</details>

<details class="card" data-c="Luminosit&agrave;"><summary><h2>Luminosit&agrave;</h2></summary>
 <div class="row"><label>Automatica<small>segue la luce della stanza</small></label><label class="sw"><input type="checkbox" data-k="ab"><span></span></label></div>
 <div id="autoBox">
  <div class="rng"><div class="top"><span>Minima (stanza buia)</span><b id="v_bmin"></b></div><input type="range" min="1" max="255" data-k="bmin"></div>
  <div class="rng"><div class="top"><span>Massima (stanza luminosa)</span><b id="v_bmax"></b></div><input type="range" min="1" max="255" data-k="bmax"></div>
  <div class="ldr">Sensore ora: <b id="ldr">-</b> mV
   <button class="btn small" onclick="cal('ld')">&#127769; questo &egrave; buio</button>
   <button class="btn small" onclick="cal('lb')">&#9728;&#65039; questo &egrave; luce</button></div>
  <div class="hint">Taratura: a luce spenta premi &laquo;buio&raquo;, a luce accesa &laquo;luce&raquo;. Buio <span id="ldv"></span> &middot; luce <span id="lbv"></span> mV</div>
 </div>
 <div id="manBox"><div class="rng"><div class="top"><span>Fissa</span><b id="v_bman"></b></div><input type="range" min="1" max="255" data-k="bman"></div></div>
</details>

<details class="card" data-c="Notte"><summary><h2>Notte</h2></summary>
 <div class="row"><label>Modalit&agrave; notte<small>solo l'ora, senza atmosfera n&eacute; melodie</small></label><label class="sw"><input type="checkbox" data-k="no"><span></span></label></div>
 <div id="nightBox">
  <div class="row"><label>Dalle</label><select data-k="nf"></select><label style="text-align:right">alle</label><select data-k="nt"></select></div>
  <div class="rng"><div class="top"><span>Luminosit&agrave; di notte</span><b id="v_nl"></b></div><input type="range" min="0" max="80" data-k="nl"></div>
  <div class="hint">0 = orologio spento durante la notte.</div>
 </div>
</details>

<details class="card" data-c="Altro"><summary><h2>Altro</h2></summary>
 <div class="row"><label>Melodie nei giorni speciali<small>alle 10 e alle 20</small></label><label class="sw"><input type="checkbox" data-k="snd"><span></span></label></div>
 <div class="row"><label>Festa allo scoccare dell'ora</label><select data-k="ha" id="ha"></select><button class="btn small" onclick="act('test?m=hour&k='+$('#ha').value)">&#9654;</button></div>
 <div class="row"><label>Dissolvenza tra i minuti</label><label class="sw"><input type="checkbox" data-k="fd"><span></span></label></div>
 <div class="row"><label>Giochi<small>il telefono come joystick</small></label><label class="sw"><input type="checkbox" data-k="gm"><span></span></label></div>
</details>

<a href="/gioco" id="gameCard" class="card" style="display:flex;align-items:center;gap:14px;text-decoration:none;color:var(--tx)">
 <span style="font-size:30px">&#127918;</span><span style="flex:1"><b>Giochi</b><br><small style="color:var(--mut)">Serpente, Blocchi, Mattoni: il telefono fa da joystick</small></span><span style="color:var(--acc);font-size:22px">&rsaquo;</span></a>

<details class="card" data-c="Prove e strumenti"><summary><h2>Prove e strumenti</h2></summary>
 <div class="chips">
  <button class="btn" onclick="act('test?m=words')">Tutte le parole</button>
  <button class="btn" onclick="act('test?m=grid')">Cablaggio righe</button>
  <button class="btn" id="demo1" onclick="act('test?m=demo&s=1')">Demo: 1 minuto al secondo</button>
  <button class="btn" id="demo5" onclick="act('test?m=demo&s=5')">Demo veloce: 5 minuti al secondo</button>
  <button class="btn" onclick="act('test?m=stop')">Torna all'ora</button></div>
 <div class="row" style="margin-top:12px"><label>Ingresso della striscia<small>angolo dove entra il filo dati, guardando i LED dal davanti</small></label>
  <select data-k="wr"><option value="0">In basso a sinistra</option><option value="1">In basso a destra</option><option value="2">In alto a sinistra</option><option value="3">In alto a destra</option></select></div>
 <div class="row" style="margin-top:12px"><label>Password aggiornamenti WiFi<small id="otaSt"></small></label>
  <input type="password" id="op" placeholder="nuova password" style="width:10em"><button class="btn small" onclick="setOta()">Salva</button></div>
</details>

<footer><span id="info"></span><br>Tocco breve: cambia atmosfera &middot; 2 s: spegni/accendi &middot; 5 s: reset WiFi</footer>
</main><div id="toast">Salvato</div>
<script src="/i18n.js"></script>
<script>
const SC=[["Nessuna","&#9898;"],["Caminetto","&#128293;"],["Neve","&#10052;&#65039;"],["Pioggia digitale","&#128187;"],["Cielo stellato","&#10024;"],["Aurora","&#127756;"]];
const CM=["Fisso","Per parola","Arcobaleno","Fiamma"];
const $=s=>document.querySelector(s),g=$("#grid");let S={},cells=[],busy=0;
function grid(w,h){if(cells.length==w*h)return;g.style.setProperty("--gw",w);g.style.setProperty("--gh",h);g.innerHTML="";cells=[];
 for(let n=0;n<w*h;n++){const i=document.createElement("i");g.appendChild(i);cells.push(i)}}
grid(12,12);
const MEL=["nessuna","Tanti auguri","Jingle Bells"];let evKey="",exKey="",lyKey="";
function letters(cs){cs.forEach((c,i)=>{const e=cells[i];let t=c;e.className="";
 if(t[0]=="+"){t=t.slice(1)}else if(t[0]=="-"){t=t.slice(1);e.className="f"}
 e.textContent=t.trim()?t.toUpperCase():"·"})}
function exUI(s){const c=s.cfg,L=s.layouts.find(l=>l.id==c.ly);const b=$("#exBox");b.innerHTML="";
 L.seg.forEach((sg,i)=>{if(!sg[2])return;const d=document.createElement("div");d.className="ex";
  d.innerHTML=LANG=="en"?`<span>Row ${sg[0]+1}, from column ${sg[1]+1} &middot; ${sg[2]} letters</span>`:`<span>Riga ${sg[0]+1}, da colonna ${sg[1]+1} &middot; ${sg[2]} lettere</span>`;
  const inp=document.createElement("input");inp.type="text";inp.maxLength=sg[2];inp.value=c.ex[i];inp.placeholder="·".repeat(sg[2]);
  inp.onchange=()=>set("x"+i,inp.value.toUpperCase());d.appendChild(inp);b.appendChild(d)})}
function evRow(e,i,open){const d=document.createElement("details");d.className="ev";d.open=!!open;
 const when=`${e.d}/${e.m}`+(e.n>1?` · ${e.n} ${T("giorni")}`:"")+(e.mel?" · ♫":"")+(e.miss?" · ⚠":"");
 d.innerHTML=`<summary><i class="dot" style="background:${e.c};color:${e.c}"></i><b>${e.w||T("Nuovo giorno speciale")}</b><span>${when}</span></summary>
 <div class="evb"><input type="text" class="w" value="${e.w}" placeholder="es. AUGURI MARCO">
 <span><button class="btn small" title="Prova">&#9654;</button> <button class="btn small" title="Elimina">&#10005;</button></span>
 <div class="ln">dal <input type="number" min="1" max="31" value="${e.d}">/<input type="number" min="1" max="12" value="${e.m}">
 per <input type="number" min="1" max="31" value="${e.n}"> giorni &middot; <input type="color" value="${e.c}" style="width:34px;height:28px">
 <select>${MEL.map((m,k)=>`<option value="${k}"${k==e.mel?" selected":""}>&#9835; ${T(m)}</option>`).join("")}</select></div>
 <div class="st ${e.miss?"ko":"ok"}">${i<0?"":e.miss?(LANG=="en"?`&#9888; ${e.miss} word${e.miss>1?"s are":" is"} not in the extra areas`:`&#9888; ${e.miss} parol${e.miss>1?"e non sono":"a non &egrave;"} nelle zone extra`):"&#10003; parole trovate"}</div></div>`;
 trDom(d);
 d.querySelectorAll("input,select").forEach(x=>x.onchange=saveEv);
 const[bp,bx]=d.querySelectorAll("button");bp.onclick=()=>act("preview?e="+i);bx.onclick=()=>{d.remove();saveEv()};
 return d}
// chiave di una riga (parole|giorno|mese) per ricordare quali sono aperte dopo il salvataggio
function evKeyOf(d){const q=d.querySelectorAll("input");return q[0].value.toUpperCase().trim()+"|"+q[1].value+"|"+q[2].value}
function evUI(ev){const b=$("#evBox"),open=new Set([...b.children].filter(d=>d.open).map(evKeyOf));b.innerHTML="";
 ev.map((e,i)=>[e,i]).sort((a,c)=>a[0].m-c[0].m||a[0].d-c[0].d)
  .forEach(([e,i])=>b.appendChild(evRow(e,i,open.has(e.w+"|"+e.d+"|"+e.m))))}
function addEv(){const d=evRow({w:"",d:1,m:1,n:1,c:"#ff2040",mel:0,miss:0},-1,true);$("#evBox").appendChild(d);d.querySelector(".w").focus()}
// sezioni apribili: si ricorda quali hai lasciato aperte (Atmosfera e Colore aperte la prima volta)
const HA=["Nessuna","Arcobaleno","Fuochi d'artificio","Onde","Spirale","Coriandoli","Tenda colorata","Cuore","A sorpresa"];
(function(){let st=null;try{st=JSON.parse(localStorage.getItem("open"))}catch(e){}
 document.querySelectorAll("details.card").forEach(d=>{const k=d.dataset.c;
  d.open=st?st.includes(k):["Atmosfera","Colore delle parole"].includes(k);
  d.addEventListener("toggle",()=>{const o=[...document.querySelectorAll("details.card")].filter(x=>x.open).map(x=>x.dataset.c);
   try{localStorage.setItem("open",JSON.stringify(o))}catch(e){}})})})();
function saveEv(){const out=[...$("#evBox").children].map(d=>{const q=d.querySelectorAll("input,select");
 const w=q[0].value.toUpperCase().replace(/[|"\\\n]/g,"").trim();if(!w)return null;
 return [w,q[1].value,q[2].value,q[3].value,q[4].value.slice(1),q[5].value].join("|")}).filter(Boolean);
 evKey="";set("ev",out.join("\n"))}
function setOta(){const v=$("#op").value;if(v.length<4){toast("Almeno 4 caratteri");return}set("op",v);$("#op").value=""}
function chips(el,list,k){el.innerHTML="";list.forEach((x,i)=>{const b=document.createElement("button");b.className="chip";
 b.innerHTML=Array.isArray(x)?x[1]+" <span>"+x[0]+"</span>":"<span>"+x+"</span>";b.onclick=()=>set(k,i);el.appendChild(b)})}
chips($("#scene"),SC,"sc");chips($("#cm"),CM,"cm");
for(const id of["nf","nt"]){const s=$(`[data-k=${id}]`);for(let h=0;h<24;h++)s.add(new Option(String(h).padStart(2,"0")+":00",h))}
function toast(t){const e=$("#toast");e.textContent=T(t||"Salvato");e.classList.add("show");clearTimeout(e._t);e._t=setTimeout(()=>e.classList.remove("show"),1300)}
async function set(k,v){busy=1;try{const r=await fetch(`/api/set?${k}=${encodeURIComponent(v)}`);apply(await r.json());toast()}catch(e){toast("Errore")}busy=0}
async function act(p){await fetch("/api/"+p);toast("Ok");}
// stessa disposizione del file del frontale (parologio_frontale_pmm.scad): solo le zone sotto l'ora (dalla riga 9)
function placeWords(txt,segsAll){const segs=segsAll.map(s=>s[0]<8?[s[0],s[1],0]:s),W=txt.toUpperCase().split(/\s+/).filter(Boolean),out=segs.map(()=>""),drop=[];let z=0,pos=0;
 for(const w of W){if(w=="/"){if(pos>0){z++;pos=0}continue}const n=[...w].length;
  for(;;){if(z>=segs.length||Math.max(0,...segs.slice(z).map(s=>s[2]))<n){drop.push(w);break}
   const gap=pos>0?1:0;if(pos+gap+n<=segs[z][2]){out[z]+=(gap?" ":"")+w;pos+=gap+n;break}z++;pos=0}}
 return{out,drop}}
async function setWords(txt){const L=S.layouts.find(l=>l.id==S.cfg.ly),r=placeWords(txt,L.seg);
 busy=1;try{const q=r.out.map((v,i)=>`x${i}=${encodeURIComponent(v)}`).join("&");apply(await (await fetch("/api/set?"+q)).json());
  toast(r.drop.length?T("Non entra:")+" "+r.drop.join(" "):"Salvato")}catch(e){toast("Errore")}busy=0}
$("#xw").onchange=e=>setWords(e.target.value);
function cal(k){set(k,S.ldr)}
document.querySelectorAll("[data-k]").forEach(e=>{const k=e.dataset.k;
 if(e.type=="range")e.oninput=()=>{const o=$("#v_"+k);if(o)o.textContent=e.value};
 e.onchange=()=>set(k,e.type=="checkbox"?(e.checked?1:0):e.value)});
function boost(h){const n=parseInt(h,16);if(!n)return null;let r=n>>16,gg=n>>8&255,b=n&255;const m=Math.max(r,gg,b),f=255/m;
 const k=Math.sqrt(m/255)*f;return`rgb(${Math.min(255,r*k)|0},${Math.min(255,gg*k)|0},${Math.min(255,b*k)|0})`}
function paint(px){for(let i=0;i<cells.length;i++){const c=boost(px.substr(i*6,6)),e=cells[i];
 if(c){e.style.color=c;e.style.textShadow=`0 0 10px ${c}`}else{e.style.color="";e.style.textShadow=""}}}
function apply(s){S=s;const c=s.cfg;useLang(s.lang);grid(s.gw,s.gh);
 const ext=s.layouts.some(l=>l.seg.some(x=>x[2]));document.querySelectorAll('[data-c="Frontale e parole extra"],[data-c="Giorni speciali"]').forEach(d=>d.style.display=ext?"":"none");
 $("#now").textContent=T(s.time);$("#ldr").textContent=s.ldr;$("#ldv").textContent=c.ld;$("#lbv").textContent=c.lb;
 $("#info").textContent=`${T("Luminosità attuale")} ${s.bright} · RTC ${T(s.rtc?"presente":"assente")} · ${s.ip}`;
 [["#scene","sc"],["#cm","cm"]].forEach(([q,k])=>[...$(q).children].forEach((b,i)=>b.classList.toggle("on",i==c[k])));
 document.querySelectorAll("[data-k]").forEach(e=>{const k=e.dataset.k;if(!(k in c)||e===document.activeElement)return;
  if(e.type=="checkbox")e.checked=!!c[k];else e.value=c[k];const o=$("#v_"+k);if(o)o.textContent=e.type=="range"&&k=="sl"?c[k]+"%":c[k]});
 $("#autoBox").classList.toggle("dis",!c.ab);$("#manBox").style.display=c.ab?"none":"";$("#nightBox").classList.toggle("dis",!c.no);
 const pb=$("#palBox");if(!pb.children.length)s.pals.forEach((p,i)=>{const b=document.createElement("button");b.className="pal";
  b.innerHTML='<div class="sw5">'+p.c.map(c=>`<i style="background:${c}"></i>`).join("")+"</div><span>"+T(p.n)+"</span>";b.onclick=()=>set("pl",i);pb.appendChild(b)});
 [...pb.children].forEach((b,i)=>b.classList.toggle("on",i==c.pl));pb.style.display=c.cm==1?"":"none";
 $("#ctRow").style.display=(c.cm==0||c.cm==3)?"":"none";
 const ha=$("#ha");if(!ha.options.length){HA.forEach((n,i)=>ha.add(new Option(T(n),i)));ha.value=c.ha}
 const ly=$("#ly");if(ly.options.length!=s.layouts.length){ly.innerHTML="";s.layouts.forEach(l=>ly.add(new Option(T(l.n),l.id)))}
 if(document.activeElement!==ly)ly.value=c.ly;
 const cs=JSON.stringify(s.cells);if(cs!=lyKey){lyKey=cs;letters(s.cells)}
 const ek=c.ly+JSON.stringify(c.ex);if(ek!=exKey&&!$("#exBox").contains(document.activeElement)){exKey=ek;exUI(s);
  if(document.activeElement!==$("#xw"))$("#xw").value=c.ex.map(x=>x.trim().split(/\s+/).filter(Boolean).join(" ")).filter(Boolean).join(" / ")}
 $("#demo1").classList.toggle("on",c.demo==1);$("#demo5").classList.toggle("on",c.demo==5);
 const vk=JSON.stringify(c.ev);if(vk!=evKey&&!$("#evBox").contains(document.activeElement)){evKey=vk;evUI(c.ev)}
 $("#gameCard").style.display=c.gm?"flex":"none";$("#otaWarn").style.display=c.ota?"none":"";
 $("#otaSt").textContent=T(c.ota?"impostata":"non impostata: aggiornamenti spenti");
 paint(s.px)}
async function poll(){if(!busy&&!document.hidden){try{apply(await (await fetch("/api/state")).json())}catch(e){}}setTimeout(poll,600)}
poll();
</script></body></html>)HTML";

// Pagina controller dei giochi: /gioco
static const char GAME_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="it"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<meta name="theme-color" content="#0e0f13"><title>Parologio · Giochi</title>
<style>
:root{--bg:#0e0f13;--card:#171920;--line:#262934;--tx:#ecedf1;--mut:#8b8f9c;--acc:#ff9a3c}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent;user-select:none;-webkit-user-select:none}
html,body{margin:0;background:var(--bg);color:var(--tx);font:15px/1.4 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;touch-action:manipulation}
main{max-width:520px;margin:0 auto;height:100vh;height:100dvh;padding:10px 14px max(10px,env(safe-area-inset-bottom));display:grid;gap:8px;
 grid-template-columns:100%;grid-template-rows:auto auto minmax(0,1fr) auto auto auto;grid-template-areas:"hd" "gm" "sc" "inf" "pad" "tip"}
header{grid-area:hd;display:flex;justify-content:space-between;align-items:center}
header a{color:var(--mut);text-decoration:none;font-size:14px}
h1{font-size:19px;margin:0}h1 span{color:var(--acc)}
.games{grid-area:gm;display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.g{background:var(--card);border:1px solid var(--line);color:var(--tx);border-radius:12px;padding:7px 4px;font:inherit;font-size:14px;cursor:pointer;display:flex;align-items:center;justify-content:center;gap:6px}
.g b{font-size:19px}.g.on{border-color:var(--acc);box-shadow:0 0 0 1px var(--acc)}
.scr{grid-area:sc;min-height:0;container-type:size;display:flex;align-items:center;justify-content:center}
.screen{width:min(100cqw,100cqh*var(--gw,12)/var(--gh,12));aspect-ratio:var(--gw,12)/var(--gh,12);background:#050505;border-radius:14px;padding:8px;box-shadow:inset 0 0 0 1px #222;touch-action:none}
.grid{display:grid;grid-template-columns:repeat(var(--gw,12),1fr);grid-template-rows:repeat(var(--gh,12),1fr);gap:3px;width:100%;height:100%}
.grid i{border-radius:3px;background:#141416}
.info{grid-area:inf;display:flex;justify-content:space-between;align-items:center;color:var(--mut);gap:8px}
.info b{color:var(--tx);font-size:19px;font-variant-numeric:tabular-nums}
#msg{flex:1;text-align:center;color:var(--acc);font-weight:600;font-size:13.5px;line-height:1.2}
.pad{grid-area:pad;display:grid;grid-template-columns:repeat(3,1fr);grid-template-rows:repeat(3,clamp(44px,7.5dvh,64px));gap:8px}
.pad button{background:#1f222b;border:1px solid var(--line);color:var(--tx);border-radius:14px;font-size:24px;cursor:pointer}
.pad button:active,.pad button.p{background:var(--acc);color:#111}
.pad .a{background:#3a2412;border-color:#5a3416;font-size:15px;font-weight:700}
.tip{grid-area:tip;color:var(--mut);font-size:12px;text-align:center;line-height:1.3}
@media (max-height:640px){.tip{display:none}}
/* schermi larghi (Fold aperto, tablet, PC): griglia a sinistra, comandi a destra */
@media (min-aspect-ratio:5/6){
 main{max-width:none;grid-template-columns:minmax(0,1fr) minmax(260px,360px);grid-template-rows:auto auto auto minmax(0,1fr) auto auto;
  grid-template-areas:"sc hd" "sc gm" "sc inf" "sc ." "sc pad" "sc tip";column-gap:16px}
 .games{grid-template-columns:1fr}
}
</style></head><body><main>
<header><h1>Paro<span>logio</span> Giochi</h1><a href="/" onclick="send('X')">&larr; orologio</a></header>
<div class="games" id="games"></div>
<div class="scr"><div class="screen" id="scr"><div class="grid" id="grid"></div></div></div>
<div class="info"><span>Punti <b id="sc">0</b></span><span id="msg">Scegli un gioco</span><span>Record <b id="hi">0</b></span></div>
<div class="pad">
 <span></span><button data-k="U">&#9650;</button><span></span>
 <button data-k="L">&#9664;</button><button data-k="A" class="a" id="abtn">AZIONE</button><button data-k="R">&#9654;</button>
 <span></span><button data-k="D">&#9660;</button><span></span>
</div>
<div class="tip" id="tip"></div>
</main><script src="/i18n.js"></script><script>
const G=[["Serpente","&#128013;","Frecce per girare. Mangia i puntini rossi, non toccare bordi e coda."],
 ["Blocchi","&#129521;","&#9664;&#9654; sposta, &#9650; ruota, &#9660; scende, AZIONE fa cadere subito. Completa le righe."],
 ["Mattoni","&#129521;","&#9664;&#9654; muovi la racchetta (tieni premuto). Rompi tutti i mattoni, 3 vite."]];
G[2][1]="&#127955;";
const $=s=>document.querySelector(s);let st={},cells=[];
function grid(w,h){if(cells.length==w*h)return;const s=$(".scr").style;s.setProperty("--gw",w);s.setProperty("--gh",h);$("#grid").innerHTML="";cells=[];
 for(let i=0;i<w*h;i++){const e=document.createElement("i");$("#grid").appendChild(e);cells.push(e)}}
grid(12,12);
G.forEach((g,i)=>{const b=document.createElement("button");b.className="g";b.innerHTML=`<b>${g[1]}</b><span>${g[0]}</span>`;b.onclick=()=>send("S",i);$("#games").appendChild(b)});
function send(k,g){fetch(`/api/game?k=${k}`+(g!==undefined?`&g=${g}`:""),{keepalive:true}).catch(()=>{})}
const REP={L:110,R:110,D:90};
document.querySelectorAll(".pad button").forEach(b=>{const k=b.dataset.k;let t;
 const down=e=>{e.preventDefault();b.classList.add("p");send(k);if(REP[k])t=setInterval(()=>send(k),REP[k]);if(navigator.vibrate)navigator.vibrate(8)};
 const up=()=>{b.classList.remove("p");clearInterval(t)};
 b.addEventListener("pointerdown",down);["pointerup","pointerleave","pointercancel"].forEach(ev=>b.addEventListener(ev,up))});
let sx,sy;const scr=$("#scr");
scr.addEventListener("pointerdown",e=>{sx=e.clientX;sy=e.clientY});
scr.addEventListener("pointerup",e=>{const dx=e.clientX-sx,dy=e.clientY-sy;
 if(Math.abs(dx)<20&&Math.abs(dy)<20){send("A");return}
 send(Math.abs(dx)>Math.abs(dy)?(dx>0?"R":"L"):(dy>0?"D":"U"))});
const KEYS={ArrowLeft:"L",ArrowRight:"R",ArrowUp:"U",ArrowDown:"D"," ":"A",Enter:"S"};
addEventListener("keydown",e=>{const k=KEYS[e.key];if(k){e.preventDefault();send(k)}});
function paint(px){for(let i=0;i<cells.length;i++){const h=px.substr(i*6,6),e=cells[i];
 if(h=="000000"){e.style.background="";e.style.boxShadow=""}else{e.style.background="#"+h;e.style.boxShadow=`0 0 8px #${h}`}}}
async function poll(){try{const s=await (await fetch("/api/gstate")).json();st=s;useLang(s.lang);grid(s.gw,s.gh);
 [...$("#games").children].forEach((b,i)=>b.classList.toggle("on",s.run&&i==s.g));
 $("#sc").textContent=s.score;$("#hi").textContent=s.best;
 $("#msg").textContent=!s.run?T("Scegli un gioco"):s.over?T("Fine! AZIONE per rigiocare"):(s.lives?"❤️".repeat(s.lives):"");
 $("#tip").innerHTML=s.run?G[s.g][2]:"Puoi anche scorrere col dito sullo schermo o usare le frecce della tastiera.";trDom($("#tip"));
 paint(s.px)}catch(e){}setTimeout(poll,150)}
poll();
</script></body></html>)HTML";

// Traduzioni delle pagine: la lingua segue il frontale scelto (italiano / inglese)
static const char I18N_JS[] PROGMEM = R"JS(
const EN={
"Gli aggiornamenti via WiFi sono spenti: scegli una password in":"WiFi updates are off: choose a password in",
"Prove e strumenti":"Tests and tools","Prove e strumenti ▾":"Tests and tools ▾",
"Atmosfera":"Ambience","Nessuna":"None","Caminetto":"Fireplace","Neve":"Snow","Pioggia digitale":"Digital rain","Cielo stellato":"Starry sky","Aurora":"Aurora",
"Intensità dello sfondo":"Background intensity",
"Colore delle parole":"Word colour","Fisso":"Solid","Per parola":"Per word","Arcobaleno":"Rainbow","Fiamma":"Flame",
"Tramonto":"Sunset","Oceano":"Ocean","Bosco":"Forest","Agrumi":"Citrus","Fragola":"Strawberry","Lavanda":"Lavender","Natale":"Christmas","Pastello":"Pastel","Neon":"Neon","Caldi":"Warm",
"Colore dell'ora":"Time colour",
"Frontale e parole extra":"Front panel and extra words","Frontale stampato":"Printed front","lingua e disposizione delle lettere":"language and letter layout",
"Italiano (prima versione: È L' in alto a destra)":"Italiano (first version: È L' top right)","Italiano (stampato fino al 10/12/2026: ÈL'UNA attaccato)":"Italiano (printed until 10 Dec 2026: ÈL'UNA joined)",
"Parole extra (come nel file del frontale)":"Extra words (as in the front panel file)","es. AUGURI BUON NATALE ANNO TI AMO":"e.g. MERRY XMAS HAPPY NEW YEAR",
"Scrivi le stesse parole usate per stampare il frontale: si dispongono da sole nelle zone libere, \"/\" passa alla zona successiva. Sotto puoi correggere zona per zona; spazio = lettera di riempimento.":"Type the same words you used to print the front: they fill the free areas by themselves, \"/\" jumps to the next area. Below you can fine-tune each area; space = filler letter.",
"Non entra:":"Does not fit:","Demo: 1 minuto al secondo":"Demo: 1 minute per second","Demo veloce: 5 minuti al secondo":"Fast demo: 5 minutes per second",
"Giorni speciali":"Special days","dal":"from","per":"for","giorni ·":"days ·","nessuna":"none","Tanti auguri":"Happy birthday",
"+ Aggiungi":"+ Add",
"Le parole devono esistere nelle zone extra. In quei giorni si accendono insieme all'ora; la melodia suona alle 10 e alle 20.":"The words must exist in the extra areas. On those days they light up together with the time; the melody plays at 10:00 and 20:00.",
"Luminosità":"Brightness","Automatica":"Automatic","segue la luce della stanza":"follows the room light",
"Minima (stanza buia)":"Minimum (dark room)","Massima (stanza luminosa)":"Maximum (bright room)","Sensore ora:":"Sensor now:",
"🌙 questo è buio":"🌙 this is dark","☀️ questo è luce":"☀️ this is bright",
"Taratura: a luce spenta premi «buio», a luce accesa «luce». Buio":"Calibration: press «dark» with the lights off and «bright» with the lights on. Dark",
"· luce":"· bright","Fissa":"Fixed",
"Notte":"Night","Modalità notte":"Night mode","solo l'ora, senza atmosfera né melodie":"time only, no ambience or melodies",
"Dalle":"From","alle":"to","Luminosità di notte":"Night brightness","0 = orologio spento durante la notte.":"0 = clock off during the night.",
"Altro":"More","Melodie nei giorni speciali":"Melodies on special days","alle 10 e alle 20":"at 10:00 and 20:00",
"Festa allo scoccare dell'ora":"Party on the hour","Ingresso della striscia":"Strip input","angolo dove entra il filo dati, guardando i LED dal davanti":"corner where the data wire enters, looking at the LEDs from the front","In basso a sinistra":"Bottom left","In basso a destra":"Bottom right","In alto a sinistra":"Top left","In alto a destra":"Top right","Fuochi d'artificio":"Fireworks","Onde":"Waves","Spirale":"Spiral","Coriandoli":"Confetti","Tenda colorata":"Colour curtain","Cuore":"Heart","A sorpresa":"Surprise",
"Zona per zona":"Area by area","Nuovo giorno speciale":"New special day","giorni":"days","Dissolvenza tra i minuti":"Fade between minutes",
"Giochi":"Games","il telefono come joystick":"your phone as a joystick","Serpente, Blocchi, Mattoni: il telefono fa da joystick":"Snake, Blocks, Bricks: your phone is the joystick",
"Tutte le parole":"All words","Cablaggio righe":"Row wiring","Torna all'ora":"Back to the time",
"Password aggiornamenti WiFi":"WiFi update password","Salva":"Save","impostata":"set","non impostata: aggiornamenti spenti":"not set: updates are off",
"Tocco breve: cambia atmosfera · 2 s: spegni/accendi · 5 s: reset WiFi":"Short tap: next ambience · 2 s: off/on · 5 s: WiFi reset",
"Salvato":"Saved","Errore":"Error","Almeno 4 caratteri":"At least 4 characters","nuova password":"new password",
"es. AUGURI MARCO":"e.g. HAPPY BIRTHDAY TOM","Prova":"Try","Elimina":"Delete","✓ parole trovate":"✓ words found",
"ora non sincronizzata":"time not synced","Luminosità attuale":"Current brightness","presente":"present","assente":"absent",
"← orologio":"← clock","Serpente":"Snake","Blocchi":"Blocks","Mattoni":"Bricks","Punti":"Score","Record":"Best","AZIONE":"ACTION",
"Scegli un gioco":"Choose a game","Fine! AZIONE per rigiocare":"Game over! ACTION to play again",
"Frecce per girare. Mangia i puntini rossi, non toccare bordi e coda.":"Arrows to turn. Eat the red dots, don't hit the edges or your tail.",
"◀▶ sposta, ▲ ruota, ▼ scende, AZIONE fa cadere subito. Completa le righe.":"◀▶ move, ▲ rotate, ▼ down, ACTION drops at once. Complete the rows.",
"◀▶ muovi la racchetta (tieni premuto). Rompi tutti i mattoni, 3 vite.":"◀▶ move the paddle (hold). Break all the bricks, 3 lives.",
"Puoi anche scorrere col dito sullo schermo o usare le frecce della tastiera.":"You can also swipe on the screen or use the keyboard arrows."
};
let LANG="it";
function T(s){return LANG=="en"&&EN[s]!==undefined?EN[s]:s}
function trDom(root){if(LANG!="en")return;
 const w=document.createTreeWalker(root,NodeFilter.SHOW_TEXT);let n;
 while(n=w.nextNode()){const k=n.nodeValue.trim();if(k&&EN[k]!==undefined)n.nodeValue=n.nodeValue.replace(k,EN[k])}
 root.querySelectorAll("[placeholder],[title]").forEach(e=>{if(EN[e.placeholder])e.placeholder=EN[e.placeholder];if(EN[e.title])e.title=EN[e.title]})}
// prima risposta: imposta la lingua; se poi cambia, ricarica la pagina
function useLang(l){if(!l)return;if(l==LANG){useLang.done=1;return}
 if(useLang.done){location.reload();return}
 LANG=l;useLang.done=1;document.documentElement.lang=l;trDom(document.body)}
)JS";
