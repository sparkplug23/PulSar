//page js
var loc = false, locip, locproto = "http:";
var isOn = false, isLv = false, isInfo = false, isNodes = false, isStandby = false, syncSend = false;
var hasWhite = false, hasRGB = false, hasCCT = false, has2D = false;

var _selFxInterval = null; // interval ID for selected effect position update

var segLmax = 0; // size (in pixels) of largest selected segment
var selectedFx = 0;
var selectedPal = 0;
var selectedPal2 = 0; // secondary palette for segments
// // default: range mode (≤)
let devStageExactMode = false;
var csel = 0; // selected color slot (0-4)
var cpick; // iro color picker
var currentPreset = -1;
var lastUpdate = 0;
var segCount = 0, ledCount = 0, lowestUnused = 0, maxSeg = 0, lSeg = 0;
var pcMode = false, pcModeA = false, lastw = 0, wW;
var simplifiedUI = false;
var tr = 7;
var d = document;
const ranges = RangeTouch.setup('input[type="range"]', {});
var retry = false;
var palettesData;
var palettesStyle; // To enable banding/gadient switching of palettes I introduced
var fxdata = [];
var pJson = {}, eJson = {}, lJson = {};
var plJson = {}; // array of playlists
var pN = "", pI = 0, pNum = 0;
var pmt = 1, pmtLS = 0, pmtLast = 0;
var lastinfo = {};
var isM = false, mw = 0, mh=0;
var ws, wsRpt=0;
var cfg = {
	theme:{base:"dark", bg:{url:"", rnd: false, rndGrayscale: false, rndBlur: false}, alpha:{bg:0.6,tab:0.8}, color:{bg:""}},
	comp :{colors:{picker: true, rgb: false, quick: true, hex: false},
		  labels:true, pcmbot:false, pid:true, seglen:false, segpwr:false, segexp:false,
		  css:true, hdays:false, fxdef:true, on:0, off:0, idsort: false}
};
// [year, month (0 -> January, 11 -> December), day, duration in days, image url]
var hol = [
	[0, 11, 24, 4, "https://aircoookie.github.io/xmas.png"],		// christmas
	[0, 2, 17, 1, "https://images.alphacoders.com/491/491123.jpg"], // st. Patrick's day
	[2025, 3, 20, 2, "https://aircoookie.github.io/easter.png"],	// easter 2025
	[2024, 2, 31, 2, "https://aircoookie.github.io/easter.png"],	// easter 2024
	[0, 6, 4, 1, "https://images.alphacoders.com/516/516792.jpg"],	// 4th of July
	[0, 0, 1, 1, "https://images.alphacoders.com/119/1198800.jpg"]	// new year
];


// load iro.js sequentially to avoid 503 errors, retries until successful
(function loadIro() {
	const l = d.createElement('script');
	l.src = '/lights/iro.js';
	l.onload = () => {
		cpick = new iro.ColorPicker("#picker", {
			width: 260,
			wheelLightness: false,
			wheelAngle: 270,
			wheelDirection: "clockwise",
			layout: [{component: iro.ui.Wheel, options: {}}]
		});
		d.readyState === 'complete' ? onLoad() : window.addEventListener('load', onLoad);
	};
	l.onerror = () => setTimeout(loadIro, 100);
	document.head.appendChild(l);
})();




let devStages = []; // Global array to store development stages

function handleVisibilityChange() {if (!d.hidden && new Date () - lastUpdate > 3000) requestJson();}
function sCol(na, col) {d.documentElement.style.setProperty(na, col);}
function gId(c) {return d.getElementById(c);}
function gEBCN(c) {return d.getElementsByClassName(c);}
function isEmpty(o) {return Object.keys(o).length === 0;}
function isObj(i) {return (i && typeof i === 'object' && !Array.isArray(i));}
function isNumeric(n) {return !isNaN(parseFloat(n)) && isFinite(n);}

// returns true if dataset R, G & B values are 0
function isRgbBlack(a) {return (parseInt(a.r) == 0 && parseInt(a.g) == 0 && parseInt(a.b) == 0);}

// returns RGB color from a given dataset
function rgbStr(a) {return "rgb(" + a.r + "," + a.g + "," + a.b + ")";}

// brightness approximation for selecting white as text color if background bri < 127, and black if higher
function rgbBri(a) {return 0.2126*parseInt(a.r) + 0.7152*parseInt(a.g) + 0.0722*parseInt(a.b);}

// sets background of color slot selectors
function setCSL(cs)
{
	let w = cs.dataset.w ? parseInt(cs.dataset.w) : 0;
	let hasShadow = getComputedStyle(cs).textShadow !== "none";
	if (hasRGB && !isRgbBlack(cs.dataset)) {
		if (!hasShadow) cs.style.color = rgbBri(cs.dataset) > 127 ? "#000":"#fff"; // if text has no CSS "shadow"
		cs.style.background = (hasWhite && w > 0) ? `linear-gradient(180deg, ${rgbStr(cs.dataset)} 30%, rgb(${w},${w},${w}))` : rgbStr(cs.dataset);
	} else {
		if (hasRGB && !hasWhite) w = 0;
		cs.style.background = `rgb(${w},${w},${w})`;
		if (!hasShadow) cs.style.color = w > 127 ? "#000":"#fff";
	}
}

function applyCfg()
{
	cTheme(cfg.theme.base === "light");
	var bg = cfg.theme.color.bg;
	if (bg) sCol('--c-1', bg);
	var l = cfg.comp.labels;
	sCol('--tbp', l ? "14px 14px 10px 14px":"10px 22px 4px 22px");
	sCol('--bbp', l ? "9px 0 7px 0":"10px 0 4px 0");
	sCol('--bhd', l ? "block":"none"); // show/hide labels
	sCol('--bmt', l ? "0px":"5px");
	sCol('--t-b', cfg.theme.alpha.tab);
	sCol('--sgp', !cfg.comp.segpwr ? "block":"none"); // show/hide segment power
	size();

	// after cfg is loaded/parsed
	if (!cfg.comp) cfg.comp = {};
	if (cfg.comp.perfctrl == null) cfg.comp.perfctrl = false; // persist "show perf sliders"


	localStorage.setItem('wledUiCfg', JSON.stringify(cfg));
	if (lastinfo.leds) updateUI(); // update component visibility
}

function tglHex()
{
	cfg.comp.colors.hex = !cfg.comp.colors.hex;
	applyCfg();
}


function tglAllEffectControls()
{
  if (!cfg.comp) cfg.comp = {};
  cfg.comp.fxall = !cfg.comp.fxall;

  localStorage.setItem('wledUiCfg', JSON.stringify(cfg));

  updateSelectedFx();
  showToast(cfg.comp.fxall ? "All effect controls: ON" : "All effect controls: AUTO", false);
}


function tglTheme()
{
	cfg.theme.base = (cfg.theme.base === "light") ? "dark":"light";
	applyCfg();
}

function tglLabels()
{
	cfg.comp.labels = !cfg.comp.labels;
	applyCfg();
}

function shouldShowPerfControls() {
  // Auto-enable for big segments, OR user-forced toggle
//   return (cfg.comp && cfg.comp.perfctrl) || (segLmax > 1000);
  return (cfg.comp && cfg.comp.perfctrl) || (segLmax > 2000); //tmp force higher for testing
}

function tglPerfControls() {
  if (!cfg.comp) cfg.comp = {};
  cfg.comp.perfctrl = !cfg.comp.perfctrl;

  // persist
  try { localStorage.setItem('wledUiCfg', JSON.stringify(cfg)); } catch(e){}

  // refresh effect slider visibility immediately
  updateSelectedFx();
  var pr = "Performance controls: ";
  showToast(cfg.comp.perfctrl ? pr + "ON" : pr + "AUTO", false);
}


function tglRgb()
{
	cfg.comp.colors.rgb = !cfg.comp.colors.rgb;
	cfg.comp.colors.picker = !cfg.comp.colors.picker;
	applyCfg();
}

function cTheme(light) {
	if (light) {
	sCol('--c-1','#eee');
	sCol('--c-f','#000');
	sCol('--c-2','#ddd');
	sCol('--c-3','#bbb');
	sCol('--c-4','#aaa');
	sCol('--c-5','#999');
	sCol('--c-6','#999');
	sCol('--c-8','#888');
	sCol('--c-b','#444');
	sCol('--c-c','#333');
	sCol('--c-e','#111');
	sCol('--c-d','#222');
	sCol('--c-r','#a21');
	sCol('--c-g','#2a1');
	sCol('--c-l','#26c');
	sCol('--c-o','rgba(204, 204, 204, 0.9)');
	sCol('--c-sb','#0003'); sCol('--c-sbh','#0006');
	sCol('--c-tb','rgba(204, 204, 204, var(--t-b))');
	sCol('--c-tba','rgba(170, 170, 170, var(--t-b))');
	sCol('--c-tbh','rgba(204, 204, 204, var(--t-b))');
	} else {
	sCol('--c-1','#111');
	sCol('--c-f','#fff');
	sCol('--c-2','#222');
	sCol('--c-3','#333');
	sCol('--c-4','#444');
	sCol('--c-5','#555');
	sCol('--c-6','#666');
	sCol('--c-8','#888');
	sCol('--c-b','#bbb');
	sCol('--c-c','#ccc');
	sCol('--c-e','#eee');
	sCol('--c-d','#ddd');
	sCol('--c-r','#e42');
	sCol('--c-g','#4e2');
	sCol('--c-l','#48a');
	sCol('--c-o','rgba(34, 34, 34, 0.9)');
	sCol('--c-sb','#fff3'); sCol('--c-sbh','#fff5');
	sCol('--c-tb','rgba(34, 34, 34, var(--t-b))');
	sCol('--c-tba','rgba(102, 102, 102, var(--t-b))');
	sCol('--c-tbh','rgba(51, 51, 51, var(--t-b))');
	}
}


function loadBg() {
	const { url: iUrl, rnd: iRnd } = cfg.theme.bg;
	const bg = gId('bg');
	const img = d.createElement("img");
	img.src = iUrl;
	if (!iUrl || iRnd) {
		const today = new Date();
		for (const holiday of (hol || [])) {
			const year = holiday[0] == 0 ? today.getFullYear() : holiday[0];
			const holidayStart = new Date(year, holiday[1], holiday[2]);
			const holidayEnd = new Date(holidayStart);
			holidayEnd.setDate(holidayEnd.getDate() + holiday[3]);
			if (today >= holidayStart && today <= holidayEnd) img.src = holiday[4];
		}
	}
	img.addEventListener('load', (e) => {
		var a = parseFloat(cfg.theme.alpha.bg);
		if (isNaN(a)) a = 0.6;
		bg.style.opacity = a;
		bg.style.backgroundImage = `url(${img.src})`;
		gId('namelabel').style.color = "var(--c-c)"; // improve namelabel legibility on background image
	});
}

function loadSkinCSS(cId)
{
	if (!gId(cId))	// check if element exists
	{
		var h  = d.getElementsByTagName('head')[0];
		var l  = d.createElement('link');
		l.id   = cId;
		l.rel  = 'stylesheet';
		l.type = 'text/css';
		l.href = getURL('/skin.css');
		l.media = 'all';
		h.appendChild(l);
	}
}

// function getURL(path) {
// 	return (loc ? locproto + "//" + locip : "") + path;
// }
// function getURL(path) {
//   // Date Modified: 30Dec25
//   // If UI is served from /lights, ensure API/static paths still resolve at root.

//   console.log("getURL1:", path); //patch while redesigning web
//   // Ensure path is absolute
//   if (path && path[0] !== "/") path = "/" + path;

//   // Strip "/lights" prefix if present (document mounted under /lights)
//   // Handles "/lights/json/..." and "/lights/..." etc
//   if (path.startsWith("/lights/")) {
//     path = path.substring("/lights".length); // keeps leading "/" from "/lights/..."
//   } else if (path === "/lights") {
//     path = "/"; // edge-case
//   }
//   console.log("getURL2:", path); //patch while redesigning web

//   var newp = (loc ? locproto + "//" + locip : "") + path;

//   console.log("getURL3:", newp); 
//   return newp;
// }
// function getURL(path) {
//   // Date Modified: 30Dec25
//   // Robust: remove mount prefix from BOTH base (locip) and path.

//   // Ensure path is absolute
//   if (path && path[0] !== "/") path = "/" + path;

//   // Normalise base
//   let base = "";
//   if (loc) {
//     let ip = (locip || "");

//     // If locip accidentally includes "/lights" (or "/lights/.."), strip it.
//     // Works for: "192.168.2.109/lights" or "192.168.2.109/lights/anything"
//     ip = ip.replace(/\/lights(\/.*)?$/i, "");

//     base = locproto + "//" + ip;
//   }

//   // Strip "/lights" prefix from path as well (covers any hardcoded calls)
//   if (path === "/lights") path = "/";
//   else if (path.startsWith("/lights/")) path = path.substring(7); // remove "/lights"

//   console.log("loc:", loc, "locproto:", locproto, "locip:", locip, "pathname:", location.pathname);

//   return base + path;
// }
function getURL(path) {
	path = path || "/";
	if (path[0] != "/") path = "/" + path;
	return location.origin + path;
}


function onLoad()
{
	let l = window.location;
	if (l.protocol == "file:") {
		loc = true;
		locip = localStorage.getItem('locIp');
		if (!locip) {
			locip = prompt("File Mode. Please enter WLED IP!");
			localStorage.setItem('locIp', locip);
		}
	} else {
		// detect reverse proxy and/or HTTPS
		let pathn = l.pathname;
		let paths = pathn.slice(1,pathn.endsWith('/')?-1:undefined).split("/");
		locproto = l.protocol;
		locip = l.hostname + (l.port ? ":" + l.port : "");
		if (paths.length > 0 && paths[0]!=="") {
			loc = true;
			locip +=  "/" + paths.join('/');
		} else if (locproto==="https:") {
			loc = true;
		}
	}
	var sett = localStorage.getItem('wledUiCfg');
	if (sett) cfg = mergeDeep(cfg, JSON.parse(sett));

	tooltip();
	resetPUtil();
	initFilters();

	if (localStorage.getItem('pcm') == "true" || (!/Mobi/.test(navigator.userAgent) && localStorage.getItem('pcm') == null)) togglePcMode(true);
	applyCfg();
	// if (cfg.comp.hdays) { //load custom holiday list
	// 	fetch(getURL("/holidays.json"), {	// may be loaded from external source
	// 		method: 'get'
	// 	})
	// 	.then((res)=>{
	// 		//if (!res.ok) showErrorToast();
	// 		return res.json();
	// 	})
	// 	.then((json)=>{
	// 		if (Array.isArray(json)) hol = json;
	// 		//TODO: do some parsing first
	// 	})
	// 	.catch((e)=>{
	// 		console.log("No array of holidays in holidays.json. Defaults loaded.");
	// 	})
	// 	.finally(()=>{
	// 		loadBg();
	// 	});
	// } else
	// 	loadBg();

	selectSlot(0);
	updateTablinks(0);
	handleLocationHash();
	cpick.on("input:end", () => {setColor(1);});
	cpick.on("color:change", () => {updatePSliders()});
	pmtLS = localStorage.getItem('wledPmt');

	// Load initial data
	loadPalettes(()=>{
		// fill effect extra data array
		loadFXData(()=>{
			// load and populate effects
			setTimeout(()=>{loadFX(()=>{
				loadPalettesData(()=>{
					requestJson();// will load presets and create WS //here
					if (cfg.comp.css) setTimeout(()=>{loadSkinCSS('skinCss')},50);
				});
			})},50);
		});
	});
	resetUtil();

	d.addEventListener("visibilitychange", handleVisibilityChange, false);
	//size();
	gId("cv").style.opacity=0;
	d.querySelectorAll('input[type="range"]').forEach((sl)=>{
		sl.addEventListener('touchstart', toggleBubble);
		sl.addEventListener('touchend', toggleBubble);
	});
	
	initSecPalToggle();
}


function updateTablinks(tabI)
{
	var tablinks = gEBCN("tablinks");
	for (var i of tablinks) i.classList.remove('active');
	tablinks[tabI].classList.add('active');
}

function openTab(tabI, force = false)
{
	if (pcMode && !force) return;
	iSlide = tabI;
	_C.classList.toggle('smooth', false);
	_C.style.setProperty('--i', iSlide);
	updateTablinks(tabI);
	switch (tabI) {
		case 0: window.location.hash = "Colors"; break;
		case 1: window.location.hash = "Effects"; break;
		case 2: window.location.hash = "Segments"; break;
		case 3: window.location.hash = "Presets"; break;
	}
}

function handleLocationHash() {
	switch (window.location.hash) {
		case "#Colors": openTab(0); break;
		case "#Effects": openTab(1); break;
		case "#Segments": openTab(2); break;
		case "#Presets": openTab(3); break;
	}
}

/* START *************************************************************************************************************************************
 * ************************************************************************************************************************************
 * *************************************************************************************************************************************/
/***
 * Option A: Simple toast with text only, no logging
 */
// var timeout;
// function showToast(text, error = false)
// {
// 	console.log(text);
// 	var x = gId('toast');
// 	// Line below: add close button if error toast good for debug. Can be commented out to make it auto-disappear only
// 	if (error) text += '<i class="icons btn-icon" style="transform:rotate(45deg);position:absolute;top:10px;right:0px;" onclick="clearErrorToast(100);">&#xe18a;</i>';
// 	x.innerHTML = text;
// 	x.classList.add(error ? 'error':'show');
// 	clearTimeout(timeout);
// 	x.style.animation = 'none';
// 	timeout = setTimeout(()=>{ x.classList.remove('show'); }, 2900);
// 	if (error) console.log(text);
// }

/****
 * Option B: Should show caller info and optional detail object/string in console
 */
var timeout;
let _toastSeq = 0;
/**
 * showToast(text, error=false, detail?)
 * - Fully backward compatible with your existing calls.
 * - If you pass a 3rd arg (detail: string/object), it will be logged too.
 */
function showToast(text, error = false /*, detail? */)
{
  const id = ++_toastSeq;

  // Try to identify who called showToast (2nd/3rd line in stack)
  let caller = "";
  try {
    const st = (new Error()).stack || "";
    const lines = st.split("\n");
    // Chrome: [0]Error [1]at showToast ... [2]at caller ...
    // FF:     [0]showToast@... [1]caller@...
    caller = (lines[2] || lines[1] || "").trim();
  } catch (_) {}

  // Log header + message (and optional detail if provided)
  if (arguments.length > 2 && arguments[2] !== undefined) {
    console.groupCollapsed(`[toast#${id}] ${error ? "ERROR: " : ""}${text}`);
    console.log("caller:", caller);
    console.log("detail:", arguments[2]);
    console.groupEnd();
  } else {
    (error ? console.error : console.log)(`[toast#${id}] ${text}  ← ${caller}`);
  }

  // Render toast
  var x = gId('toast');
  x.innerHTML = text;
  x.classList.remove(error ? 'show' : 'error'); // keep classes tidy
  x.classList.add(error ? 'error' : 'show');
  clearTimeout(timeout);
  x.style.animation = 'none';
  timeout = setTimeout(()=>{ x.classList.remove('show'); }, 2900);

  if (error) console.error(text);
}
/* END *************************************************************************************************************************************
 * ************************************************************************************************************************************
 * *************************************************************************************************************************************/


function showErrorToast(text)
{
	gId('connind').style.backgroundColor = "var(--c-r)";
	showToast("Connection to light failed!"+text, true);
}

function clearErrorToast(n=5000)
{
	var x = gId('toast');
	if (x.classList.contains('error')) {
		clearTimeout(timeout);
		timeout = setTimeout(()=>{
			x.classList.remove('show');
			x.classList.remove('error');
		}, n);
	}
}

function getRuntimeStr(rt)
{
	var t = parseInt(rt);
	var days = Math.floor(t/86400);
	var hrs = Math.floor((t - days*86400)/3600);
	var mins = Math.floor((t - days*86400 - hrs*3600)/60);
	var str = days ? (days + " " + (days == 1 ? "day" : "days") + ", ") : "";
	str += (hrs || days) ? (hrs + " " + (hrs == 1 ? "hour" : "hours")) : "";
	if (!days && hrs) str += ", ";
	if (t > 59 && !days) str += mins + " min";
	if (t < 3600 && t > 59) str += ", ";
	if (t < 3600) str += (t - mins*60) + " sec";
	return str;
}

function inforow(key, val, unit = "")
{
	return `<tr><td class="keytd">${key}</td><td class="valtd">${val}${unit}</td></tr>`;
}

function getLowestUnusedP()
{
	var l = 1;
	for (var key in pJson) if (key == l) l++;
	if (l > 250) l = 250;
	return l;
}

function checkUsed(i)
{
	var id = gId(`p${i}id`).value;
	if (pJson[id] && (i == 0 || id != i))
		gId(`p${i}warn`).innerHTML = `&#9888; Overwriting ${pName(id)}!`;
	else
		gId(`p${i}warn`).innerHTML = id>250?"&#9888; ID must be 250 or less.":"";
}

function pName(i)
{
	var n = "Preset " + i;
	if (pJson && pJson[i] && pJson[i].n) n = pJson[i].n;
	return n;
}

function isPlaylist(i)
{
	return pJson[i].playlist && pJson[i].playlist.ps;
}

function papiVal(i)
{
	if (!pJson || !pJson[i]) return "";
	var o = Object.assign({},pJson[i]);
	if (o.win) return o.win;
	delete o.n; delete o.p; delete o.ql;
	return JSON.stringify(o);
}

function qlName(i)
{
	if (!pJson || !pJson[i] || !pJson[i].ql) return "";
	return pJson[i].ql;
}

function cpBck()
{
	var copyText = gId("bck");

	copyText.select();
	copyText.setSelectionRange(0, 999999);
	d.execCommand("copy");
	showToast("Copied to clipboard!");
}

function presetError(empty)
{
	var hasBackup = false; var bckstr = "";
	try {
		bckstr = localStorage.getItem("wledP");
		if (bckstr.length > 10) hasBackup = true;
	} catch (e) {}

	var cn = `<div class="pres c" style="padding:8px;margin-bottom:8px;${empty?'':'cursor:pointer;'}" ${empty?'':'onclick="pmtLast=0;loadPresets();"'}>`;
	if (empty)
		cn += `You have no presets yet!`;
	else
		cn += `Sorry, there was an issue loading your presets!`;

	if (hasBackup) {
		cn += `<br><br>`;
		if (empty)
			cn += `However, there is backup preset data of a previous installation available.<br>(Saving a preset will hide this and overwrite the backup)`;
		else
			cn += `Here is a backup of the last known good state:`;
		cn += `<textarea id="bck"></textarea><br><button class="btn" style="margin-top:12px;" onclick="cpBck()">Copy to clipboard</button>`;
		cn += `<br><button type="button" class="btn" style="margin-top:12px;" onclick="restore(gId('bck').value)">Restore</button>`;
	}
	cn += `</div>`;
	gId('pcont').innerHTML = cn;
	if (hasBackup) gId('bck').value = bckstr;
}

function restore(txt) {
	var req = new XMLHttpRequest();
	req.addEventListener('load', function(){showToast(this.responseText,this.status >= 400)});
	req.addEventListener('error', function(e){showToast(e.stack,true);});
	req.open("POST", getURL("/upload"));
	var formData = new FormData();
	var b = new Blob([txt], {type: "application/json"});
	formData.append("data", b, '/presets.json');
	req.send(formData);
	setTimeout(loadPresets, 2000);
	return false;
}


function loadPresets(callback = null)
{
	// 1st boot (because there is a callback)
	if (callback && pmt == pmtLS && pmt > 0) {
		// we have a copy of the presets in local storage and don't need to fetch another one
		populatePresets(true);
		pmtLast = pmt;
		callback();
		return;
	}

	// afterwards
	if (!callback && pmt == pmtLast) return;

	fetch(getURL('/presets.json'), {
		method: 'get',
		cache: 'no-store'
	})
	.then(res => {
		if (res.status=="404") return {"0":{}};
		//if (!res.ok) showErrorToast();
		return res.json();
	})
	.then(json => {
		pJson = json;
		pmtLast = pmt;
		populatePresets();
	})
	.catch((e)=>{
		//showToast(e, true);
		presetError(false);
	})
	.finally(()=>{
		if (callback) setTimeout(callback,99);
	});
}

function loadPalettes(callback = null)
{
		// console.log("DB: loadPalettes");
	fetch(getURL('/json/palettes'), {
		method: 'get'
	})
	.then((res)=>{
		if (!res.ok) showErrorToast("loadPalettes");
		
		// Validate the ETag and clear localStorage if stale
		validatePalettesEtag(res);

		
		console.log("DB: loadPalettes2",res);
		
		return res.json();
	})
	.then((json)=>{
		// console.log("DB:json>>", json);
		lJson = Object.entries(json);
		populatePalettes();
		retry = false;
	})
	.catch((e)=>{
		if (!retry) {
			retry = true;
			setTimeout(loadPalettes, 500); // retry
		}
		// console.log("DB: WE ARE HERE");
		console.log(e);
		showToast(e, true);
	})
	.finally(()=>{
		if (callback) callback();
		updateUI();
	});
}

function validatePalettesEtag(response) {
	// Get the ETag from the response headers
	const currentEtag = response.headers.get('ETag');
	const storedEtag = localStorage.getItem('palettesEtag');

	// Check if the ETag matches
	if (currentEtag && currentEtag === storedEtag) {
	  console.log('ETag: NO CHANGE. Using cached palettes');
	  return false; // No need to reload
	}else{
		console.log('Current ETag:', currentEtag);
		console.log('Stored ETag:', storedEtag);
  	}
  
	// ETag mismatch or not found, reset cache
	console.log('ETag: INVALID. Resetting localstorage');
	palettesData = null;
	localStorage.removeItem('wledPalx');
	localStorage.setItem('palettesEtag', currentEtag); // Update stored ETag
  
	return true; // Cache reset and reload triggered
  }
  

function loadFX(callback = null)
{
	fetch(getURL('/json/effects'), {
		method: 'get'
	})
	.then((res)=>{
		if (!res.ok) showErrorToast("loadFX");
		return res.json();
	})
	.then((json)=>{
		eJson = Object.entries(json);
		populateEffects();
		populateDevStage();
		retry = false;
	})
	.catch((e)=>{
		if (!retry) {
			retry = true;
			setTimeout(loadFX, 500); // retry
		}
		showToast(e, true);
	})
	.finally(()=>{
		if (callback) callback();
		updateUI();
	});
}

function loadFXData(callback = null)
{
	// console.log("DB:loadFXData");
	fetch(getURL('/json/fxdata'), {
		method: 'get'
	})
	.then((res)=>{
		if (!res.ok) showErrorToast("loadFXData");
		return res.json();
	})
	.then((json)=>{
		fxdata = json||[];
		// add default value for Solid
		// fxdata.shift()
		// fxdata.unshift(";!;");
		retry = false;
	})
	.catch((e)=>{
		fxdata = [];
		if (!retry) {
			retry = true;
			setTimeout(()=>{loadFXData(loadFX);}, 500); // retry
		}
		showToast(e, true);
	})
	.finally(()=>{
		if (callback) callback();
		updateUI();
	});
}


var pQL = [];
function populateQL()
{
	var cn = "";
	if (pQL.length > 0) {
		pQL.sort((a,b) => (a[0]>b[0]));
		cn += `<p class="labels hd">Quick load</p>`;
		for (var key of (pQL||[])) {
			cn += `<button class="btn btn-xs psts" id="p${key[0]}qlb" title="${key[2]?key[2]:''}" onclick="setPreset(${key[0]});">${key[1]}</button>`;
		}
		gId('pql').classList.add('expanded');
	} else gId('pql').classList.remove('expanded');
	gId('pql').innerHTML = cn;
}

function populatePresets(fromls)
{
	if (fromls) pJson = JSON.parse(localStorage.getItem("wledP"));
	if (!pJson) {setTimeout(loadPresets,250); return;}
	delete pJson["0"];
	var cn = "";
	var arr = Object.entries(pJson);
	// arr.sort(cmpP); // remove sort
	pQL = [];
	var is = [];
	pNum = 0;
	for (var key of (arr||[]))
	{
		if (!isObj(key[1])) continue;
		let i = parseInt(key[0]);
		var qll = key[1].ql;
		if (qll) pQL.push([i, qll, pName(i)]);
		is.push(i);

		cn += `<div class="pres lstI" id="p${i}o">`;
		if (cfg.comp.pid) cn += `<div class="pid">${i}</div>`;
		cn += `<div class="pname lstIname" onclick="setPreset(${i})">${i==lastinfo.leds.bootps?"<i class='icons btn-icon'>&#xe410;</i>":""}${isPlaylist(i)?"<i class='icons btn-icon'>&#xe139;</i>":""}${pName(i)}
	<i class="icons edit-icon flr" id="p${i}nedit" onclick="tglSegn(${i+100})">&#xe2c6;</i></div>
	<i class="icons e-icon flr" id="sege${i+100}" onclick="expand(${i+100})">&#xe395;</i>
	<div class="presin lstIcontent" id="seg${i+100}"></div>
</div>`;
		pNum++;
	}

	gId('pcont').innerHTML = cn;
	if (pNum > 0) {
		if (pmtLS != pmt && pmt != 0) {
			localStorage.setItem("wledPmt", pmt);
			pJson["0"] = {};
			localStorage.setItem("wledP", JSON.stringify(pJson));
		}
		pmtLS = pmt;
	} else { presetError(true); }
	updatePA();
	populateQL();
}


function presetRefresh()
{
    localStorage.removeItem('wledP');
    localStorage.removeItem('wledPmt');

    pJson = null;
    pmtLS = -1;
    pmtLast = -1;

    loadPresets();
}

function paletteRefresh()
{
    palettesData = null;

    localStorage.removeItem('wledPalx');
    localStorage.removeItem('palettesEtag');

    loadPalettes(loadPalettesData);
}




function parseInfo(i) {
	lastinfo = i;
	var name = i.name;
	gId('namelabel').innerHTML = name;
	if (!name.match(/[\u3040-\u30ff\u3400-\u4dbf\u4e00-\u9fff\uf900-\ufaff\uff66-\uff9f\u3131-\uD79D]/))
		gId('namelabel').style.transform = "rotate(180deg)"; // rotate if no CJK characters
	if (name === "Dinnerbone") d.documentElement.style.transform = "rotate(180deg)"; // Minecraft easter egg
	if (i.live) name = "(Live) " + name;
	if (loc)    name = "(L) " + name;
	d.title      = name;
	simplifiedUI = i.simplifiedui;
	ledCount     = i.leds.count;
	//syncTglRecv   = i.str;
	maxSeg       = i.leds.maxseg;
	pmt          = i.fs.pmt;
	
	// gId('buttonNodes').style.display = lastinfo.ndc > 0 ? null:"none";
	// do we have a matrix set-up
	mw = i.leds.matrix ? i.leds.matrix.w : 0;
	mh = i.leds.matrix ? i.leds.matrix.h : 0;
	isM = mw>0 && mh>0;
	if (!isM) {
		gId("filter2D").classList.add('hide');
	} else {
		gId("filter2D").classList.remove('hide');
	}
//	if (i.noaudio) {
//		gId("filterVol").classList.add("hide");
//		gId("filterFreq").classList.add("hide");
//	}
//	if (!i.u || !i.u.AudioReactive) {
//		gId("filterVol").classList.add("hide"); hideModes(" ♪"); // hide volume reactive effects
//		gId("filterFreq").classList.add("hide"); hideModes(" ♫"); // hide frequency reactive effects
//	}
}

//https://stackoverflow.com/questions/2592092/executing-script-elements-inserted-with-innerhtml
//var setInnerHTML = function(elm, html) {
//	elm.innerHTML = html;
//	Array.from(elm.querySelectorAll("script")).forEach( oldScript => {
//	  const newScript = document.createElement("script");
//	  Array.from(oldScript.attributes)
//		.forEach( attr => newScript.setAttribute(attr.name, attr.value) );
//	  newScript.appendChild(document.createTextNode(oldScript.innerHTML));
//	  oldScript.parentNode.replaceChild(newScript, oldScript);
//	});
//}
//setInnerHTML(obj, html);

function populateInfo(i)
{
	if (!i) return;

	var cn = "";

	cn += `<div class="info-group">`;
	cn += `<p class="labels hd">Device</p>`;
	cn += `<table>`;

	if (i.name != null) cn += inforow("Name", i.name);
	if (i.ip != null) cn += inforow("IP address", i.ip);

	if (i.arch != null)
	{
		let env = i.arch;

		if (i.core != null) env += " " + i.core;

		cn += inforow("Platform", env);
	}

	cn += `</table>`;
	cn += `</div>`;


	cn += `<div class="info-group">`;
	cn += `<p class="labels hd">Runtime</p>`;
	cn += `<table>`;

	if (i.uptime != null) cn += inforow("Uptime", getRuntimeStr(i.uptime));

	if (i.time != null && i.time !== "")
	{
		cn += inforow("Time", i.time);
	}

	if (i.freeheap != null)
	{
		cn += inforow("Free heap", (i.freeheap / 1024).toFixed(1), " kB");
	}

	if (i.psram != null && i.psram > 0)
	{
		cn += inforow("Free PSRAM", (i.psram / 1024).toFixed(1), " kB");
	}

	if (i.leds && i.leds.fps != null)
	{
		cn += inforow("Average FPS", i.leds.fps);
	}

	cn += `</table>`;
	cn += `</div>`;


	cn += `<div class="info-group">`;
	cn += `<p class="labels hd">Network</p>`;
	cn += `<table>`;

	if (i.wifi)
	{
		if (i.wifi.rssi != null)
		{
			cn += inforow("Wi-Fi RSSI", i.wifi.rssi, " dBm");
		}

		if (i.wifi.signal != null)
		{
			cn += inforow("Signal", i.wifi.signal, "%");
		}

		if (i.wifi.channel != null)
		{
			cn += inforow("Wi-Fi channel", i.wifi.channel);
		}

		if (i.wifi.txPower != null)
		{
			cn += inforow("TX power", i.wifi.txPower);
		}
	}

	if (i.mac != null && i.mac !== "")
	{
		cn += inforow("MAC address", i.mac);
	}

	if (i.ws != null)
	{
		cn += inforow("WebSocket clients", i.ws);
	}

	cn += `</table>`;
	cn += `</div>`;


	cn += `<div class="info-group">`;
	cn += `<p class="labels hd">Lighting</p>`;
	cn += `<table>`;

	if (i.leds)
	{
		if (i.leds.count != null)
		{
			cn += inforow("LED count", i.leds.count);
		}

		if (i.leds.actseg != null)
		{
			cn += inforow("Active segments", i.leds.actseg);
		}

		if (i.leds.pwr != null && i.leds.pwr > 0)
		{
			let pwr = i.leds.pwr;
			let text = "";

			if (pwr >= 1000)
			{
				text = (pwr / 1000).toFixed(pwr >= 10000 ? 0 : 1) + " A";
			}
			else
			{
				text = pwr + " mA";
			}

			cn += inforow("Estimated current", text);
		}
	}

	cn += `</table>`;
	cn += `</div>`;


	gId('kv').innerHTML = cn;
}

function populateSegments(s)
{
	var cn = "";
	let li = lastinfo;
	segCount = 0; lowestUnused = 0; lSeg = 0;

	for (var inst of (s.seg||[])) {
		segCount++;

		let i = parseInt(inst.id);
		if (i == lowestUnused) lowestUnused = i+1;
		if (i > lSeg) lSeg = i;

		let sg = gId(`seg${i}`);
		let exp = sg ? (sg.classList.contains('expanded') || (i===0 && cfg.comp.segexp)) : false;

		// segment set icon color
		let cG = "var(--c-b)";
		switch (inst.set) {
			case 1: cG = "var(--c-r)"; break;
			case 2: cG = "var(--c-g)"; break;
			case 3: cG = "var(--c-l)"; break;
		}

		let segp = `<div id="segp${i}" class="sbs">`+
						`<i class="icons slider-icon pwr ${inst.on ? "act":""}" id="seg${i}pwr" onclick="setSegPwr(${i})">&#xe08f;</i>`+
						`<div class="sliderwrap il">`+
							`<input id="seg${i}bri" class="noslide" onchange="setSegBri(${i})" oninput="updateTrail(this)" max="255" min="1" type="range" value="${inst.bri}" />`+
							`<div class="sliderdisplay"></div>`+
						`</div>`+
					`</div>`;
		let staX = inst.start;
		let stoX = inst.stop;
		let staY = inst.startY;
		let stoY = inst.stopY;
		let isMSeg = isM && staX<mw*mh; // 2D matrix segment
		let rvXck = `<label class="check revchkl">Reverse ${isM?'':'direction'}<input type="checkbox" id="seg${i}rev" onchange="setRev(${i})" ${inst.rev?"checked":""}><span class="checkmark"></span></label>`;
		let miXck = `<label class="check revchkl">Mirror<input type="checkbox" id="seg${i}mi" onchange="setMi(${i})" ${inst.mi?"checked":""}><span class="checkmark"></span></label>`;
		let rvYck = "", miYck ="";
		let smpl = simplifiedUI ? 'hide' : '';
		if (isMSeg) {
			rvYck = `<label class="check revchkl">Reverse<input type="checkbox" id="seg${i}rY" onchange="setRevY(${i})" ${inst.rY?"checked":""}><span class="checkmark"></span></label>`;
			miYck = `<label class="check revchkl">Mirror<input type="checkbox" id="seg${i}mY" onchange="setMiY(${i})" ${inst.mY?"checked":""}><span class="checkmark"></span></label>`;
		}
		let map2D = `<div id="seg${i}map2D" data-map="map2D" class="lbl-s hide">Expand 1D FX<br>`+
						`<div class="sel-p"><select class="sel-p" id="seg${i}m12" onchange="setM12(${i})">`+
							`<option value="0" ${inst.m12==0?' selected':''}>Pixels</option>`+
							`<option value="1" ${inst.m12==1?' selected':''}>Bar</option>`+
							`<option value="2" ${inst.m12==2?' selected':''}>Arc</option>`+
							`<option value="3" ${inst.m12==3?' selected':''}>Corner</option>`+
							`<option value="4" ${inst.m12==4?' selected':''}>Pinwheel</option>`+
							`<option value="5" ${inst.m12==5?' selected':''}>Column-major Pixels</option>`+
							`<option value="6" ${inst.m12==6?' selected':''}>Columns</option>`+
							`<option value="7" ${inst.m12==7?' selected':''}>Rows</option>`+
						`</select></div>`+
					`</div>`;
		let sndSim = `<div data-snd="si" class="lbl-s hide">Sound sim<br>`+
						`<div class="sel-p"><select class="sel-p" id="seg${i}si" onchange="setSi(${i})">`+
							`<option value="0" ${inst.si==0?' selected':''}>BeatSin</option>`+
							`<option value="1" ${inst.si==1?' selected':''}>WeWillRockYou</option>`+
						`</select></div>`+
					`</div>`;
		cn += `<div class="seg lstI ${i==s.mainseg && !simplifiedUI ? 'selected' : ''} ${exp ? "expanded":""}" id="seg${i}" data-set="${inst.set}">`+
				`<label class="check schkl ${smpl}">`+
					`<input type="checkbox" id="seg${i}sel" onchange="selSeg(${i})" ${inst.sel ? "checked":""}>`+
					`<span class="checkmark"></span>`+
				`</label>`+
				`<div class="segname ${smpl}" onclick="selSegEx(${i})">`+
					`<i class="icons e-icon frz" id="seg${i}frz" title="(un)Freeze" onclick="event.preventDefault();tglFreeze(${i});">&#x${inst.frz ? (li.live && li.liveseg==i?'e410':'e0e8') : 'e325'};</i>`+
					(inst.n ? inst.n : "Segment "+i) +
					`<div class="pop hide" onclick="event.preventDefault();event.stopPropagation();">`+
						`<i class="icons g-icon" title="Set group" style="color:${cG};" onclick="this.nextElementSibling.classList.toggle('hide');">&#x278${String.fromCharCode(inst.set+"A".charCodeAt(0))};</i>`+
						`<div class="pop-c hide"><span style="color:var(--c-f);" onclick="setGrp(${i},0);">&#x278A;</span><span style="color:var(--c-r);" onclick="setGrp(${i},1);">&#x278B;</span><span style="color:var(--c-g);" onclick="setGrp(${i},2);">&#x278C;</span><span style="color:var(--c-l);" onclick="setGrp(${i},3);">&#x278D;</span></div>`+
					`</div> `+
					`<i class="icons edit-icon flr ${smpl}" id="seg${i}nedit" title="Edit" onclick="tglSegn(${i})">&#xe2c6;</i>`+
				`</div>`+
				`<i class="icons e-icon flr ${smpl}" id="sege${i}" onclick="expand(${i})">&#xe395;</i>`+
				(cfg.comp.segpwr ? segp : '') +
				`<div class="segin ${smpl}" id="seg${i}in">`+
					`<input type="text" class="ptxt" id="seg${i}t" autocomplete="off" maxlength=${li.arch=="esp8266"?32:64} value="${inst.n?inst.n:""}" placeholder="Enter name..."/>`+
					`<table class="infot segt">`+
					`<tr>`+
						`<td>${isMSeg?'Start X':'Start LED'}</td>`+
						`<td>${isMSeg?(cfg.comp.seglen?"Width":"Stop X"):(cfg.comp.seglen?"LED count":"Stop LED")}</td>`+
						`<td>${isMSeg?'':'Offset'}</td>`+
					`</tr>`+
					`<tr>`+
						`<td><input class="segn" id="seg${i}s" type="number" min="0" max="${(isMSeg?mw:ledCount)-1}" value="${staX}" oninput="updateLen(${i})" onkeydown="segEnter(${i})"></td>`+
						`<td><input class="segn" id="seg${i}e" type="number" min="0" max="${(isMSeg?mw:ledCount)}" value="${stoX-(cfg.comp.seglen?staX:0)}" oninput="updateLen(${i})" onkeydown="segEnter(${i})"></td>`+
						`<td ${isMSeg?'style="text-align:revert;"':''}>${isMSeg?miXck+'<br>'+rvXck:''}<input class="segn ${isMSeg?'hide':''}" id="seg${i}of" type="number" value="${inst.of}" oninput="updateLen(${i})"></td>`+
					`</tr>`+
					(isMSeg ? '<tr><td>Start Y</td><td>'+(cfg.comp.seglen?'Height':'Stop Y')+'</td><td></td></tr>'+
					'<tr>'+
						'<td><input class="segn" id="seg'+i+'sY" type="number" min="0" max="'+(mh-1)+'" value="'+staY+'" oninput="updateLen('+i+')" onkeydown="segEnter('+i+')"></td>'+
						'<td><input class="segn" id="seg'+i+'eY" type="number" min="0" max="'+mh+'" value="'+(stoY-(cfg.comp.seglen?staY:0))+'" oninput="updateLen('+i+')" onkeydown="segEnter('+i+')"></td>'+
						'<td style="text-align:revert;">'+miYck+'<br>'+rvYck+'</td>'+
					'</tr>' : '') +
					`<tr>`+
						`<td>Grouping</td>`+
						`<td>Spacing</td>`+
						`<td></td>`+
					`</tr>`+
					`<tr>`+
						`<td><input class="segn" id="seg${i}grp" type="number" min="1" max="255" value="${inst.grp}" oninput="updateLen(${i})" onkeydown="segEnter(${i})"></td>`+
						`<td><input class="segn" id="seg${i}spc" type="number" min="0" max="255" value="${inst.spc}" oninput="updateLen(${i})" onkeydown="segEnter(${i})"></td>`+
						`<td><button class="btn btn-xs" title="Update" onclick="setSeg(${i})"><i class="icons btn-icon" id="segc${i}">&#xe390;</i></button></td>`+
					`</tr>`+
					`</table>`+
					`<div class="h bp" id="seg${i}len"></div>`+
					(!isMSeg ? rvXck : '') +
					(isMSeg&&stoY-staY>1&&stoX-staX>1 ? map2D : '') +
					(s.AudioReactive && s.AudioReactive.on ? "" : sndSim) +
					`<label class="check revchkl" id="seg${i}lbtm">`+
						(isMSeg?'Transpose':'Mirror effect') + (isMSeg ?
						'<input type="checkbox" id="seg'+i+'tp" onchange="setTp('+i+')" '+(inst.tp?"checked":"")+'>':
						'<input type="checkbox" id="seg'+i+'mi" onchange="setMi('+i+')" '+(inst.mi?"checked":"")+'>') +
						`<span class="checkmark"></span>`+
					`</label>`+
					`<div class="del">`+
						`<button class="btn btn-xs" id="segr${i}" title="Repeat until end" onclick="rptSeg(${i})"><i class="icons btn-icon">&#xe22d;</i></button>`+
						`<button class="btn btn-xs" id="segd${i}" title="Delete" onclick="delSeg(${i})"><i class="icons btn-icon">&#xe037;</i></button>`+
					`</div>`+
				`</div>`+
				(cfg.comp.segpwr ? '' : segp) +
			`</div>`;
	}

	gId('segcont').innerHTML = cn;
	gId("segcont").classList.remove("hide");
	let noNewSegs = (lowestUnused >= maxSeg);
	resetUtil(noNewSegs);
	for (var i = 0; i <= lSeg; i++) {
		if (!gId(`seg${i}`)) continue;
		updateLen(i);
		updateTrail(gId(`seg${i}bri`));
		gId(`segr${i}`).classList.add("hide");
	}
	// // if (segCount < 2) { // force slider opacity control for development
	// 	gId(`segd${lSeg}`).classList.add("hide"); // hide delete if only one segment
	// 	if (parseInt(gId("seg0bri").value)==255) gId(`segp0`).classList.add("hide");
	// 	// hide segment controls if there is only one segment in simplified UI
	// 	if (simplifiedUI) gId("segcont").classList.add("hide");
	// // }

	if (segCount < 2) {
		gId(`segd${lSeg}`).classList.add("hide");

		// Always allow segment opacity control.
		// if (parseInt(gId("seg0bri").value)==255)
		//     gId(`segp0`).classList.add("hide");

		if (simplifiedUI) gId("segcont").classList.add("hide");
	}


	if (!isM && !noNewSegs && (cfg.comp.seglen?parseInt(gId(`seg${lSeg}s`).value):0)+parseInt(gId(`seg${lSeg}e`).value)<ledCount) gId(`segr${lSeg}`).classList.remove("hide");
	gId('segutil2').style.display = (segCount > 1) ? "block":"none"; // rsbtn parent

	if (Array.isArray(li.maps) && li.maps.length>1) {
		let cont = `Ledmap:&nbsp;<select class="sel-sg" onchange="requestJson({'ledmap':parseInt(this.value)})">`;
		for (const k of li.maps) cont += `<option ${s.ledmap===k.id?"selected":""} value="${k.id}">${k.id==0?'Default':(k.n?k.n:'ledmap'+k.id+'.json')}</option>`;
		cont += "</select></div>";
		gId("ledmap").innerHTML = cont;
		gId("ledmap").classList.remove('hide');
	} else {
		gId("ledmap").classList.add('hide');
	}
	tooltip("#Segments");
}

// function populateEffects()
// {
// 	var effects = eJson;
// 	var html = "";

// 	// effects.shift(); // temporary remove solid
// 	for (let i = 0; i < effects.length; i++) {
// 		effects[i] = {
// 			id: effects[i][0],
// 			name:effects[i][1]
// 		};
// 	}
// 	// effects.sort((a,b) => (a.name).localeCompare(b.name));
// 	// effects.unshift({
// 	// 	"id": 0,
// 	// 	"name": "Solid"
// 	// });

// 	for (let ef of effects) {
// 		// add slider and color control to setFX (used by requestjson)
// 		let id = ef.id;
// 		let nm = ef.name+" ";
// 		let fd = "";
// 		if (ef.name.indexOf("RSVD") < 0) {
// 			if (Array.isArray(fxdata) && fxdata.length>id) {
// 				if (fxdata[id].length==0) fd = ";;!;1"
// 				else fd = fxdata[id];

// 				fd = fd.replace(/~\d$/, ""); // remove dev indexing

// 				let eP = (fd == '')?[]:fd.split(";"); // effect parameters
// 				let p = (eP.length<3 || eP[2]==='')?[]:eP[2].split(","); // palette data
// 				if (p.length>0 && (p[0] !== "" && !isNumeric(p[0]))) nm += "&#x1F3A8;";	// effects using palette
// 				let m = (eP.length<4 || eP[3]==='')?'1':eP[3]; // flags
// 				if (id == 0) m = ''; // solid has no flags
// 				if (m.length>0) {
// 					if (m.includes('0')) nm += "&#8226;"; // 0D effects (PWM & On/Off)
// 					if (m.includes('1')) nm += "&#8942;"; // 1D effects
// 					if (m.includes('2')) nm += "&#9638;"; // 2D effects
// 					if (m.includes('v')) nm += "&#9834;"; // volume effects
// 					if (m.includes('f')) nm += "&#9835;"; // frequency effects
// 				}
// 			}
// 			html += generateListItemHtml('fx',id,nm,'setFX','',fd);
// 		}
// 	}

// 	gId('fxlist').innerHTML=html;
// }
function populateEffects() {
	const effects = eJson;
	let html = "";
  
	// Prepare effects array
	for (let i = 0; i < effects.length; i++) {
	  effects[i] = {
		id: effects[i][0],
		name: effects[i][1]
	  };
	}
  
	// Iterate over effects and build HTML
	for (let i = 0; i < effects.length; i++) {
	  const ef = effects[i];
	  let id = ef.id;
	  let nm = ef.name + " ";
	  let fd = "";
  
	  // Skip effects with "RSVD" in their name
	  if (ef.name.indexOf("RSVD") < 0) {
		// Retrieve fxdata for this effect
		if (Array.isArray(fxdata) && fxdata.length > id) {
		  if (fxdata[id].length == 0) {
			fd = ";;!;1"; // @sliders;colours;"!" for default palette;"1" for 1D
		  } else {
			fd = fxdata[id];
		  }
  
		  // Extract and process ~# (devStage)
		  let devStage = 0;
		  const match = fd.match(/~(\d)$/); // Match ~# at the end
		  if (match) {
			devStage = parseInt(match[1]); // Extract the dev stage
			fd = fd.split("~")[0]; // keep only part before ~
		  }
  
		  // Process fxdata (palette and flags)
		  let eP = fd === '' ? [] : fd.split(";"); // effect parameters
		  let p = (eP.length < 3 || eP[2] === '') ? [] : eP[2].split(","); // palette data

		//   if(i==30)
		//   {
		//   console.log(eP);
		//   console.log(p);
		//   }
  
		  // Add palette indicator
		  if (p.length > 0 && p[0] !== "" && !isNumeric(p[0])) nm += "&#x1F3A8;"; // 🎨 Palette icon
  		  
		  let m = (eP.length < 4 || eP[3] === '') ? '1' : eP[3]; // flags
		  //   if (id == 0) m = ''; // solid has no flags

		//   if(i==30)
		//   {
		//   console.log((eP.length < 4 || eP[3] === ''));
		//   console.log(eP[3]);
		//   console.log(m);
		//   }
  
  
		  // Add effect type icons
		  if (m.length > 0) { 
			if (m.includes('p')) nm += '+'; // P⁺; // P+, supports secondary palette
			// if (m.includes('p')) nm += '&#10010;&#10133;'; // P⁺; // P+, supports secondary palette
			if (m.includes('0')) nm += "&#8226;"; // 0D effects (PWM & On/Off)
			if (m.includes('1')) nm += "&#8942;"; // 1D effects
			if (m.includes('2')) nm += "&#9638;"; // 2D effects
			if (m.includes('v')) nm += "&#9834;"; // volume effects
			if (m.includes('f')) nm += "&#9835;"; // frequency effects
			// if (m.includes('p')) nm += 'P&#8314;'; // P⁺; // P+, supports secondary palette
		  }
  
		  // Add devStage Unicode (if > 0)
		  if (devStage > 0) {
			nm += `&#${10111 + devStage};`; // Unicode 10112 starts from 1️⃣
		  }
		}
  
		// Add `data-index` for devStage filtering
		html += `<div class="fx-item" data-index="${i}">${generateListItemHtml('fx', id, nm, 'setFX', '', fd)}</div>`;
	  }
	}
  
	// Inject generated HTML into the effect list
	gId('fxlist').innerHTML = html;
  }

  function toggleDevStageMode(btn) {
  devStageExactMode = !devStageExactMode;
  btn.setAttribute('aria-pressed', String(devStageExactMode));
  btn.classList.toggle('active', devStageExactMode);
  btn.title = devStageExactMode
    ? 'Mode: = (exact dev stage)'
    : 'Mode: ≤ (up to dev stage)';
  // re-apply filter immediately with current slider value
  const v = parseInt(gId('devStageInput').value, 10);
  filterEffectsByDevStage(v);
}


function populateDevStage() {
	if (!Array.isArray(fxdata)) {
	  console.error("fxdata is not an array:", fxdata);
	  return;
	}
  
	let hasDevStages = false;
  
	// Parse fxdata and extract devStage
	fxdata.forEach((fd) => {
		let devStage = 0; // Default to stage 0
		const match = fd.match(/~(\d)$/); // Match ~# at the end
		if (match) {
			devStage = parseInt(match[1]); // Extract the dev stage
			hasDevStages = true; // Indicate dev stages exist
		}
		devStages.push(devStage);
	});
  
  
	// If any effect has a devStage, add a slider to the UI
	// if (hasDevStages) {
	// 	const sliderContainer = document.getElementById('sliders');
	// 	const sliderHTML = `
	// 	<div id="devStageSlider" class="slider">
	// 		<i class="icons slider-icon" >&#128290;</i>
	// 		<div class="sliderwrap il">
	// 		<input id="devStageInput" class="noslide" onchange="filterEffectsByDevStage(this.value)" max="4" min="0" step="1" type="range" value="4" />
	// 		<div class="sliderdisplay"></div>
	// 		</div>
	// 		<span class="tooltiptext">DevStage</span>
	// 	</div>
	// 	`;
	// 	sliderContainer.insertAdjacentHTML('beforeend', sliderHTML);
	// }

	if (hasDevStages) {
		const sliderContainer = document.getElementById('sliders');
		// const sliderHTML = `
		//   <div id="devStageSlider" class="slider">
		// 	<i class="icons slider-icon">&#128290;</i>
		// 	<div class="sliderwrap il">
		// 	  <input id="devStageInput" class="noslide" 
		// 		onchange="filterEffectsByDevStage(this.value)" 
		// 		oninput="updateSliderDisplay(this)" 
		// 		max="4" min="0" step="1" type="range" value="4" />
		// 	  <div class="sliderdisplay"></div>
		// 	</div>
		// 	<output class="sliderbubble">4</output>
		//   </div>
		// `;
		const sliderHTML = `
			<div id="devStageSlider" class="slider">
				<i id="devStageModeBtn"
				class="icons slider-icon"
				title="Mode: ≤ (tap to switch)"
				aria-pressed="false"
				onclick="toggleDevStageMode(this)">&#128290;</i>
				<div class="sliderwrap il">
				<input id="devStageInput" class="noslide"
					onchange="filterEffectsByDevStage(this.value)"
					oninput="updateSliderDisplay(this)"
					max="4" min="0" step="1" type="range" value="4" />
				<div class="sliderdisplay"></div>
				</div>
				<output class="sliderbubble">4</output>
			</div>
			`;

			// <span class="tooltiptext">DevStage</span>
		sliderContainer.insertAdjacentHTML('beforeend', sliderHTML);
	  }
	  
	  
  
  }
  
  function updateSliderDisplay(slider) {
	const bubble = slider.parentElement.parentElement.querySelector('.sliderbubble');
	if (bubble) bubble.textContent = slider.value; // Update the bubble with the slider value
  }
  
  
//   function filterEffectsByDevStage(stage) {
// 	const stageThreshold = parseInt(stage);
  
// 	// Hide/show effects based on devStage
// 	document.querySelectorAll('#fxlist .fx-item').forEach((item, index) => {
// 	  const devStage = devStages[index] || 0; // Default to 0 if not set
// 	  item.style.display = devStage <= stageThreshold ? '' : 'none';
// 	});
//   }
  // devStages should be indexed by effect id (best), or in the same order as fxdata
// If you currently push(), ensure idx you use below matches how you fill devStages.
function filterEffectsByDevStage(v) {
  v = parseInt(v, 10);
  const items = document.querySelectorAll('#fxlist .fx-item');

  items.forEach(item => {
    const idx = parseInt(item.getAttribute('data-index'), 10); // you set this in populateEffects
    const stage = devStages[idx] || 0; // default 0 if missing

    const show = devStageExactMode ? (stage === v) : (stage <= v);
    item.style.display = show ? '' : 'none';
  });
}

  
  
  
function populatePalettes()
{
	// lJson.shift(); // temporary remove default
	// lJson.sort((a,b) => (a[1]).localeCompare(b[1]));
	// lJson.unshift([0,"Default"]);

	var html = "";
	for (let pa of lJson) {
		html += generateListItemHtml(
			'palette',
			pa[0],
			pa[1],
			'setPalette',
			`<div class="lstIprev" style="${genPalPrevCss(pa[0])}"></div>`
		);
	}
	gId('pallist').innerHTML=html;
	// append custom palettes (when loading for the 1st time)
	let li = lastinfo;
	if (!isEmpty(li) && li.cpalcount) {
		for (let j = 0; j<li.cpalcount; j++) {
			let div = d.createElement("div");
			gId('pallist').appendChild(div);
			div.outerHTML = generateListItemHtml(
				'palette',
				255-j,
				'~ Custom '+j+' ~',
				'setPalette',
				`<div class="lstIprev" style="${genPalPrevCss(255-j)}"></div>`
			);
		}
	}
	// if (li.cpalcount>0) gId("rmPal").classList.remove("hide");
	// else                gId("rmPal").classList.add("hide");
}



function redrawPalPrev()
{
	d.querySelectorAll('#pallist .lstI').forEach((pal,i) =>{
		let lP = pal.querySelector('.lstIprev');
		if (lP) {
			lP.style = genPalPrevCss(pal.dataset.id);
		}
	});
}

function scale (number, inMin, inMax, outMin, outMax) {
    return (number - inMin) * (outMax - outMin) / (inMax - inMin) + outMin;
}

function genPalPrevCss(id)
{
	if (!palettesData) return;

	var paletteData = palettesData[id];

	var paletteStyle = palettesStyle[id];

	if (!paletteData) return 'display: none';

	// We need at least two colors for a gradient
	if (paletteData.length == 1) {
		paletteData[1] = paletteData[0];
		if (Array.isArray(paletteData[1])) {
			paletteData[1][0] = 255;
		}
	}

	var style_this = paletteStyle;

	// console.log(style_this)

	// var banding = true

	var gradient = [];
	for (let j = 0; j < paletteData.length; j++) {
		const e = paletteData[j];
		let r, g, b;
		let index = false;
		if (Array.isArray(e)) {
			index = Math.round(e[0]/255*100);
			r = e[1];
			g = e[2];
			b = e[3];
		} else if (e == 'r') {
			r = Math.random() * 255;
			g = Math.random() * 255;
			b = Math.random() * 255;
		} else {
			let i = e[1] - 1;
			var cd = gId('csl').children;
			r = parseInt(cd[i].dataset.r);
			g = parseInt(cd[i].dataset.g);
			b = parseInt(cd[i].dataset.b);
		}
		if (index === false) {
			index = Math.round(j / paletteData.length * 100);
		}
	
		// If banding is desired, then duplicate RGB for the next index to define the end point
		if(style_this.bg === 'B')
		{	
			var xl = index;
			var xu = index;
			if(j<paletteData.length-1)
			{
				xu = Math.round(paletteData[j+1][0]/255*100); // Original scale, get next index
			}

			var range_parts = Math.round(255/paletteData.length);

			xl = scale(xl, 0,255, 0,255-range_parts);
			xu = scale(xu, 0,255, 0,255-range_parts);

			// if last, then set the xu to be the end point
			if(j == paletteData.length-1)
			{
				xu = 100
			}
			
			gradient.push(`rgb(${r},${g},${b}) ${xl}%`);
			gradient.push(`rgb(${r},${g},${b}) ${xu}%`);

			// console.log("id="+id+",j="+j+",xl="+xl+",xu="+xu);
		}else{
			gradient.push(`rgb(${r},${g},${b}) ${index}%`); //original
		}
	}

	var result = `background: linear-gradient(to right,${gradient.join()});`;

	return result;
}

function generateListItemHtml(listName, id, name, clickAction, extraHtml = '', effectPar = '')
{
	return `<div class="lstI${id==0?' sticky':''}" data-id="${id}" ${effectPar===''?'':'data-opt="'+effectPar+'" '}onClick="${clickAction}(${id})">`+
		`<label title="(${id})" class="radio schkl" onclick="event.preventDefault()">`+ // (#1984)
			`<input type="radio" value="${id}" name="${listName}">`+
			`<span class="radiomark"></span>`+
			`<div class="lstIcontent">`+
				`<span class="lstIname">${name}</span>`+
			`</div>`+
		`</label>`+
		extraHtml +
	`</div>`;
}

function btype(b)
{
	switch (b) {
		case 2:
		case 32: return "ESP32";
		case 3:
		case 33: return "ESP32-S2";
		case 4:
		case 34: return "ESP32-S3";
		case 5:
		case 35: return "ESP32-C3";
		case 1:
		case 82: return "ESP8266";
	}
	return "?";
}

function bname(o)
{
	if (o.name=="PulSar") return o.ip;
	return o.name;
}

// function populateNodes(i,n)
// {
// 	var cn="";
// 	var urows="";
// 	var nnodes = 0;
// 	if (n.nodes) {
// 		n.nodes.sort((a,b) => (a.name).localeCompare(b.name));
// 		for (var o of n.nodes) {
// 			if (o.name) {
// 				let onoff = `<i class="icons e-icon flr ${o.type&0x80?'':'off'}" onclick="rmtTgl('${o.ip}',this);"">&#xe08f;</i>`;
// 				var url = `<a class="btn" title="${o.ip}" href="http://${o.ip}">${bname(o)}${o.vid<2307130?'':onoff}</a>`;
// 				urows += inforow(url,`${btype(o.type&0x7F)}<br><i>${o.vid==0?"N/A":o.vid}</i>`);
// 				nnodes++;
// 			}
// 		}
// 	}
// 	if (i.ndc < 0) cn += `Instance List is disabled.`;
// 	else if (nnodes == 0) cn += `No other instances found.`;
// 	cn += `<table>
// 	${inforow("Current instance:",i.name)}
// 	${urows}
// 	</table>`;
// 	gId('kn').innerHTML = cn;
// }
function populateNodes(i, n)
{
	const container = gId('kn');

	if (!container) return;

	if (!n || !Array.isArray(n.nodes) || n.nodes.length === 0)
	{
		container.innerHTML =
			'<div class="nodes-empty">No PulSar nodes discovered.</div>';

		return;
	}

	const nodes = [...n.nodes];

	nodes.sort((a, b) =>
	{
		const an = a.name || '';
		const bn = b.name || '';

		return an.localeCompare(bn);
	});

	let html = '';

	for (const node of nodes)
	{
		if (!node || !node.name) continue;

		const name = escapeNodeHtml(node.name);
		const ip = escapeNodeHtml(node.ip || '');
		const online = (node.type & 0x80) !== 0;

		html +=
			'<div class="node-card">' +

				'<div class="node-main">' +

					'<div class="node-name">' +
						name +
					'</div>' +

					'<div class="node-ip">' +
						ip +
					'</div>' +

				'</div>' +

				'<div class="node-actions">' +

					'<span class="node-status ' +
						(online ? 'online' : 'offline') +
					'">' +
						(online ? 'Online' : 'Offline') +
					'</span>' +

					'<button class="btn btn-xs" ' +
						'onclick="openNode(\'' + ip + '\')">' +
						'Open' +
					'</button>' +

				'</div>' +

			'</div>';
	}

	if (!html)
	{
		html =
			'<div class="nodes-empty">No PulSar nodes discovered.</div>';
	}

	container.innerHTML = html;
}
function escapeNodeHtml(value)
{
	return String(value)
		.replaceAll('&', '&amp;')
		.replaceAll('<', '&lt;')
		.replaceAll('>', '&gt;')
		.replaceAll('"', '&quot;')
		.replaceAll("'", '&#039;');
}


function openNode(ip)
{
	if (!ip) return;

	window.open('http://' + ip, '_blank');
}

function loadNodes()
{
	fetch(getURL('/json/nodes'), {
		method: 'get'
	})
	.then((res)=>{
		if (!res.ok) showToast('Could not load Node list!', true);
		return res.json();
	})
	.then((json)=>{
		clearErrorToast(100);
		populateNodes(lastinfo, json);
	})
	.catch((e)=>{
		showToast(e, true);
	});
}

// update the 'sliderdisplay' background div of a slider for a visual indication of slider position

// update the 'sliderdisplay' background div of a slider for a visual indication of slider position
function updateTrail(e)
{
	if (e==null) return;
	let sd = e.parentNode.getElementsByClassName('sliderdisplay')[0];
	if (sd && getComputedStyle(sd).getPropertyValue("--bg").trim() !== "none") { // trim() for Safari
		var max = e.hasAttribute('max') ? e.attributes.max.value : 255;
		var perc = Math.round(e.value * 100 / max);
		if (perc < 50) perc += 2;
		var val = `linear-gradient(90deg, var(--bg) ${perc}%, var(--c-6) ${perc}%)`;
		sd.style.backgroundImage = val;
	}
	var b = e.parentNode.parentNode.getElementsByTagName('output')[0];
	if (b) b.innerHTML = e.value;
}
// Update the 'sliderdisplay' background div of a slider for a visual indication of slider position
// function updateTrail(e) {
// 	if (e == null) return;
  
// 	// Get the max value of the slider (default is 255 if not set)
// 	var max = e.hasAttribute('max') ? e.attributes.max.value : 255;
  
// 	// Calculate the percentage position of the slider
// 	var perc = e.value * 100 / max;
// 	perc = parseInt(perc);
  
// 	// Adjust visual representation to improve small-value appearance
// 	if (perc < 50) perc += 2;
  
// 	// Set the background gradient of the sliderdisplay
// 	var val = `linear-gradient(90deg, var(--c-f) ${perc}%, var(--c-4) ${perc}%)`;
// 	e.parentNode.getElementsByClassName('sliderdisplay')[0].style.background = val;
  
// 	// Ensure the sliderbubble is updated
// 	var bubbleElement = e.parentNode.parentNode.querySelector('.sliderbubble');
// 	if (bubbleElement) {
// 	  bubbleElement.innerHTML = e.value; // Update bubble with current slider value
// 	  bubbleElement.style.display = 'block'; // Ensure the bubble is visible
// 	}
//   }

// rangetouch slider function
function toggleBubble(e)
{
	var b = e.target.parentNode.parentNode.getElementsByTagName('output')[0];
	b.classList.toggle('sliderbubbleshow');
}
// function toggleBubble(e) {
// 	var bubbleElement = e.target.parentNode.parentNode.querySelector('.sliderbubble');
// 	if (bubbleElement) {
// 	  // On 'touchstart', show the bubble
// 	  if (e.type === 'touchstart') {
// 		bubbleElement.style.display = 'block';
// 	  }
  
// 	  // On 'touchend', hide the bubble after a short delay
// 	  if (e.type === 'touchend') {
// 		setTimeout(() => {
// 		  bubbleElement.style.display = 'none';
// 		}, 500); // Adjust delay as needed
// 	  }
// 	}
//   }
  

// updates segment length upon input of segment values
function updateLen(s)
{
	if (!gId(`seg${s}s`)) return;
	var start = parseInt(gId(`seg${s}s`).value);
	var stop = parseInt(gId(`seg${s}e`).value) + (cfg.comp.seglen?start:0);
	var len = stop - start;
	let sY = gId(`seg${s}sY`);
	let eY = gId(`seg${s}eY`);
	let sX = gId(`seg${s}s`);
	let eX = gId(`seg${s}e`);
	let of = gId(`seg${s}of`);
	let mySH = gId("mkSYH");
	let mySD = gId("mkSYD");
	if (isM) {
		// do we have 1D segment *after* the matrix?
		if (start >= mw*mh) {
			if (sY) { sY.value = 0; sY.max = 0; sY.min = 0; }
			if (eY) { eY.value = 1; eY.max = 1; eY.min = 0; }
			sX.min = mw*mh; sX.max = ledCount-1;
			eX.min = mw*mh+1; eX.max = ledCount;
			if (mySH) mySH.classList.add("hide");
			if (mySD) mySD.classList.add("hide");
			if (of) of.classList.remove("hide");
		} else {
			// matrix setup
			if (mySH) mySH.classList.remove("hide");
			if (mySD) mySD.classList.remove("hide");
			if (of) of.classList.add("hide");
			let startY = parseInt(sY.value);
			let stopY = parseInt(eY.value) + (cfg.comp.seglen?startY:0);
			len *= (stopY-startY);
			let tPL = gId(`seg${s}lbtm`);
			if (stop-start>1 && stopY-startY>1) {
				// 2D segment
				if (tPL) tPL.classList.remove('hide'); // unhide transpose checkbox
				let sE = gId('fxlist').querySelector(`.lstI[data-id="${selectedFx}"]`);
				if (sE) {
					let sN = sE.querySelector(".lstIname").innerText;
					let seg = gId(`seg${s}map2D`);
					if (seg) {
						if(sN.indexOf("\u25A6")<0) seg.classList.remove('hide'); // unhide mapping for 1D effects (| in name)
						else seg.classList.add('hide');	// hide mapping otherwise
					}
				}
			} else {
				// 1D segment in 2D set-up
				if (tPL) {
					tPL.classList.add('hide'); // hide transpose checkbox
					gId(`seg${s}tp`).checked = false;	// and uncheck it
				}
			}
		}
	}
	var out = "(delete)";
	if (len > 1) {
		out = `${len} LEDs`;
	} else if (len == 1) {
		out = "1 LED";
	}

	if (gId(`seg${s}grp`) != null)
	{
		var grp = parseInt(gId(`seg${s}grp`).value);
		var spc = parseInt(gId(`seg${s}spc`).value);
		if (grp == 0) grp = 1;
		var virt = Math.ceil(len/(grp + spc));
		if (!isNaN(virt) && (grp > 1 || spc > 0)) out += ` (${virt} virtual)`;
	}
	if (isM && start >= mw*mh) out += " [strip]";

	gId(`seg${s}len`).innerHTML = out;
}

// updates background color of currently selected preset
function updatePA()
{
	let ps;
	ps = gEBCN("pres"); for (let p of ps) p.classList.remove('selected');
	ps = gEBCN("psts"); for (let p of ps) p.classList.remove('selected');
	if (currentPreset > 0) {
		var acv = gId(`p${currentPreset}o`);
		if (acv /*&& !acv.classList.contains('expanded')*/) {
			acv.classList.add('selected');
			/*
			// scroll selected preset into view (on WS refresh)
			acv.scrollIntoView({
				behavior: 'smooth',
				block: 'center'
			});
			*/
		}
		acv = gId(`p${currentPreset}qlb`);
		if (acv) acv.classList.add('selected');
	}
}
/**
 * Update visibility + value for the Live Palette IX slider.
 * Called after seg state is updated.
 *
 * Live palette IDs = 155..166 inclusive.
 */
// function updatePalLiveIXView() {
//   const wrap   = gId('palixwrap');
//   const slider = gId('sliderpalix');
//   if (!wrap || !slider) return;

//   // live palette ids: 155..166
//   const inRange = v => Number.isFinite(v) && v >= 155 && v <= 170;

//   const pid1 = Number(selectedPal);
//   const pid2 = Number(typeof selectedPal2 === 'number' ? selectedPal2 : NaN);

//   const show = inRange(pid1) || inRange(pid2);
//   wrap.style.display = show ? '' : 'none';

//   if (show && typeof updateTrail === 'function') updateTrail(slider);
// }
// function updatePalLiveIXView() { // If "Live" is active palette, then show palette IX slider
//   const wrap   = gId('palixwrap');
//   const slider = gId('sliderpalix');
//   if (!wrap || !slider || !palettesData || !palettesData.p) return;

//   const isLive = pid =>
//     Number.isFinite(pid) &&
//     palettesData.p[pid] &&
//     palettesData.p[pid].includes("Live");

//   const show = isLive(selectedPal) || isLive(selectedPal2);

//   wrap.style.display = show ? '' : 'none';
//   if (show) updateTrail(slider);
// }
function updatePalLiveIXView() { // If "Live" is active palette, then show palette IX slider
  const wrap   = gId('palixwrap');
  const slider = gId('sliderpalix');
  if (!wrap || !slider || !palettesData || !palettesData.p) return;

  const pid1 = Number(selectedPal);
  const pid2 = Number((typeof selectedPal2 === 'number') ? selectedPal2 : NaN);

  const isLive = pid =>
    Number.isFinite(pid) &&
    palettesData.p[pid] &&
    palettesData.p[pid].includes("Live");

  const show = isLive(pid1) || isLive(pid2);

  wrap.style.display = show ? '' : 'none';
  if (show && typeof updateTrail === 'function') updateTrail(slider);
}




function updateUI()
{
		
	gId('buttonPower').className = isOn ? 'active':'';
	// gId('buttonSync').className = syncSend ? 'active':'';

	updateSelectedFx();
	// updateSelectedPalette(selectedPal); // must be after updateSelectedFx() to un-hide color slots for * palettes
	updateSelectedPalette(getActivePaletteIdForUI()); // respects P+ (pal2) when toggled


	updateTrail(gId('sliderBri'));
	updateTrail(gId('sliderSpeed'));
	updateTrail(gId('sliderIntensity'));

	updateTrail(gId('sliderC1'));
	updateTrail(gId('sliderC2'));
	updateTrail(gId('sliderC3'));
	
	updateTrail(gId('sliderEffectTimePeriod'));
	updateTrail(gId('sliderGrouping'));
	updateTrail(gId('sliderDecimate'));

	updateTrail(gId('sliderpalix'));


	if (hasRGB) {
		updateTrail(gId('sliderR'));
		updateTrail(gId('sliderG'));
		updateTrail(gId('sliderB'));	
	}
	if (hasWhite) updateTrail(gId('sliderW'));
	if (hasWhite) updateTrail(gId('slidercctbri'));

	// update visibility + sync value if provided from backend
	// updatePalLiveIXView();

	var ccfg = cfg.comp.colors;
	gId('wwrap').style.display   = (hasWhite) ? "block":"none";               // white channel
	gId('wbal').style.display    = (hasCCT) ? "block":"none";                 // white balance
	gId('hexw').style.display    = (ccfg.hex) ? "block":"none";               // HEX input
	gId('picker').style.display  = (hasRGB && ccfg.picker) ? "block":"none";  // color picker wheel
	gId('hwrap').style.display   = (hasRGB && !ccfg.picker) ? "block":"none"; // hue slider
	gId('swrap').style.display   = (hasRGB && !ccfg.picker) ? "block":"none"; // saturation slider
	gId('vwrap').style.display   = (hasRGB) ? "block":"none";                 // brightness (value) slider
	gId('kwrap').style.display   = (hasRGB && !hasCCT) ? "block":"none";      // Kelvin slider
	gId('rgbwrap').style.display = (hasRGB && ccfg.rgb) ? "block":"none";     // RGB sliders
	gId('qcs-w').style.display   = (hasRGB && ccfg.quick) ? "block":"none";   // quick selection
	//gId('csl').style.display     = (hasRGB || hasWhite) ? "block":"none";     // color selectors (hide for On/Off bus)
	//gId('palw').style.display    = (hasRGB) ? "inline-block":"none";          // palettes are shown/hidden in setEffectParameters()

	updatePA();
	updatePSliders();
}

// function updateSelectedPalette(s)
// {
// 	var parent = gId('pallist');
// 	var selPaletteInput = parent.querySelector(`input[name="palette"][value="${s}"]`);
// 	if (selPaletteInput) selPaletteInput.checked = true;

// 	var selElement = parent.querySelector('.selected');
// 	if (selElement) selElement.classList.remove('selected');

// 	var selectedPalette = parent.querySelector(`.lstI[data-id="${s}"]`);
// 	if (selectedPalette)  parent.querySelector(`.lstI[data-id="${s}"]`).classList.add('selected');

// 	// Display selected palette name on button in simplified UI
// 	let selectedName = selectedPalette.querySelector(".lstIname").innerText;
// 	if (simplifiedUI) {
// 		gId("palwbtn").innerText = "Palette: " + selectedName;
// 	}

// 	// in case of special palettes (* Colors...), force show color selectors (if hidden by effect data)
// 	let cd = gId('csl').children; // color selectors
// 	if (s > 1 && s < 6) {
// 		cd[0].classList.remove('hide'); // * Color 1
// 		if (s > 2) cd[1].classList.remove('hide'); // * Color 1 & 2
// 		if (s == 5) cd[2].classList.remove('hide'); // all colors
// 	} else {
// 		for (let i of cd) if (i.dataset.hide == '1') i.classList.add('hide');
// 	}
// }
// function updateSelectedPalette(s) {
// 	if (!Number.isFinite(s)) return; // NEW guard
// 	var parent = gId('pallist');
// 	var selPaletteInput = parent.querySelector(`input[name="palette"][value="${s}"]`);
// 	if (selPaletteInput) selPaletteInput.checked = true;
  
// 	var selElement = parent.querySelector('.selected');
// 	if (selElement) selElement.classList.remove('selected');
  
// 	var selectedPalette = parent.querySelector(`.lstI[data-id="${s}"]`);
// 	if (selectedPalette) {
// 	  // Safely add 'selected' class
// 	  selectedPalette.classList.add('selected');
  
// 	  // Safely fetch and display the palette name
// 	  let selectedNameElement = selectedPalette.querySelector(".lstIname");
// 	  if (selectedNameElement) {
// 		let selectedName = selectedNameElement.innerText;
// 		if (simplifiedUI) {
// 		  gId("palwbtn").innerText = "Palette: " + selectedName;
// 		}
// 	  } else {
// 		console.warn(`.lstIname not found inside .lstI[data-id="${s}"]`);
// 	  }
// 	} else {
// 	  console.warn(`.lstI[data-id="${s}"] not found in #pallist`);
// 	}
  
// 	// Handle special palettes (* Colors...)
// 	let cd = gId('csl').children; // color selectors
// 	if (s > 1 && s < 6) {
// 	  cd[0].classList.remove('hide'); // * Color 1
// 	  if (s > 2) cd[1].classList.remove('hide'); // * Color 1 & 2
// 	  if (s == 5) cd[2].classList.remove('hide'); // all colors
// 	} else {
// 	  for (let i of cd) if (i.dataset.hide == '1') i.classList.add('hide');
// 	}
//   }
  function updateSelectedPalette(s) {
  if (!Number.isFinite(s)) return;
  const parent = gId('pallist');

  highlightSecondary = true;

  // reset palette buttons before applying highlight
  parent.querySelectorAll('.lstI').forEach(el => {
    el.style.backgroundColor = ''; // restore default
  });

  // apply highlight to ALL palette buttons if P+ active
  if (highlightSecondary && isSecondaryPaletteMode()) {
    parent.querySelectorAll('.lstI').forEach(el => {
      el.style.backgroundColor = 'rgb(70,0,0)'; // deep red (tweak as desired)
    });
  }

  // normal “selected” highlight logic
  const selPaletteInput = parent.querySelector(
    `input[name="palette"][value="${s}"]`
  );
  if (selPaletteInput) selPaletteInput.checked = true;

  const selElement = parent.querySelector('.selected');
  if (selElement) selElement.classList.remove('selected');

  const selectedPalette = parent.querySelector(`.lstI[data-id="${s}"]`);
  if (selectedPalette) {
    selectedPalette.classList.add('selected');
    const selectedNameElement = selectedPalette.querySelector(".lstIname");
    if (selectedNameElement && simplifiedUI) {
      gId("palwbtn").innerText =
        "Palette: " + selectedNameElement.innerText;
    }
  }

  // Handle special *Colors...
  const cd = gId('csl').children;
  if (s > 1 && s < 6) {
    cd[0].classList.remove('hide');
    if (s > 2) cd[1].classList.remove('hide');
    if (s == 5) cd[2].classList.remove('hide');
  } else {
    for (let i of cd) if (i.dataset.hide == '1') i.classList.add('hide');
  }
}



function updateSelectedFx()
{
	var parent = gId('fxlist');
	var selEffectInput = parent.querySelector(`input[name="fx"][value="${selectedFx}"]`);
	if (selEffectInput) selEffectInput.checked = true;

	var selElement = parent.querySelector('.selected');
	if (selElement) {
		selElement.classList.remove('selected');
		selElement.style.bottom = null; // remove element style added in slider handling
	}

	var selectedEffect = parent.querySelector(`.lstI[data-id="${selectedFx}"]`);
	if (selectedEffect) {
		selectedEffect.classList.add('selected');
		setEffectParameters(selectedFx);
		// hide non-0D effects if segment only has 1 pixel (0D)
		parent.querySelectorAll('.lstI').forEach((fx)=>{
			let ds = fx.dataset;
			if (ds.opt) {
				let opts = ds.opt.split(";");
				// console.log(opts);
				if (ds.id>0) {
					if (segLmax==0) fx.classList.add('hide'); // none of the segments selected (hide all effects)
					else {
						if ((segLmax==1 && (!opts[3] || opts[3].indexOf("0")<0)) || (!has2D && opts[3] && ((opts[3].indexOf("2")>=0 && opts[3].indexOf("1")<0)))) fx.classList.add('hide');
						else fx.classList.remove('hide');
					}
				}
			}
		});
		var selectedName = selectedEffect.querySelector(".lstIname").innerText;

		// Display selected effect name on button in simplified UI
		let selectedNameOnlyAscii = selectedName.replace(/[^\x00-\x7F]/g, "");
		if (simplifiedUI) {
			gId("fxbtn").innerText = "Effect: " + selectedNameOnlyAscii;
		}

		// hide 2D mapping and/or sound simulation options
		gId("segcont").querySelectorAll(`div[data-map="map2D"]`).forEach((seg)=>{
			if (selectedName.indexOf("\u25A6")<0) seg.classList.remove('hide'); else seg.classList.add('hide');
		});
		gId("segcont").querySelectorAll(`div[data-snd="si"]`).forEach((seg)=>{
			if (selectedName.indexOf("\u266A")<0 && selectedName.indexOf("\u266B")<0) seg.classList.add('hide'); else seg.classList.remove('hide'); // also "♫ "?
		});
	}
}

function displayRover(i,s)
{
	gId('rover').style.transform = (i.live && s.lor == 0 && i.liveseg<0) ? "translateY(0px)":"translateY(100%)";
	var sour = i.lip ? i.lip:""; if (sour.length > 2) sour = " from " + sour;
	gId('lv').innerHTML = `PulSar is receiving live ${i.lm} data${sour}`;
	gId('roverstar').style.display = (i.live && s.lor) ? "block":"none";
}

function cmpP(a, b)
{
	if (cfg.comp.idsort || !a[1].n) return (parseInt(a[0]) > parseInt(b[0]));
	// sort playlists first, followed by presets with characters and last presets with special 1st character
	const c = a[1].n.charCodeAt(0);
	const d = b[1].n.charCodeAt(0);
	if ((c>47 && c<58) || (c>64 && c<91) || (c>96 && c<123) || c>255) x = '='; else x = '>';
	if ((d>47 && d<58) || (d>64 && d<91) || (d>96 && d<123) || d>255) y = '='; else y = '>';
	const n = (a[1].playlist ? '<' : x) + a[1].n;
	return n.localeCompare((b[1].playlist ? '<' : y) + b[1].n, undefined, {numeric: true});
}

function makeWS() {
	if (ws || lastinfo.ws < 0) return;
	let url = loc ? getURL('/ws').replace("http","ws") : "ws://"+window.location.hostname+"/ws";
	ws = new WebSocket(url);
	ws.binaryType = "arraybuffer";
	ws.onmessage = (e)=>{
		// console.log(e.data);
		// console.log(e.data);
		if (e.data instanceof ArrayBuffer)
		{
			console.log("liveview packet");
			return; // liveview packet
		}
		var json = JSON.parse(e.data);
		if (json.leds)
		{
			console.log("json.leds");
			return; // JSON liveview packet
		}
		clearTimeout(jsonTimeout);
		jsonTimeout = null;
		lastUpdate = new Date();
		clearErrorToast();
		gId('connind').style.backgroundColor = "var(--c-l)";
		// json object should contain json.info AND json.state (but may not)
		var i = json.info;
		if (i) {
			parseInfo(i);
			if (isInfo) populateInfo(i);
		} else
			i = lastinfo;
		var s = json.state ? json.state : json;
		displayRover(i, s);
		readState(s);
	};
	ws.onclose = (e)=>{
		console.log("WS closed");
		gId('connind').style.backgroundColor = "var(--c-r)";
		if (wsRpt++ < 5) setTimeout(makeWS,1500); // retry WS connection
		ws = null;
	}
	ws.onopen = (e)=>{
		console.log("WS open");
		wsRpt = 0;
		reqsLegal = true;
	}
}

function readState(s,command=false)
{
	if (!s) return false;
	if (s.success) return true; // no data to process

	isOn = s.on;
	gId('sliderBri').value = s.bri;

	if (s.standby)
	{
		standbyUpdateFromState(s.standby);
	}
	
	syncSend = s.udpn.send;
	if (s.pl<0)	currentPreset = s.ps;
	else currentPreset = s.pl;

	// tr = s.transition;
	// gId('tt').value = tr/10;

	if (s.bs !== undefined) {
		gId('bs').value = s.bs;
	}


	populateSegments(s);
	var selc=0;
	var sellvl=0; // 0: selc is invalid, 1: selc is mainseg, 2: selc is first selected
	hasRGB = hasWhite = hasCCT = has2D = false;
	segLmax = 0;
	for (let i = 0; i < (s.seg||[]).length; i++)
	{
		if (sellvl == 0 && s.seg[i].id == s.mainseg) {
			selc = i;
			sellvl = 1;
		}
		if (s.seg[i].sel) {
			if (sellvl < 2) selc = i; // get first selected segment
			sellvl = 2;
			let w  = (s.seg[i].stop - s.seg[i].start);
			let h  = s.seg[i].stopY ? (s.seg[i].stopY - s.seg[i].startY) : 1;
			let lc = lastinfo.leds.seglc[i];
			hasRGB   |= !!(lc & 0x01);
			hasWhite |= !!(lc & 0x02);
			hasCCT   |= !!(lc & 0x04);
			has2D    |= w > 1 && h > 1;
			if (w*h > segLmax) segLmax = w*h;
		}
	}
	var i=s.seg[selc];
	if (sellvl == 1) {
		let lc = lastinfo.leds.seglc[selc];
		hasRGB   = !!(lc & 0x01);
		hasWhite = !!(lc & 0x02);
		hasCCT   = !!(lc & 0x04);
		has2D    = (i.stop - i.start) > 1 && (i.stopY ? (i.stopY - i.startY) : 1) > 1;
	}
	if (!i) {
		showToast('No Segments!', true);
		updateUI();
		return true;
	}

	var cd = gId('csl').querySelectorAll("button");
	for (let e = cd.length-1; e >= 0; e--) {
		cd[e].dataset.r = i.col[e][0];
		cd[e].dataset.g = i.col[e][1];
		cd[e].dataset.b = i.col[e][2];
		if (hasWhite || (!hasRGB && !hasWhite)) { cd[e].dataset.w = i.col[e][3]; }
		setCSL(cd[e]);
	}
	selectSlot(csel);
	if (i.cct != null && i.cct>=0) gId("sliderA").value = i.cct;

	gId('sliderSpeed').value = i.sx;
	gId('sliderIntensity').value = i.ix;
	gId('sliderC1').value  = i.c1 ? i.c1 : 0;
	gId('sliderC2').value  = i.c2 ? i.c2 : 0;
	gId('sliderC3').value  = i.c3 ? i.c3 : 0;
	gId('sliderEffectTimePeriod').value = i.ep;
	gId('sliderGrouping').value = i.grp;

	if (gId('sliderDecimate')) gId('sliderDecimate').value = (i.dec != null) ? i.dec : 1;

	gId('checkO1').checked = !(!i.o1);
	gId('checkO2').checked = !(!i.o2);
	gId('checkO3').checked = !(!i.o3);

	
	// gId('sliderrgbbri').value = i.rgbbri;
	// gId('slidercctbri').value = i.cctbri;
	gId('sliderpalix').value = i.palix;


	if (s.error && s.error != 0) {
	  var errstr = "";
	  switch (s.error) {
		case  1:
			errstr = "Denied!";
			break;
		case  3:
			errstr = "Buffer locked!";
			break;
		case  8:
			errstr = "Effect RAM depleted!";
			break;
		case  9:
			errstr = "JSON parsing error!";
			break;
		case 10:
		  errstr = "Could not mount filesystem!";
		  break;
		case 11:
		  errstr = "Not enough space to save preset!";
		  break;
		case 12:
		  errstr = "Preset not found.";
		  break;
		case 13:
		  errstr = "Missing ir.json.";
		  break;
		case 19:
		  errstr = "A filesystem error has occured.";
		  break;
		}
	  showToast('Error ' + s.error + ": " + errstr, true);
	}

	selectedPal = i.pal;
	selectedPal2 = (typeof i.pal2 === 'number') ? i.pal2 : selectedPal2;  // NEW
	selectedFx = i.fx;


	// reflect visibility based on the *new* palettes
	updatePalLiveIXView();


	redrawPalPrev(); // if any color changed (random palette did at least)
	updateUI();
	return true;
}


// control HTML elements for Slider and Color Control (original ported form WLED-SR)
// Technical notes
// ===============
// If an effect name is followed by an @, slider and color control is effective.
// If not effective then:
//      - For AC effects (id<128) 2 sliders and 3 colors and the palette will be shown
//      - For SR effects (id>128) 6 sliders and 3 colors and the palette will be shown
// If effective (@)
//      - a ; seperates slider controls (left) from color controls (middle) and palette control (right)
//      - if left, middle or right is empty no controls are shown
//      - a , seperates slider controls (max 7) or color controls (max 3). Palette has only one value
//      - a ! means that the default is used.
//             - For sliders: Effect speeds, Effect intensity, Custom 1, Custom 2, Custom 3, TimeMS, RateMS
//             - For colors: Fx color, Background color, Custom
//             - For palette: prompt for color palette OR palette ID if numeric (will hide palette selection)
//
// Note: If palette is on and no colors are specified 1,2 and 3 is shown in each color circle.
//       If a color is specified, the 1,2 or 3 is replaced by that specification.
// Note: Effects can override default pattern behaviour
//       - FadeToBlack can override the background setting
//       - Defining SEGCOL(<i>) can override a specific palette using these values (e.g. Color Gradient)

/**
 * Slider 0: Effect Speed
 * Slider 1: Effect Intensity
 * Slider 2: Custom 1
 * Slider 3: Custom 2
 * Slider 4: Custom 3
 * Checkbox 0: Option 1
 * Checkbox 1: Option 2 = layered icon, for layering effects
 * Checkbox 2: Option 3
 * Slider 5: Effect Time Period (ie Cycle Time, previously rate_ms)
 * Slider 6: Grouping 
 * 
 */

function setEffectParameters(idx) {
	/**
	 * 
	 * 
 * Slider 0: Effect Speed
 * Slider 1: Effect Intensity
 * Slider 2: Custom 1
 * Slider 3: Custom 2
 * Slider 4: Custom 3
 * Checkbox 0: Option 1
 * Checkbox 1: Option 2 = layered icon, for layering effects
 * Checkbox 2: Option 3
 * Slider 5: Effect Time Period (ie Cycle Time, previously rate_ms)
 * Slider 6: Grouping 
 * Slider 7: Decimate (Not controlled by effect data, toggled separately)
	 */
	if (!(Array.isArray(fxdata) && fxdata.length > idx)) return;

	d.querySelectorAll("#sliders .sliderwrap, #sliders .ochkl").forEach(el => {
	if (!el.dataset.defaultTitle) el.dataset.defaultTitle = el.title;
	});

	var controlDefined = fxdata[idx].length;

	var effectPar = fxdata[idx];
	var effectPars = (effectPar == '') ? [] : effectPar.split(";");
	var slOnOff = (effectPars.length == 0 || effectPars[0] == '') ? [] : effectPars[0].split(",");
	var coOnOff = (effectPars.length < 2 || effectPars[1] == '') ? ['1','2','3','4','5'] : effectPars[1].split(",");
	var paOnOff = (effectPars.length < 3 || effectPars[2] == '') ? [] : effectPars[2].split(",");
  
	let nSliders = 7; // Total sliders including the new ones
  
	// Set HTML slider items on/off (Sliders 0-4 only)
	d.querySelectorAll("#sliders .sliderwrap").forEach((slider, i) => {
		if (i >= 5) return;

		const label = slOnOff[i];
		slider.title = label && label !== "!" ? label : slider.dataset.defaultTitle;

		if ((!controlDefined && i < ((idx < 128) ? 2 : 5)) || (slOnOff.length > i && slOnOff[i] !== "")) {
		slider.parentElement.classList.remove('hide');
		} else {
		slider.parentElement.classList.add('hide');
		}
	});
	
	// Handle checkboxes (Checkboxes 0-2)
	const fxopt = gId('fxopt');
	fxopt.classList.toggle('fade', slOnOff.length <= 5);

	d.querySelectorAll("#sliders .ochkl").forEach((check, i) => {
		const label = slOnOff[5 + i];
		check.title = label && label !== "!" ? label : check.dataset.defaultTitle;
		check.classList.toggle('hide', slOnOff.length <= 5 || label === undefined || label === "");
	});

		
	// Effect Period and Grouping: prefer effect-defined labels.
	d.querySelectorAll("#sliders .sliderwrap").forEach((slider, i) => {
		if (i !== 5 && i !== 6) return;
		const label = slOnOff[i + 3];
		slider.title = label && label !== "!" ? label : slider.dataset.defaultTitle;
		slider.parentElement.classList.toggle('hide', label === undefined || label === "");
	});


	// --------------------------------------------------------------------
	// Perf controls override (Grouping + Decimate)
	// Must be AFTER the effect-driven hide/show logic above
	// --------------------------------------------------------------------
	const forcePerf = shouldShowPerfControls();

	// Grouping container: show if effect asked OR forced
	const grpWrap = gId('sliderGrouping');           // <input>
	const grpRow  = grpWrap ? grpWrap.closest('.slider') : null; // container div
	if (grpRow) {
		if (forcePerf) grpRow.classList.remove('hide');
		// else leave whatever effect logic decided (do nothing)
	}

	// Decimate container: only controlled by forcePerf (not effect data)
	const decWrap = gId('sliderDecimate'); 
	const decRow  = decWrap ? decWrap.closest('.slider') : null;
	if (decRow) {
		if (forcePerf) decRow.classList.remove('hide');
		else           decRow.classList.add('hide');
	}

	

  // Development override: visibility only.
  const forceAll = !!(cfg.comp && cfg.comp.fxall);

  if (forceAll)
  {
    d.querySelectorAll("#sliders .slider").forEach(slider => {
      slider.classList.remove('hide');
    });

    gId('fxopt').classList.remove('fade');

    d.querySelectorAll("#sliders .ochkl").forEach(check => {
      check.classList.remove('hide');
    });
  }

  const modeLabel = gId('modeLabel');
  if (modeLabel) {
    modeLabel.style.opacity = forceAll ? '1' : '0.7';
    modeLabel.title = forceAll ? 'Show configured effect controls' : 'Show all effect controls';
  }



  
  
	// Set the bottom position of selected effect (sticky) as the top of sliders div
	function setSelectedEffectPosition() {
	  if (simplifiedUI) return;
	  let top = parseInt(getComputedStyle(gId("sliders")).height);
	  top += 5;
	  let sel = d.querySelector('#fxlist .selected');
	  if (sel) sel.style.bottom = top + "px"; // We will need to remove this when unselected (in setFX())
	}
  
	setSelectedEffectPosition();
	if (_selFxInterval) clearInterval(_selFxInterval);
	_selFxInterval = setInterval(setSelectedEffectPosition, 750);
  
	// Set HTML color items on/off
	var cslLabel = '';
	var sep = '';
	var cslCnt = 0, oCsel = csel;
	d.querySelectorAll("#csl button").forEach((e, i) => {
	  var btn = gId("csl" + i);
	  if (coOnOff.length > i && coOnOff[i] != "") {
		btn.classList.remove('hide');
		btn.dataset.hide = 0;
		if (coOnOff[i] != "!") {
		  var abbreviation = coOnOff[i].substr(0, 2);
		  btn.innerHTML = abbreviation;
		  if (abbreviation != coOnOff[i]) {
			cslLabel += sep + abbreviation + '=' + coOnOff[i];
			sep = ', ';
		  }
		}
		else if (i == 0) btn.innerHTML = "Fx";
		else if (i == 1) btn.innerHTML = "Bg";
		else btn.innerHTML = "Cs";
		if (!cslCnt || oCsel == i) selectSlot(i); // Select 1st displayed slot or old one
		cslCnt++;
	  } else if (!controlDefined) { // If no controls then all buttons should be shown for color 1..3
		btn.classList.remove('hide');
		btn.dataset.hide = 0;
		btn.innerHTML = `${i + 1}`;
		if (!cslCnt || oCsel == i) selectSlot(i); // Select 1st displayed slot or old one
		cslCnt++;
	  } else {
		btn.classList.add('hide');
		btn.dataset.hide = 1;
		btn.innerHTML = `${i + 1}`; // Name hidden buttons 1..3 for * palettes
	  }
	});
	gId("cslLabel").innerHTML = cslLabel;
	if (cslLabel !== "") gId("cslLabel").classList.remove("hide");
	else gId("cslLabel").classList.add("hide");
  
	// Set palette on/off
	var palw = gId("palw"); // Wrapper
	var pall = gId("pall"); // Label
	var icon = '<i class="icons sel-icon" onclick="tglHex()">&#xe2b3;</i> ';
	var text = 'Color palette';
	if (hasRGB && ((!controlDefined) || (paOnOff.length > 0 && paOnOff[0] != "" && isNaN(paOnOff[0])))) {
	  palw.style.display = "inline-block";
	  if (paOnOff.length > 0 && paOnOff[0].indexOf("=") > 0) {
		var dPos = paOnOff[0].indexOf("=");
		var v = Math.max(0, Math.min(255, parseInt(paOnOff[0].substr(dPos + 1))));
		paOnOff[0] = paOnOff[0].substring(0, dPos);
	  }
	  if (paOnOff.length > 0 && paOnOff[0] != "!") text = paOnOff[0];
	} else {
	  text += ' not used';
	  palw.style.display = "none";
	  if (gId("palw").lastElementChild.tagName == "DIALOG") {
		gId("palw").lastElementChild.close();
	  }
	}
	pall.innerHTML = icon + text;
  }
  

var jsonTimeout;
var reqsLegal = false;

function requestJson(command=null)
{
	console.log("Request initiated: Command =", command);

	gId('connind').style.backgroundColor = "var(--c-y)";
	if (command && !reqsLegal) return; // stop post requests from chrome onchange event on page restore
	// if (!jsonTimeout) jsonTimeout = setTimeout(()=>{if (ws) ws.close(); ws=null; showErrorToast("requestJson"+command)}, 3000);
	if (!jsonTimeout) {
		console.log("Timeout set for 3 seconds.");
		jsonTimeout = setTimeout(() => {
			if (ws) {
				console.log("WebSocket being closed due to timeout.");
				ws.close();
			}
			ws = null;
			showErrorToast("requestJson " + command);
		}, 3000);
	}

	
	var req = null;
	var useWs = (ws && ws.readyState === WebSocket.OPEN);
	var type = command ? 'post':'get';
	if (command) {
		command.v = true; // force complete /json/si API response
		command.time = Math.floor(Date.now() / 1000);
		var t = gId('tt');
		if (t.validity.valid && command.transition==null) {
			var tn = parseInt(t.value*10);
			if (tn != tr) command.transition = tn;
		}
		req = JSON.stringify(command);
		if (req.length > 1340) useWs = false; // do not send very long requests over websocket
		if (req.length >  500 && lastinfo && lastinfo.arch == "esp8266") useWs = false; // esp8266 can only handle 500 bytes
	};

	// if (useWs) {
	// 	ws.send(req?req:'{"v":true}');
	// 	return;
	// }
	if (useWs) {
		console.log("Using WebSocket for request:", req);
		ws.send(req ? req : '{"v":true}');
		return;
	} else {
		console.log("Using fetch for request:", req);
	}
	

	fetch(getURL('/json/si'), {
		method: type,
		headers: {"Content-Type": "application/json; charset=UTF-8"},
		body: req
	})
	.then(res => {
		// console.log("Fetch response received. URL:", getURL('/json/si'), "Payload:", req);
    
		clearTimeout(jsonTimeout);
		// console.log("clearTimeout");
		jsonTimeout = null;
		// if (!res.ok) showErrorToast("json/si");
		if (!res.ok) {
			console.error("Fetch response not OK. Status:", res.status, res.statusText);
			showErrorToast("json/si");
		}
		return res.json();
	})
	.then(json => {
		console.log("Response JSON:", json);
		lastUpdate = new Date();
		clearErrorToast(3000);
		gId('connind').style.backgroundColor = "var(--c-g)";
		if (!json) { console.warn("Empty JSON response.");showToast('Empty response', true); return; }
		if (json.success) return;
		if (json.info) {
			let i = json.info;
			// console.log("parseInfo");
			parseInfo(i);
			// console.log("populatePalettes");
			populatePalettes(i);
			if (isInfo) populateInfo(i);
			if (simplifiedUI) simplifyUI();
		}
		var s = json.state ? json.state : json;
		readState(s);

		//load presets and open websocket sequentially
		if (!pJson || isEmpty(pJson)) setTimeout(()=>{
			loadPresets(()=>{
				wsRpt = 0;
				if (!(ws && ws.readyState === WebSocket.OPEN)) makeWS();
			});
		},25);
		reqsLegal = true;
		retry = false;
	})
	.catch((e)=>{
		if (!retry) {
			retry = true;
			setTimeout(requestJson,500);
		}
		showToast(e, true);
	});
}

function togglePower()
{
	isOn = !isOn;
	var obj = {"on": isOn};
	if (isOn && lastinfo && lastinfo.live && lastinfo.liveseg>=0) {
		obj.live = false;
		obj.seg = [];
		obj.seg[0] = {"id": lastinfo.liveseg, "frz": false};
	}
	if (cfg.comp.on >0 &&  isOn) obj = {"ps": cfg.comp.on }; // don't use setPreset()
	if (cfg.comp.off>0 && !isOn) obj = {"ps": cfg.comp.off}; // don't use setPreset()
	requestJson(obj);
}

function toggleStandby()
{
	if (isInfo) toggleInfo();
	if (isNodes) toggleNodes();
	if (isLv && isM) toggleLiveview();

	isStandby = !isStandby;

	gId('standby').style.transform = isStandby ? "translateY(0px)" : "translateY(100%)";
	gId('buttonStandby').className = isStandby ? "active" : "";
}
function standbySend(o)
{
	requestJson({Standby:o});
}

let standbyTargets = [];


function standbyEnter()
{
	standbySend({
		Enabled:true
	});
}


function standbyLeave()
{
	standbySend({
		Enabled:false
	});
}


function standbyAddTarget(target=null)
{
	if (!target)
	{
		target = {
			Enabled:true,
			Start:"00:00",
			End:"00:00",
			TargetID:1
		};
	}

	standbyTargets.push({
		Enabled:target.Enabled !== false,
		Start:target.Start || "00:00",
		End:target.End || "00:00",
		TargetID:parseInt(target.TargetID) || 0
	});

	standbyRenderTargets();
}


function standbyDeleteTarget(index)
{
	if (index < 0 || index >= standbyTargets.length) return;

	standbyTargets.splice(index, 1);

	standbyRenderTargets();
}


function standbyRenderTargets()
{
	const body = gId('standbyTargetsBody');

	if (!body) return;

	body.innerHTML = '';

	for (let i = 0; i < standbyTargets.length; i++)
	{
		const target = standbyTargets[i];

		const row = d.createElement('tr');

		row.innerHTML =
			'<td>' +
				'<input type="checkbox" ' +
					'id="standbyTargetEnabled_' + i + '" ' +
					(target.Enabled ? 'checked' : '') +
				'>' +
			'</td>' +

			'<td>' +
				'<input type="text" ' +
					'id="standbyTargetStart_' + i + '" ' +
					'maxlength="5" ' +
					'value="' + standbyEscapeHtml(target.Start) + '">' +
			'</td>' +

			'<td>' +
				'<input type="text" ' +
					'id="standbyTargetEnd_' + i + '" ' +
					'maxlength="5" ' +
					'value="' + standbyEscapeHtml(target.End) + '">' +
			'</td>' +

			'<td>' +
				'<input type="number" ' +
					'id="standbyTargetID_' + i + '" ' +
					'min="0" max="65534" ' +
					'value="' + target.TargetID + '">' +
			'</td>' +

			'<td>' +
				'<button class="btn btn-xs" ' +
					'onclick="standbyDeleteTarget(' + i + ')">' +
					'&#10005;' +
				'</button>' +
			'</td>';

		body.appendChild(row);
	}
}


function standbyEscapeHtml(value)
{
	return String(value)
		.replaceAll('&', '&amp;')
		.replaceAll('<', '&lt;')
		.replaceAll('>', '&gt;')
		.replaceAll('"', '&quot;')
		.replaceAll("'", '&#039;');
}


function standbyReadTargetsFromUI()
{
	const targets = [];

	for (let i = 0; i < standbyTargets.length; i++)
	{
		const enabledElement = gId('standbyTargetEnabled_' + i);
		const startElement = gId('standbyTargetStart_' + i);
		const endElement = gId('standbyTargetEnd_' + i);
		const idElement = gId('standbyTargetID_' + i);

		if (!enabledElement || !startElement || !endElement || !idElement) continue;

		targets.push({
			Enabled:enabledElement.checked,
			Start:startElement.value.trim(),
			End:endElement.value.trim(),
			TargetID:parseInt(idElement.value) || 0
		});
	}

	return targets;
}



function standbyApplyConfig()
{
    const targets = standbyReadTargetsFromUI();

    standbyTargets = targets;

    standbySend({
        Arm:gId('standbyArm').checked,
        AwakeSecs:parseInt(gId('standbyAwakeSecs').value) || 0,
        StandbySecs:parseInt(gId('standbyStandbySecs').value) || 0,
        WakeTransitionSecs:parseInt(gId('standbyWakeTransitionSecs').value) || 0,
        StandbyTransitionSecs:parseInt(gId('standbyStandbyTransitionSecs').value) || 0,
        LeaveMode:gId('standbyLeaveMode').value,
        LeaveTargetID:parseInt(gId('standbyLeaveTargetID').value) || 0,
        Targets:targets
    });
}



function standbyUpdateFromState(state)
{
	if (!state) return;

	if (gId('standbyState'))
	{
		gId('standbyState').innerText = state.Enabled ? 'Enabled' : 'Disabled';
	}

	if (gId('standbyActiveTarget'))
	{
		if (state.ActiveTargetID)
		{
			let text = String(state.ActiveTargetID);

			if (state.ActiveTargetIndex != null && state.ActiveTargetIndex >= 0)
			{
				text += ' (row ' + state.ActiveTargetIndex + ')';
			}

			gId('standbyActiveTarget').innerText = text;
		}
		else
		{
			gId('standbyActiveTarget').innerText = 'None';
		}
	}

	if (gId('standbyWakeTransitionSecs') && state.WakeTransitionSecs != null)
	{
		gId('standbyWakeTransitionSecs').value = state.WakeTransitionSecs;
	}

	if (gId('standbyStandbyTransitionSecs') && state.StandbyTransitionSecs != null)
	{
		gId('standbyStandbyTransitionSecs').value = state.StandbyTransitionSecs;
	}

	
    if (gId('standbyArm') && state.Arm != null)
        gId('standbyArm').checked = state.Arm;

    if (gId('standbyAwakeSecs') && state.AwakeSecs != null)
        gId('standbyAwakeSecs').value = state.AwakeSecs;

    if (gId('standbyStandbySecs') && state.StandbySecs != null)
        gId('standbyStandbySecs').value = state.StandbySecs;

    if (gId('standbyLeaveMode') && state.LeaveMode != null)
        gId('standbyLeaveMode').value = state.LeaveMode;

    if (gId('standbyLeaveTargetID') && state.LeaveTargetID != null)
        gId('standbyLeaveTargetID').value = state.LeaveTargetID;

    if (gId('standbyAwakeRemaining'))
        gId('standbyAwakeRemaining').innerText =
            state.AwakeTimerRunning ? state.AwakeRemainingSecs + ' s' : 'Stopped';

    if (gId('standbyStandbyRemaining'))
        gId('standbyStandbyRemaining').innerText =
            state.StandbyTimerRunning ? state.StandbyRemainingSecs + ' s' : 'Stopped';


	if (Array.isArray(state.Targets))
	{
		standbyTargets = state.Targets.map(target => ({
			Enabled:target.Enabled !== false,
			Start:target.Start || "00:00",
			End:target.End || "00:00",
			TargetID:parseInt(target.TargetID) || 0
		}));

		standbyRenderTargets();
	}
}

function toggleSync()
{
	syncSend = !syncSend;
	if (syncSend) showToast('Other lights in the network will now sync to this one.');
	else showToast('This light and other lights in the network will no longer sync.');
	var obj = {"udpn": {"send": syncSend}};
	//if (syncTglRecv) obj.udpn.recv = syncSend;
	requestJson(obj);
}

function toggleLiveview()
{
	if (isInfo && isM) toggleInfo();
	if (isNodes && isM) toggleNodes();
	isLv = !isLv;
	let wsOn = ws && ws.readyState === WebSocket.OPEN;

	var lvID = "liveview";
	if (isM && wsOn) {   
		lvID += "2D";
		if (isLv) gId('klv2D').innerHTML = `<iframe id="${lvID}" src="about:blank"></iframe>`;
		gId('mlv2D').style.transform = (isLv) ? "translateY(0px)":"translateY(100%)";
	}else{
		console.log("No isM && wsOn");
	}

	gId(lvID).style.display = (isLv) ? "block":"none";
	gId(lvID).src = (isLv) ? getURL("/" + lvID + ((wsOn) ? "?ws":"")):"about:blank";
	gId('buttonSr').classList.toggle("active");
	if (!isLv && wsOn) ws.send('{"lv":false}');
	size();
}

function toggleInfo()
{
	if (isNodes) toggleNodes();
	if (isLv && isM) toggleLiveview();
	if (isStandby) toggleStandby();
	isInfo = !isInfo;
	if (isInfo) requestJson();
	gId('info').style.transform = (isInfo) ? "translateY(0px)":"translateY(100%)";
	gId('buttonI').className = (isInfo) ? "active":"";
}

function toggleNodes()
{
	if (isStandby) toggleStandby();
	if (isInfo) toggleInfo();
	if (isLv && isM) toggleLiveview();
	isNodes = !isNodes;
	if (isNodes) loadNodes();
	gId('nodes').style.transform = (isNodes) ? "translateY(0px)":"translateY(100%)";
	gId('buttonNodes').className = (isNodes) ? "active":"";
}

function makeSeg()
{
	var ns = 0, ct = isM ? mw : ledCount;
	var lu = lowestUnused;
	let li = lastinfo;
	if (lu > 0) {
		let xend = parseInt(gId(`seg${lu -1}e`).value,10) + (cfg.comp.seglen?parseInt(gId(`seg${lu -1}s`).value,10):0);
		if (isM) {
			ns = 0;
		} else {
			if (xend < ledCount) ns = xend;
			ct -= cfg.comp.seglen?ns:0;
		}
	}
	gId('segutil').scrollIntoView({
		behavior: 'smooth',
		block: 'start',
	});
	var cn = `<div class="seg lstI expanded">`+
		`<div class="segin">`+
			`<input class="ptxt show" type="text" id="seg${lu}t" autocomplete="off" maxlength=32 value="" placeholder="New segment ${lu}"/>`+
			`<table class="segt">`+
				`<tr>`+
					`<td width="38%">${isM?'Start X':'Start LED'}</td>`+
					`<td width="38%">${isM?(cfg.comp.seglen?"Width":"Stop X"):(cfg.comp.seglen?"LED count":"Stop LED")}</td>`+
				`</tr>`+
				`<tr>`+
					`<td><input class="segn" id="seg${lu}s" type="number" min="0" max="${isM?mw-1:ledCount-1}" value="${ns}" oninput="updateLen(${lu})" onkeydown="segEnter(${lu})"></td>`+
					`<td><input class="segn" id="seg${lu}e" type="number" min="0" max="${ct}" value="${ct}" oninput="updateLen(${lu})" onkeydown="segEnter(${lu})"></td>`+
					`<td><button class="btn btn-xs" onclick="setSeg(${lu});"><i class="icons bth-icon" id="segc${lu}">&#xe390;</i></button></td>`+
				`</tr>`+
				`<tr id="mkSYH" class="${isM?"":"hide"}"><td>Start Y</td><td>${cfg.comp.seglen?'Height':'Stop Y'}</td></tr>`+
				`<tr id="mkSYD" class="${isM?"":"hide"}">`+
					`<td><input class="segn" id="seg${lu}sY" type="number" min="0" max="${mh-1}" value="0" oninput="updateLen(${lu})" onkeydown="segEnter(${lu})"></td>`+
					`<td><input class="segn" id="seg${lu}eY" type="number" min="0" max="${mh}" value="${isM?mh:1}" oninput="updateLen(${lu})" onkeydown="segEnter(${lu})"></td>`+
				`</tr>`+
			`</table>`+
			`<div class="h" id="seg${lu}len">${ledCount - ns} LEDs</div>`+
			`<div class="c"><button class="btn btn-p" onclick="resetUtil()">Cancel</button></div>`+
		`</div>`+
	`</div>`;
	gId('segutil').innerHTML = cn;
}

function resetUtil(off=false)
{
	gId('segutil').innerHTML = `<div class="seg btn btn-s${off?' off':''}" style="padding:0;margin-bottom:12px;">`
	+ '<label class="check schkl"><input type="checkbox" id="selall" onchange="selSegAll(this)"><span class="checkmark"></span></label>'
	+ `<div class="segname" ${off?'':'onclick="makeSeg()"'}><i class="icons btn-icon">&#xe18a;</i>Add segment</div>`
	+ '<div class="pop hide" onclick="event.stopPropagation();">'
	+ `<i class="icons g-icon" title="Select group" onclick="this.nextElementSibling.classList.toggle('hide');">&#xE34B;</i>`
	+ '<div class="pop-c hide"><span style="color:var(--c-f);" onclick="selGrp(0);">&#x278A;</span><span style="color:var(--c-r);" onclick="selGrp(1);">&#x278B;</span><span style="color:var(--c-g);" onclick="selGrp(2);">&#x278C;</span><span style="color:var(--c-l);" onclick="selGrp(3);">&#x278D;</span></div>'
	+ '</div></div>';
	gId('selall').checked = true;
	for (var i = 0; i <= lSeg; i++) {
		if (!gId(`seg${i}`)) continue;
		if (!gId(`seg${i}sel`).checked) gId('selall').checked = false; // uncheck if at least one is unselected.
	}
	if (lSeg>2) d.querySelectorAll("#Segments .pop").forEach((e)=>{e.classList.remove("hide");});
}

function makePlSel(el, incPl=false)
{
	var plSelContent = "";
	delete pJson["0"];	// remove filler preset
	Object.entries(pJson).sort(cmpP).forEach((a)=>{
		var n = a[1].n ? a[1].n : "Preset " + a[0];
		if (cfg.comp.idsort) n = a[0] + ' ' + n;
		if (!(!incPl && a[1].playlist && a[1].playlist.ps)) // skip playlists, sub-playlists not yet supported
			plSelContent += `<option value="${a[0]}" ${a[0]==el?"selected":""}>${n}</option>`;
	});
	return plSelContent;
}

function refreshPlE(p)
{
	var plEDiv = gId(`ple${p}`);
	if (!plEDiv) return;
	var content = "<div class=\"first c\">Playlist entries</div>";
	plJson[p].ps.forEach((e,i)=>{content += makePlEntry(p,i);});

	content += `<div class="hrz"></div>`;
	plEDiv.innerHTML = content;
	var dels = plEDiv.getElementsByClassName("btn-pl-del");
	if (dels.length < 2) dels[0].style.display = "none";

	d.querySelectorAll(`#seg${p+100} .sel`).forEach((i)=>{
		if (i.dataset.val) {
			if (parseInt(i.dataset.val) > 0) i.value = i.dataset.val;
			else plJson[p].ps[i.dataset.index] = parseInt(i.value);
		}
	});
}


// p: preset ID, i: ps index
function addPl(p,i)
{
	plJson[p].ps.splice(i+1,0,0);
	plJson[p].dur.splice(i+1,0,plJson[p].dur[i]);
	plJson[p].transition.splice(i+1,0,plJson[p].transition[i]);
	refreshPlE(p);
}

function delPl(p,i)
{
	if (plJson[p].ps.length < 2) return;
	plJson[p].ps.splice(i,1);
	plJson[p].dur.splice(i,1);
	plJson[p].transition.splice(i,1);
	refreshPlE(p);
}

function plePs(p,i,field)
{
	plJson[p].ps[i] = parseInt(field.value);
}

function pleDur(p,i,field)
{
	if (field.validity.valid)
		plJson[p].dur[i] = Math.floor(field.value*10);
}

function pleTr(p,i,field)
{
	if (field.validity.valid)
		plJson[p].transition[i] = Math.floor(field.value*10);
}

function plR(p)
{
	var pl = plJson[p];
	pl.r = gId(`pl${p}rtgl`).checked;
	if (gId(`pl${p}rptgl`).checked) { // infinite
		pl.repeat = 0;
		delete pl.end;
		gId(`pl${p}o1`).style.display = "none";
	} else {
		pl.repeat = parseInt(gId(`pl${p}rp`).value);
		pl.end = parseInt(gId(`pl${p}selEnd`).value);
		gId(`pl${p}o1`).style.display = "block";
	}
}

function makeP(i,pl)
{
	var content = "";
	const bps = lastinfo.leds.bootps;
	if (pl) {
		if (i===0) plJson[0] = {
			ps: [1],
			dur: [100],
			transition: [tr],
			repeat: 0,
			r: false,
			end: 0
		};
		var rep = plJson[i].repeat ? plJson[i].repeat : 0;
		content =
`<div id="ple${i}" style="margin-top:10px;"></div><label class="check revchkl">Shuffle
	<input type="checkbox" id="pl${i}rtgl" onchange="plR(${i})" ${plJson[i].r||rep<0?"checked":""}>
	<span class="checkmark"></span>
</label>
<label class="check revchkl">Repeat indefinitely
	<input type="checkbox" id="pl${i}rptgl" onchange="plR(${i})" ${rep>0?"":"checked"}>
	<span class="checkmark"></span>
</label>
<div id="pl${i}o1" style="display:${rep>0?"block":"none"}">
<div class="c">Repeat <input type="number" id="pl${i}rp" oninput="plR(${i})" max=127 min=0 value=${rep>0?rep:1}> times</div>
<div class="sel">End preset:<br>
<div class="sel-p"><select class="sel-ple" id="pl${i}selEnd" onchange="plR(${i})" data-val=${plJson[i].end?plJson[i].end:0}>
<option value="0">None</option>
<option value="255" ${plJson[i].end && plJson[i].end==255?"selected":""}>Restore preset</option>
${makePlSel(plJson[i].end?plJson[i].end:0, true)}
</select></div></div>
</div>
<div class="c"><button class="btn btn-p" onclick="testPl(${i}, this)"><i class='icons btn-icon'>&#xe139;</i>Test</button></div>`;
	} else {
		content =
`<label class="check revchkl">
	<span class="lstIname">Include brightness</span>
	<input type="checkbox" id="p${i}ibtgl" checked>
	<span class="checkmark"></span>
</label>
<label class="check revchkl">
	<span class="lstIname">Save segment bounds</span>
	<input type="checkbox" id="p${i}sbtgl" checked>
	<span class="checkmark"></span>
</label>
<label class="check revchkl">
	<span class="lstIname">Checked segments only</span>
	<input type="checkbox" id="p${i}sbchk">
	<span class="checkmark"></span>
</label>`;
		if (Array.isArray(lastinfo.maps) && lastinfo.maps.length>1) {
			content += `<div class="lbl-l">Ledmap:&nbsp;<div class="sel-p"><select class="sel-p" id="p${i}lmp"><option value="">Unchanged</option>`;
			for (const k of lastinfo.maps) content += `<option value="${k.id}"${(i>0 && pJson[i].ledmap==k.id)?" selected":""}>${k.id==0?'Default':(k.n?k.n:'ledmap'+k.id+'.json')}</option>`;
			content += "</select></div></div>";
		}
	}

	return `<input type="text" class="ptxt ${i==0?'show':''}" id="p${i}txt" autocomplete="off" maxlength=32 value="${(i>0)?pName(i):""}" placeholder="Enter name..."/>
<div class="c">Quick load label: <input type="text" class="stxt" maxlength=2 value="${qlName(i)}" id="p${i}ql" autocomplete="off"/></div>
<div class="h">(leave empty for no Quick load button)</div>
<div ${pl&&i==0?"style='display:none'":""}>
<label class="check revchkl">
	<span class="lstIname">${pl?"Show playlist editor":(i>0)?"Overwrite with state":"Use current state"}</span>
	<input type="checkbox" id="p${i}cstgl" onchange="tglCs(${i})" ${(i==0||pl)?"checked":""}>
	<span class="checkmark"></span>
</label>
</div>
<div class="po2" id="p${i}o2">API command<br><textarea class="apitxt" id="p${i}api"></textarea></div>
<div class="po1" id="p${i}o1">${content}</div>
<label class="check revchkl">
	<span class="lstIname">Apply at boot</span>
	<input type="checkbox" id="p${i}bps" ${i==bps?"checked":""}>
	<span class="checkmark"></span>
</label>
<div class="c m6">Save to ID <input id="p${i}id" type="number" oninput="checkUsed(${i})" max=250 min=1 value=${(i>0)?i:getLowestUnusedP()}></div>
<div class="c">
	<button class="btn btn-p" onclick="saveP(${i},${pl})"><i class="icons btn-icon">&#xe390;</i>Save</button>
	${(i>0)?'<button class="btn btn-p" id="p'+i+'del" onclick="delP('+i+')"><i class="icons btn-icon">&#xe037;</i>Delete':'<button class="btn btn-p" onclick="resetPUtil()">Cancel'}</button>
</div>
<div class="pwarn ${(i>0)?"bp":""} c" id="p${i}warn"></div>
${(i>0)? ('<div class="h">ID ' +i+ '</div>'):""}`;
}

function makePUtil()
{
	let p = gId('putil');
	p.classList.remove('staybot');
	p.classList.add('pres');
	p.innerHTML = `<div class="presin expanded">${makeP(0)}</div>`;
	let pTx = gId('p0txt');
	pTx.focus();
	pTx.value = eJson.find((o)=>{return o.id==selectedFx}).name;
	pTx.select();
	p.scrollIntoView({
		behavior: 'smooth',
		block: 'center'
	});
	gId('psFind').classList.remove('staytop');

}




function makePlEntry(p,i)
{
	return `<div class="plentry">
	<div class="hrz"></div>
	<table>
	<tr>
		<td width="80%" colspan=2>
			<div class="sel-p"><select class="sel-pl" onchange="plePs(${p},${i},this)" data-val="${plJson[p].ps[i]}" data-index="${i}">
			${makePlSel(plJson[p].ps[i])}
			</select></div>
		</td>
		<td class="c"><button class="btn btn-pl-add" onclick="addPl(${p},${i})"><i class="icons btn-icon">&#xe18a;</i></button></td>
	</tr>
	<tr>
		<td class="c">Duration</td>
		<td class="c">Transition</td>
		<td class="c">#${i+1}</td>
	</tr>
	<tr>
		<td class="c" width="40%"><input class="segn" type="number" placeholder="Duration" max=6553.0 min=0.2 step=0.1 oninput="pleDur(${p},${i},this)" value="${plJson[p].dur[i]/10.0}">s</td>
		<td class="c" width="40%"><input class="segn" type="number" placeholder="Transition" max=65.0 min=0.0 step=0.1 oninput="pleTr(${p},${i},this)" value="${plJson[p].transition[i]/10.0}">s</td>
		<td class="c"><button class="btn btn-pl-del" onclick="delPl(${p},${i})"><i class="icons btn-icon">&#xe037;</i></button></div></td>
	</tr>
	</table>
</div>`;
}

function makePlUtil()
{
	if (pNum < 2) {
		showToast("You need at least 2 presets to make a playlist!"); //return;
	}
	let p = gId('putil');
	p.classList.remove('staybot');
	p.classList.add('pres');
	p.innerHTML = `<div class="presin expanded" id="seg100">${makeP(0,true)}</div></div>`;
	refreshPlE(0);
	gId('p0txt').focus();
	p.scrollIntoView({
		behavior: 'smooth',
		block: 'center'
	});
	gId('psFind').classList.remove('staytop');
}

/**
 * Adding Standby utility
 */
// function resetPUtil()
// {
// 	gId('psFind').classList.add('staytop');
// 	let p = gId('putil');
// 	p.classList.add('staybot');
// 	p.classList.remove('pres');
// 	p.innerHTML = `<button class="btn btn-s" onclick="makePUtil()" style="float:left;"><i class="icons btn-icon">&#xe18a;</i>Preset</button>`
// 	+ `<button class="btn btn-s" onclick="makePlUtil()" style="float:right;"><i class="icons btn-icon">&#xe18a;</i>Playlist</button>`;
// }
function resetPUtil() {
  gId('psFind').classList.add('staytop');
  const p = gId('putil');
  p.classList.add('staybot');
  p.classList.remove('pres');
  p.innerHTML =
    `<button class="btn btn-s" onclick="makePUtil()" style="float:left;"><i class="icons btn-icon">&#xe18a;</i>Preset</button>` +
    `<button class="btn btn-s" onclick="makePlUtil()" style="float:right;"><i class="icons btn-icon">&#xe18a;</i>Playlist</button>`;
}


function tglCs(i)
{
	var pss = gId(`p${i}cstgl`).checked;
	gId(`p${i}o1`).style.display = pss? "block" : "none";
	gId(`p${i}o2`).style.display = !pss? "block" : "none";
}

function tglSegn(s)
{
	let t = gId(s<100?`seg${s}t`:`p${s-100}txt`);
	if (t) {
		t.classList.toggle('show');
		t.focus();
		t.select();
	}
	event.preventDefault();
	event.stopPropagation();
}

function selSegAll(o)
{
	var obj = {"seg":[]};
	for (let i=0; i<=lSeg; i++) if (gId(`seg${i}`)) obj.seg.push({"id":i,"sel":o.checked});
	requestJson(obj);
}

function selSegEx(s)
{
	var obj = {"seg":[]};
	for (let i=0; i<=lSeg; i++) if (gId(`seg${i}`)) obj.seg.push({"id":i,"sel":(i==s)});
	obj.mainseg = s;
	requestJson(obj);
}

function selSeg(s)
{
	var sel = gId(`seg${s}sel`).checked;
	var obj = {"seg": {"id": s, "sel": sel}};
	requestJson(obj);
}

function selGrp(g)
{
	event.preventDefault();
	event.stopPropagation();
	var obj = {"seg":[]};
	for (let i=0; i<=lSeg; i++) if (gId(`seg${i}`)) obj.seg.push({"id":i,"sel":false});
	gId(`segcont`).querySelectorAll(`div[data-set="${g}"]`).forEach((s)=>{
		let i = parseInt(s.id.substring(3));
		obj.seg[i] = {"id":i,"sel":true};
	});
	if (obj.seg.length) requestJson(obj);
}

function rptSeg(s)
{
	//TODO: 2D support
	var name = gId(`seg${s}t`).value;
	var start = parseInt(gId(`seg${s}s`).value);
	var stop = parseInt(gId(`seg${s}e`).value);
	if (stop == 0) {return;}
	var rev = gId(`seg${s}rev`).checked;
	var mi = gId(`seg${s}mi`).checked;
	var sel = gId(`seg${s}sel`).checked;
	var pwr = gId(`seg${s}pwr`).classList.contains('act');
	var obj = {"seg": {"id": s, "n": name, "start": start, "stop": (cfg.comp.seglen?start:0)+stop, "rev": rev, "mi": mi, "on": pwr, "bri": parseInt(gId(`seg${s}bri`).value), "sel": sel}};
	if (gId(`seg${s}grp`)) {
		var grp = parseInt(gId(`seg${s}grp`).value);
		var spc = parseInt(gId(`seg${s}spc`).value);
		var ofs = parseInt(gId(`seg${s}of` ).value);
		obj.seg.grp = grp;
		obj.seg.spc = spc;
		obj.seg.of  = ofs;
	}
	obj.seg.rpt = true;
	expand(s);
	requestJson(obj);
}

function setSeg(s)
{
	var name = gId(`seg${s}t`).value;
	let sX = gId(`seg${s}s`);
	let eX = gId(`seg${s}e`);
	var start = parseInt(sX.value);
	var stop = parseInt(eX.value) + (cfg.comp.seglen?start:0);
	if (start<sX.min || start>sX.max) {sX.value=sX.min; return;} // prevent out of bounds
	if (stop<eX.min || stop-(cfg.comp.seglen?start:0)>eX.max) {eX.value=eX.max; return;} // prevent out of bounds
	if ((cfg.comp.seglen && stop == 0) || (!cfg.comp.seglen && stop <= start)) {delSeg(s); return;}
	var obj = {"seg": {"id": s, "n": name, "start": start, "stop": stop}};
	if (isM && start<mw*mh) {
		let sY = gId(`seg${s}sY`);
		let eY = gId(`seg${s}eY`);
		var startY = parseInt(sY.value);
		var stopY = parseInt(eY.value) + (cfg.comp.seglen?startY:0);
		if (startY<sY.min || startY>sY.max) {sY.value=sY.min; return;} // prevent out of bounds
		if (stopY<eY.min || stopY>eY.max) {eY.value=eY.max; return;} // prevent out of bounds
		obj.seg.startY = startY;
		obj.seg.stopY = stopY;
	}
	let g = gId(`seg${s}grp`);
	if (g) { // advanced options, not present in new segment dialog (makeSeg())
		let grp = parseInt(g.value);
		let spc = parseInt(gId(`seg${s}spc`).value);
		let ofs = parseInt(gId(`seg${s}of` ).value);
		obj.seg.grp = grp;
		obj.seg.spc = spc;
		obj.seg.of  = ofs;
		if (isM && gId(`seg${s}tp`)) obj.seg.tp = gId(`seg${s}tp`).checked;
	}
	resetUtil(); // close add segment dialog just in case
	requestJson(obj);
}

function delSeg(s)
{
	if (segCount < 2) {
		showToast("You need to have multiple segments to delete one!");
		return;
	}
	segCount--;
	var obj = {"seg": {"id": s, "stop": 0}};
	requestJson(obj);
}

function setRev(s)
{
	var rev = gId(`seg${s}rev`).checked;
	var obj = {"seg": {"id": s, "rev": rev}};
	requestJson(obj);
}

function setRevY(s)
{
	var rev = gId(`seg${s}rY`).checked;
	var obj = {"seg": {"id": s, "rY": rev}};
	requestJson(obj);
}

function setMi(s)
{
	var mi = gId(`seg${s}mi`).checked;
	var obj = {"seg": {"id": s, "mi": mi}};
	requestJson(obj);
}

function setMiY(s)
{
	var mi = gId(`seg${s}mY`).checked;
	var obj = {"seg": {"id": s, "mY": mi}};
	requestJson(obj);
}

function setM12(s)
{
	var value = gId(`seg${s}m12`).selectedIndex;
	var obj = {"seg": {"id": s, "m12": value}};
	requestJson(obj);
}

function setSi(s)
{
	var value = gId(`seg${s}si`).selectedIndex;
	var obj = {"seg": {"id": s, "si": value}};
	requestJson(obj);
}

function setTp(s)
{
	var tp = gId(`seg${s}tp`).checked;
	var obj = {"seg": {"id": s, "tp": tp}};
	requestJson(obj);
}

function setGrp(s, g)
{
	event.preventDefault();
	event.stopPropagation();
	var obj = {"seg": {"id": s, "set": g}};
	requestJson(obj);
}

function setSegPwr(s)
{
	var pwr = gId(`seg${s}pwr`).classList.contains('act');
	var obj = {"seg": {"id": s, "on": !pwr}};
	requestJson(obj);
}

function setSegBri(s)
{
	var obj = {"seg": {"id": s, "bri": parseInt(gId(`seg${s}bri`).value)}};
	requestJson(obj);
}

function tglFreeze(s=null)
{
	var obj = {"seg": {"frz": "t"}}; // toggle
	if (s!==null) {
		obj.seg.id = s;
		// if live segment, enter live override (which also unfreezes)
		if (lastinfo && s==lastinfo.liveseg && lastinfo.live) obj = {"lor":1};
	}
	requestJson(obj);
}

function setFX(ind = null)
{
	if (ind === null) {
		ind = parseInt(d.querySelector('#fxlist input[name="fx"]:checked').value);
	} else {
		d.querySelector(`#fxlist input[name="fx"][value="${ind}"]`).checked = true;
	}

	// Close effect dialog in simplified UI
	if (simplifiedUI) {
		gId("fx").lastElementChild.close();
	}

	var obj = {"seg": {"fx": parseInt(ind), "fxdef": cfg.comp.fxdef}}; // fxdef sets effect parameters to default values
	requestJson(obj);
}



// function setPalette(paletteId = null)
// {
// 	if (paletteId === null) {
// 		paletteId = parseInt(d.querySelector('#pallist input[name="palette"]:checked').value);
// 	} else {
// 		d.querySelector(`#pallist input[name="palette"][value="${paletteId}"]`).checked = true;
// 	}

// 	// Close palette dialog in simplified UI
// 	if (simplifiedUI) {
// 		gId("palw").lastElementChild.close();
// 	}

// 	var obj = {"seg": {"pal": paletteId}};
// 	requestJson(obj);
// }


////////////////////////////////////////////

// // P+ state (reads button first, falls back to localStorage)
// function isSecondaryPaletteMode() {
//   const btn = document.getElementById('secPalToggle');
//   if (btn) return btn.getAttribute('aria-pressed') === 'true';
//   return localStorage.getItem('useSecondaryPalette') === 'true';
// }

// // Current segment (adjust if your global differs)
// function getActiveSeg() {
//   if (window.lastinfo && Array.isArray(lastinfo.seg)) {
//     const sel = (typeof segId === 'number') ? segId : 0;
//     return lastinfo.seg[sel] || {};
//   }
//   return {};
// }

// // Which palette id should the UI show as selected right now?
// function getActivePaletteIdForUI() {
//   return isSecondaryPaletteMode() ? selectedPal2 : selectedPal;  // UPDATED
// }


// // Initialize the P+ toggle and keep the list selection in sync
// function initSecPalToggle() {
//   const btn = document.getElementById('secPalToggle');
//   if (!btn) return;

//   const saved = localStorage.getItem('useSecondaryPalette');
//   const active = (saved === 'true');
//   btn.setAttribute('aria-pressed', String(active));
//   btn.classList.toggle('active', active);

//   // ensure list highlights the correct palette on init
//   updateSelectedPalette(getActivePaletteIdForUI());

//   btn.addEventListener('click', () => {
//     const nowActive = !(btn.getAttribute('aria-pressed') === 'true');
//     btn.setAttribute('aria-pressed', String(nowActive));
//     btn.classList.toggle('active', nowActive);
//     localStorage.setItem('useSecondaryPalette', String(nowActive));

//     // immediately reflect which palette is “active” (pal vs pal2)
//     updateSelectedPalette(getActivePaletteIdForUI());
//   }, { passive: true });
// }


////////////////////////////////////////////

// Current segment (adjust if your global differs)
function getActiveSeg() {
  if (window.lastinfo && Array.isArray(lastinfo.seg)) {
    const sel = (typeof segId === 'number') ? segId : 0;
    return lastinfo.seg[sel] || {};
  }
  return {};
}

// Which palette id should the UI show as selected right now?
function getActivePaletteIdForUI() {
  return isSecondaryPaletteMode() ? selectedPal2 : selectedPal;  // UPDATED
}

function isSecondaryPaletteMode() {
  const btn = document.getElementById('secPalToggle');
  return btn ? (btn.getAttribute('aria-pressed') === 'true') : false;
}
function initSecPalToggle() {
  const btn = document.getElementById('secPalToggle');
  if (!btn) return;

  // Always default to primary palette on page load
  btn.setAttribute('aria-pressed', 'false');
  btn.classList.remove('active');

  // Ensure the list highlights the correct palette (primary)
  updateSelectedPalette(getActivePaletteIdForUI());

  // Toggle only affects the button state + list highlight
  btn.addEventListener('click', () => {
    const nowActive = (btn.getAttribute('aria-pressed') !== 'true');
    btn.setAttribute('aria-pressed', String(nowActive));
    btn.classList.toggle('active', nowActive);

    // Immediately reflect which palette is “active” in the list
    updateSelectedPalette(getActivePaletteIdForUI());
  }, { passive: true });
}






function setPalette(paletteId = null) {
  if (paletteId === null) {
    const checked = document.querySelector('#pallist input[name="palette"]:checked');
    if (!checked) return;
    paletteId = parseInt(checked.value, 10);
  } else {
    const radio = document.querySelector(`#pallist input[name="palette"][value="${paletteId}"]`);
    if (radio) radio.checked = true;
  }
  if (typeof simplifiedUI !== 'undefined' && simplifiedUI) {
    document.getElementById("palw").lastElementChild.close();
  }
  const segObj = isSecondaryPaletteMode() ? { pal2: paletteId } : { pal: paletteId };
  requestJson({ seg: segObj });

  // show/hide Live Palette IX based on the chosen palette id
//   updatePalLiveIXView({ paletteId });

}




function setBri()
{
	var obj = {"bri": parseInt(gId('sliderBri').value)};
	requestJson(obj);
}

function setSpeed()
{
	var obj = {"seg": {"sx": parseInt(gId('sliderSpeed').value)}};
	requestJson(obj);
}

function setIntensity()
{
	var obj = {"seg": {"ix": parseInt(gId('sliderIntensity').value)}};
	requestJson(obj);
}

function setEffectTimePeriod()
{
	var obj = {"seg": {"ep": parseInt(gId('sliderEffectTimePeriod').value)}};
	requestJson(obj);
}
function setGrouping()
{
	var obj = {"seg": {"grp": parseInt(gId('sliderGrouping').value)}};
	requestJson(obj);
}

function setDecimate()
{
  var obj = {"seg": {"dec": parseInt(gId('sliderDecimate').value)}};
  requestJson(obj);
}




function setCustom(i=1)
{
	if (i<1 || i>3) return;
	var obj = {"seg": {}};
	var val = parseInt(gId(`sliderC${i}`).value);
	if      (i===3) obj.seg.c3 = val;
	else if (i===2) obj.seg.c2 = val;
	else            obj.seg.c1 = val;
	requestJson(obj);
}

function setOption(i=1, v=false)
{
	if (i<1 || i>3) return;
	var obj = {"seg": {}};
	if      (i===3) obj.seg.o3 = !(!v); //make sure it is bool
	else if (i===2) obj.seg.o2 = !(!v); //make sure it is bool
	else            obj.seg.o1 = !(!v); //make sure it is bool
	requestJson(obj);
}

function setLor(i)
{
	var obj = {"lor": i};
	requestJson(obj);
}

function setPreset(i)
{
	var obj = {"ps":i};
	if (!isPlaylist(i) && pJson && pJson[i] && (!pJson[i].win || pJson[i].win.indexOf("Please") <= 0)) {
		// we will send the complete preset content as to avoid delay introduced by
		// async nature of applyPreset() and having to read the preset from file system.
		obj = {"pd":i}; // use "pd" instead of "ps" to indicate that we are sending the preset content directly
		Object.assign(obj, pJson[i]);
		delete obj.ql; // no need for quick load
		delete obj.n;  // no need for name
	}
	if (isPlaylist(i)) obj.on = true; // force on

	// // Resolve playlist psn[] => ps[] before sending to ESP
	// if (obj.playlist && obj.playlist.psn) {
	// 	const psArray = [];
	// 	const names = obj.playlist.psn;

	// 	names.forEach(name => {
	// 		let found = 0;

	// 		// Search pJson for matching preset name
	// 		for (const pid in pJson) {
	// 			if (!pJson[pid]) continue;
	// 			if (pJson[pid].n && pJson[pid].n.toLowerCase() === name.toLowerCase()) {
	// 				found = parseInt(pid);
	// 				break;
	// 			}
	// 		}

	// 		psArray.push(found);
	// 	});

	// 	obj.playlist.ps = psArray;   // <-- This becomes the numeric playlist list
	// 	console.debug("Playlist name→id mapping:", names, "=>", psArray);
	// }


	showToast("Loading preset " + pName(i) +" (" + i + ")");
	requestJson(obj);
}

function saveP(i,pl)
{
	pI = parseInt(gId(`p${i}id`).value);
	if (!pI || pI < 1) pI = (i>0) ? i : getLowestUnusedP();
	if (pI > 250) {alert("Preset ID must be 250 or less."); return;}
	pN = gId(`p${i}txt`).value;
	if (pN == "") pN = (pl?"Playlist ":"Preset ") + pI;
	var obj = {};
	if (!gId(`p${i}cstgl`).checked) {
		var raw = gId(`p${i}api`).value;
		try {
			obj = JSON.parse(raw);
		} catch (e) {
			obj.win = raw;
			if (raw.length < 2) {
				gId(`p${i}warn`).innerHTML = "&#9888; Please enter your API command first";
				return;
			} else if (raw.indexOf('{') > -1) {
				gId(`p${i}warn`).innerHTML = "&#9888; Syntax error in custom JSON API command";
				return;
			} else if (raw.indexOf("Please") == 0) {
				gId(`p${i}warn`).innerHTML = "&#9888; Please refresh the page before modifying this preset";
				return;
			}
		}
		obj.o = true;
	} else {
		if (pl) {
			obj.playlist = plJson[i];
			obj.on = true;
			obj.o = true;
		} else {
			obj.ib = gId(`p${i}ibtgl`).checked;
			obj.sb = gId(`p${i}sbtgl`).checked;
			obj.sc = gId(`p${i}sbchk`).checked;
			if (gId(`p${i}lmp`) && gId(`p${i}lmp`).value!=="") obj.ledmap = parseInt(gId(`p${i}lmp`).value);
		}
	}

	if (gId(`p${i}bps`).checked) obj.bootps = pI;
	
	obj.psave = pI; obj.n = pN;
	var pQN = gId(`p${i}ql`).value;
	if (pQN.length > 0) obj.ql = pQN;

	showToast("Saving " + pN +" (" + pI + ")");
	requestJson(obj);
	if (obj.o) {
		pJson[pI] = obj;
		delete pJson[pI].psave;
		delete pJson[pI].o;
		delete pJson[pI].v;
		delete pJson[pI].time;
	} else {
		pJson[pI] = {"n":pN, "win":"Please refresh the page to see this newly saved command."};
		if (obj.win) pJson[pI].win = obj.win;
		if (obj.ql)  pJson[pI].ql = obj.ql;
	}
	populatePresets();
	resetPUtil();
	setTimeout(()=>{pmtLast=0; loadPresets();}, 750); // force reloading of presets
}

function testPl(i,bt) {
	if (bt.dataset.test == 1) {
		bt.dataset.test = 0;
		bt.innerHTML = "<i class='icons btn-icon'>&#xe139;</i>Test";
		stopPl();
		return;
	}
	bt.dataset.test = 1;
	bt.innerHTML = "<i class='icons btn-icon'>&#xe38f;</i>Stop";
	var obj = {};
	obj.playlist = plJson[i];
	obj.on = true;
	requestJson(obj);
}

function stopPl() {
	requestJson({playlist:{}})
}

function delP(i) {
	var bt = gId(`p${i}del`);
	if (bt.dataset.cnf == 1) {
		var obj = {"pdel": i};
		requestJson(obj);
		delete pJson[i];
		populatePresets();
		gId('putil').classList.add('staybot');
	} else {
		bt.style.color = "var(--c-r)";
		bt.innerHTML = "<i class='icons btn-icon'>&#xe037;</i>Delete!";
		bt.dataset.cnf = 1;
	}
}

function selectSlot(b)
{
	csel = b;
	var cd = gId('csl').children;
	for (let i of cd) i.classList.remove('sl');
	cd[b].classList.add('sl');
	setPicker(rgbStr(cd[b].dataset));
	// force slider update on initial load (picker "color:change" not fired if black)
	if (cpick.color.value == 0) updatePSliders();
	gId('sliderW').value = parseInt(cd[b].dataset.w);
	updateTrail(gId('sliderW'));
	redrawPalPrev();
}

// set the color from a hex string. Used by quick color selectors
var lasth = 0;
function pC(col)
{
	if (col == "rnd") {
		col = {h: 0, s: 0, v: 100};
		col.s = Math.floor((Math.random() * 50) + 50);
		do {
			col.h = Math.floor(Math.random() * 360);
		} while (Math.abs(col.h - lasth) < 50);
		lasth = col.h;
	}
	setPicker(col);
	setColor(0);
}

function updatePSliders() {
	// update RGB sliders
	var col = cpick.color.rgb;
	gId('sliderR').value = col.r;
	gId('sliderG').value = col.g;
	gId('sliderB').value = col.b;

	// update hex field
	var str = cpick.color.hexString.substring(1);
	var w = parseInt(gId("csl").children[csel].dataset.w);
	if (w > 0) str += w.toString(16);
	gId('hexc').value = str;
	gId('hexcnf').style.backgroundColor = "var(--c-3)";

	// update HSV sliders
	var c;
	let h = cpick.color.hue;
	let s = cpick.color.saturation;
	let v = cpick.color.value;

	gId("sliderH").value = h;
	gId("sliderS").value = s;
	gId('sliderV').value = v;

	c = iro.Color.hsvToRgb({"h":h,"s":100,"v":100});
	gId("sliderS").nextElementSibling.style.backgroundImage = 'linear-gradient(90deg, #aaa -15%, rgb('+c.r+','+c.g+','+c.b+'))';

	c = iro.Color.hsvToRgb({"h":h,"s":s,"v":100});
	gId('sliderV').nextElementSibling.style.backgroundImage = 'linear-gradient(90deg, #000 -15%, rgb('+c.r+','+c.g+','+c.b+'))';

	// update Kelvin slider
	gId('sliderK').value = cpick.color.kelvin;
}

function hexEnter()
{
	if(event.keyCode == 13) fromHex();
}

function segEnter(s) {
	if(event.keyCode == 13) setSeg(s);
}

function fromHex()
{
	var str = gId('hexc').value;
	let w = parseInt(str.substring(6), 16);
	try {
		setPicker("#" + str.substring(0,6));
	} catch (e) {
		setPicker("#ffaa00");
	}
	gId("csl").children[csel].dataset.w = isNaN(w) ? 0 : w;
	setColor(2);
}

function setPicker(rgb) {
	var c = new iro.Color(rgb);
	if (c.value > 0) cpick.color.set(c);
	else cpick.color.setChannel('hsv', 'v', 0);
	updateTrail(gId('sliderR'));
	updateTrail(gId('sliderG'));
	updateTrail(gId('sliderB'));
}

function fromH()
{
	cpick.color.setChannel('hsv', 'h', gId('sliderH').value);
}

function fromS()
{
	cpick.color.setChannel('hsv', 's', gId('sliderS').value);
}

function fromV()
{
	cpick.color.setChannel('hsv', 'v', gId('sliderV').value);
}

function fromK()
{
	cpick.color.set({ kelvin: gId('sliderK').value });
}

function fromRgb()
{
	var r = gId('sliderR').value;
	var g = gId('sliderG').value;
	var b = gId('sliderB').value;
	setPicker(`rgb(${r},${g},${b})`);
	let cd = gId('csl').children; // color slots
	cd[csel].dataset.r = r;
	cd[csel].dataset.g = g;
	cd[csel].dataset.b = b;
	setCSL(cd[csel]);
}

function fromW()
{
	let w = gId('sliderW');
	let cd = gId('csl').children; // color slots
	cd[csel].dataset.w = w.value;
	setCSL(cd[csel]);
	updateTrail(w);
}

// sr 0: from RGB sliders, 1: from picker, 2: from hex
function setColor(sr)
{
	var cd = gId('csl').children; // color slots
	let cdd = cd[csel].dataset;
	let w = 0, r,g,b;
	if (sr == 1 && isRgbBlack(cdd)) cpick.color.setChannel('hsv', 'v', 100);
	if (sr != 2 && hasWhite) w = parseInt(gId('sliderW').value);
	var col = cpick.color.rgb;
	cdd.r = r = hasRGB ? col.r : w;
	cdd.g = g = hasRGB ? col.g : w;
	cdd.b = b = hasRGB ? col.b : w;
	cdd.w = w;
	setCSL(cd[csel]);
	var obj = {"seg": {"col": [[],[],[],[],[]]}};
	obj.seg.col[csel] = [r, g, b, w];
	requestJson(obj);
}


function setRGBBri(rgb_brightness)
{
	var obj = {"seg": {"rgbbri": parseInt(rgb_brightness)}};
	requestJson(obj);
}


function setCCTBri(cct_brightness)
{
	var obj = {"seg": {"cctbri": parseInt(cct_brightness)}};
	requestJson(obj);
}

function setPaletteLiveIX(v)
{
	var obj = {"seg": {"palix": parseInt(v)}};
	requestJson(obj);
}

function setBalance(b)
{
	var obj = {"seg": {"cct": parseInt(b)}};
	requestJson(obj);
}


function rmtTgl(ip,i) {
	event.preventDefault();
	event.stopPropagation();
	fetch(`http://${ip}/win&T=2`, {
		method: 'get'
	})
	.then((r)=>{
		return r.text();
	})
	.then((t)=>{
		let c = (new window.DOMParser()).parseFromString(t, "text/xml");
		// perhaps just i.classList.toggle("off"); would be enough
		if (c.getElementsByTagName('ac')[0].textContent === "0") {
			i.classList.add("off");
		} else {
			i.classList.remove("off");
		}
	});
}

// var hc = 0;
// setInterval(()=>{
// 	if (!isInfo) return;
// 	hc+=18;
// 	if (hc>300) hc=0;
// 	if (hc>200)hc=306;
// 	if (hc==144) hc+=36;
// 	if (hc==108) hc+=18;
// 	gId('heart').style.color = `hsl(${hc}, 100%, 50%)`;
// }, 910);

function openGH() { window.open("https://github.com/sparkplug23/PulSar"); }

var cnfr = false;
function cnfReset()
{
	if (!cnfr) {
		var bt = gId('resetbtn');
		bt.style.color = "var(--c-r)";
		bt.innerHTML = "Confirm Reboot";
		cnfr = true; return;
	}
	window.location.href = getURL("/reboot");
}

var cnfrS = false;
function rSegs()
{
	var bt = gId('rsbtn');
	if (!cnfrS) {
		bt.style.color = "var(--c-r)";
		bt.innerHTML = "Confirm reset";
		cnfrS = true; return;
	}
	cnfrS = false;
	bt.style.color = "var(--c-f)";
	bt.innerHTML = "Reset segments";
	var obj = {"seg":[{"start":0,"stop":ledCount,"sel":true}]};
	if (isM) {
		obj.seg[0].stop = mw;
		obj.seg[0].startX = 0;
		obj.seg[0].stopY = mh;
	}
	for (let i=1; i<=lSeg; i++) obj.seg.push({"stop":0});
	requestJson(obj);
}

function loadPalettesData(callback = null)
{
	if (palettesData) return;
	const lsKey = "wledPalx";
	var lsPalData = localStorage.getItem(lsKey);
	if (lsPalData) {
		try {
			var d = JSON.parse(lsPalData);
			if (d && d.vid == d.vid) {
				palettesData = d.p;
				palettesStyle = d.s;
				if (callback) callback();
				return;
			}
		} catch (e) {}
	}

	palettesData = {};
	palettesStyle = {};
	getPalettesData(0, (success)=>{
		if (success !== false) {
			try {
				localStorage.setItem(lsKey, JSON.stringify({p: palettesData, s: palettesStyle, vid: lastinfo.vid}));
			} catch (e) { console.warn("Palette cache:", e); }
			redrawPalPrev();
		} else {
			palettesData = null;
			palettesStyle = {};
		}
		if (callback) setTimeout(callback, 99);
	});

}

// --- Palettes fetch status (under the "Color palette" label) ---
let _palFetchMax = 0;

function ensurePalFetchBar() {
  const hdr = gId('pall');                 // <p class="labels hd" id="pal1">Color palette</p>
  if (!hdr) return null;
  let bar = gId('palFetchBar');
  if (!bar) {
    bar = document.createElement('div');
    bar.id = 'palFetchBar';
    bar.className = 'lbl-l palfetch';
    bar.style.cssText = 'margin:6px 8px -2px; opacity:.8;';
    hdr.insertAdjacentElement('afterend', bar);
  }
  return bar;
}

function palFetchStatus(text) {
  const bar = ensurePalFetchBar();
  if (!bar) return;
  bar.textContent = text || '';
  bar.style.display = text ? '' : 'none';
}


// function getPalettesData(page, callback)
// {
// 	console.log("DB:Loading palettes data, page " + page);
// 	fetch(getURL(`/json/palx?page=${page}`), {
// 		method: 'get'
// 	})
// 	.then(res => {
// 		if (!res.ok) showErrorToast("getPalettesData")
// 		return res.json();
// 	})
// 	.then(json => {
// 		retry = false;
// 		palettesData = Object.assign({}, palettesData, json.p);
// 		palettesStyle = Object.assign({}, palettesStyle, json.s);
// 		if (page < json.m) setTimeout(()=>{ getPalettesData(page + 1, callback); }, 75);
// 		else callback();
// 	})
// 	.catch((error)=>{
// 		if (!retry) {
// 			retry = true;
// 			setTimeout(()=>{getPalettesData(page,callback);}, 500); // retry
// 		}
// 		showToast(error, true);
// 	});
// }
// New firmware returns a single NDJSON stream: total, one record per palette, done.
// Convert to the existing renderer/cache schema so legacy firmware remains compatible.
async function readDetachedPalettes(response) {
  const data = {}, styles = {};
  const decoder = new TextDecoder();
  let pending = "", total = null, count = 0, done = false;

  function accept(line) {
    if (!line.trim()) return;
    const record = JSON.parse(line);
    if (done) throw new Error("Unexpected palette data after completion");
    if (total === null) {
      if (!Number.isInteger(record.total) || record.total < 0) throw new Error("Missing palette stream total");
      total = record.total;
    } else if (record.done === true) {
      if (record.count !== total || count !== total) throw new Error("Incomplete palette stream");
      done = true;
    } else {
      if (!Number.isInteger(record.id) || record.id < 0 || record.id >= total ||
          Object.prototype.hasOwnProperty.call(data, record.id) ||
          !Array.isArray(record.c) || !["B", "L"].includes(record.bg)) {
        throw new Error("Invalid palette stream record");
      }
      data[record.id] = record.c;
      styles[record.id] = {bg: record.bg};
      ++count;
    }
  }

  function consume(text) {
    pending += text;
    let newline;
    while ((newline = pending.indexOf("\n")) >= 0) {
      accept(pending.slice(0, newline));
      pending = pending.slice(newline + 1);
    }
    if (total !== null) palFetchStatus(`Fetching palettes ${count}/${total}`);
  }

  if (response.body && response.body.getReader) {
    const reader = response.body.getReader();
    try {
      for (;;) {
        const part = await reader.read();
        if (part.done) break;
        consume(decoder.decode(part.value, {stream: true}));
      }
      consume(decoder.decode());
    } catch (error) {
      await reader.cancel().catch(()=>{});
      throw error;
    } finally {
      reader.releaseLock();
    }
  } else {
    consume(await response.text());
  }

  if (pending.trim()) accept(pending);
  if (!done) throw new Error("Palette stream ended without completion marker");
  palettesData = data;
  palettesStyle = styles;
}

function getPalettesData(page, callback, attempt = 0)
{
  if (page === 0 && attempt === 0) { _palFetchMax = 0; palFetchStatus('Fetching palettes…'); }

  // Disabled feature / ESP8266 ignores stream=1 and returns the original paged JSON.
  const stream = page === 0 ? "&stream=1" : "";
  fetch(getURL(`/json/palx?page=${page}${stream}`), { method: 'get' })
  .then(async res => {
    if (!res.ok) throw new Error("getPalettesData HTTP " + res.status);
    if ((res.headers.get("Content-Type") || "").includes("application/x-ndjson")) {
      await readDetachedPalettes(res);
      return null;
    }
    return res.json();
  })
  .then(json => {
    if (json === null) {
      palFetchStatus('');
      callback(true);
      return;
    }

    if (!_palFetchMax) _palFetchMax = json.m || page;
    palFetchStatus(`Fetching palettes ${Math.min(page+1,_palFetchMax)}/${_palFetchMax}`);
    palettesData  = Object.assign({}, palettesData,  json.p);
    palettesStyle = Object.assign({}, palettesStyle, json.s);

    if (page < json.m) {
      setTimeout(()=>{ getPalettesData(page + 1, callback); }, 75);
    } else {
      palFetchStatus('');
      callback(true);
    }
  })
  .catch(error => {
    if (attempt < 1) {
      palFetchStatus('Fetching palettes… retrying');
      setTimeout(()=>{ getPalettesData(page, callback, attempt + 1); }, 500);
    } else {
      palFetchStatus('Palette previews unavailable');
      showToast(error, true);
      callback(false);
    }
  });
}



/*
function hideModes(txt)
{
	for (let e of (gId('fxlist').querySelectorAll('.lstI')||[])) {
		let iT = e.querySelector('.lstIname').innerText;
		let f = false;
		if (txt==="2D") f = iT.indexOf("\u25A6") >= 0 && iT.indexOf("\u22EE") < 0; // 2D && !1D
		else f = iT.indexOf(txt) >= 0;
		if (f) e.classList.add('hide'); //else e.classList.remove('hide');
	}
}
*/

// function search(field, listId = null) {
// 	field.nextElementSibling.style.display = (field.value !== '') ? 'block' : 'none';
// 	if (!listId) return;

// 	const search = field.value !== '';

// 	// restore default preset sorting if no search term is entered
// 	if (!search) {
// 		if (listId === 'pcont') { populatePresets(); return; }
// 		if (listId === 'pallist') {
// 			let id = parseInt(d.querySelector('#pallist input[name="palette"]:checked').value); // preserve selected palette
// 			populatePalettes();
// 			updateSelectedPalette(id);
// 			return;
// 		}
// 	}

// 	// clear filter if searching in fxlist
// 	if (listId === 'fxlist' && search) {
// 		gId("filters").querySelectorAll("input[type=checkbox]").forEach((e) => { e.checked = false; });
// 	}

// 	// do not search if filter is active
// 	if (gId("filters").querySelectorAll("input[type=checkbox]:checked").length) return;

// 	// filter list items but leave (Default & Solid) always visible
// 	const listItems = gId(listId).querySelectorAll('.lstI');
// 	listItems.forEach((listItem, i) => {
// 		if (listId !== 'pcont' && i === 0) return;
// 		const listItemName = listItem.querySelector('.lstIname').innerText.toUpperCase();
// 		const searchIndex = listItemName.indexOf(field.value.toUpperCase());
// 		if (searchIndex < 0) {
// 			listItem.dataset.searchIndex = Number.MAX_SAFE_INTEGER;
// 		} else {
// 			listItem.dataset.searchIndex = searchIndex;
// 		}
// 		listItem.style.display = (searchIndex < 0) && !listItem.classList.contains("selected") ? 'none' : '';
// 	});

// 	// sort list items by search index and name
// 	const sortedListItems = Array.from(listItems).sort((a, b) => {
// 		const aSearchIndex = parseInt(a.dataset.searchIndex);
// 		const bSearchIndex = parseInt(b.dataset.searchIndex);

// 		if (aSearchIndex !== bSearchIndex) {
// 			return aSearchIndex - bSearchIndex;
// 		}

// 		const aName = a.querySelector('.lstIname').innerText.toUpperCase();
// 		const bName = b.querySelector('.lstIname').innerText.toUpperCase();

// 		return aName.localeCompare(bName);
// 	});
// 	sortedListItems.forEach(item => {
// 		gId(listId).append(item);
// 	});

// 	// scroll to first search result
// 	const firstVisibleItem = sortedListItems.find(item => item.style.display !== 'none' && !item.classList.contains('sticky') && !item.classList.contains('selected'));
// 	if (firstVisibleItem && search) {
// 		firstVisibleItem.scrollIntoView({ behavior: "instant", block: "center" });
// 	}
// }

/**
 * Modified to remeber the order of the list items and restore it when the search field is cleared.
 */
function search(field, listId = null) {
	field.nextElementSibling.style.display = (field.value !== '') ? 'block' : 'none';
	if (!listId) return;

	const search = field.value !== '';
	const listElement = gId(listId);
	const listItems = listElement.querySelectorAll('.lstI');

	// Save original order if it doesn't already exist
	if (!listElement.dataset.originalOrder) {
		listElement.dataset.originalOrder = JSON.stringify(
			Array.from(listItems).map(item => item.outerHTML)
		);
	}

	// Restore original order if no search term is entered
	if (!search) {
		const originalOrder = JSON.parse(listElement.dataset.originalOrder);
		listElement.innerHTML = originalOrder.join(''); // Restore original order
		listElement.dataset.originalOrder = ''; // Clear original order cache
		return;
	}

	// Clear filter if searching in fxlist
	if (listId === 'fxlist' && search) {
		gId("filters").querySelectorAll("input[type=checkbox]").forEach((e) => { e.checked = false; });
	}

	// Do not search if filter is active
	if (gId("filters").querySelectorAll("input[type=checkbox]:checked").length) return;

	// Filter list items but leave (Default & Solid) always visible
	listItems.forEach((listItem, i) => {
		if (listId !== 'pcont' && i === 0) return;
		const listItemName = listItem.querySelector('.lstIname').innerText.toUpperCase();
		const searchIndex = listItemName.indexOf(field.value.toUpperCase());
		if (searchIndex < 0) {
			listItem.dataset.searchIndex = Number.MAX_SAFE_INTEGER;
		} else {
			listItem.dataset.searchIndex = searchIndex;
		}
		listItem.style.display = (searchIndex < 0) && !listItem.classList.contains("selected") ? 'none' : '';
	});

	// Sort list items by search index and name
	const sortedListItems = Array.from(listItems).sort((a, b) => {
		const aSearchIndex = parseInt(a.dataset.searchIndex);
		const bSearchIndex = parseInt(b.dataset.searchIndex);

		if (aSearchIndex !== bSearchIndex) {
			return aSearchIndex - bSearchIndex;
		}

		const aName = a.querySelector('.lstIname').innerText.toUpperCase();
		const bName = b.querySelector('.lstIname').innerText.toUpperCase();

		return aName.localeCompare(bName);
	});

	sortedListItems.forEach(item => {
		listElement.append(item);
	});

	// Scroll to first search result
	const firstVisibleItem = sortedListItems.find(item => item.style.display !== 'none' && !item.classList.contains('sticky') && !item.classList.contains('selected'));
	if (firstVisibleItem && search) {
		firstVisibleItem.scrollIntoView({ behavior: "instant", block: "center" });
	}
}



function clean(clearButton) {
	clearButton.style.display = 'none';
	const inputField = clearButton.previousElementSibling;
	inputField.value = '';
	search(inputField, clearButton.parentElement.nextElementSibling.id);
}

function initFilters() {
	gId("filters").querySelectorAll("input[type=checkbox]").forEach((e) => { e.checked = false; });
}

function filterFocus(e) {
	const f = gId("filters");
	const c = !!f.querySelectorAll("input[type=checkbox]:checked").length;
	const h = f.offsetHeight;
	const sti = parseInt(getComputedStyle(d.documentElement).getPropertyValue('--sti'));
	if (e.type === "focus") {
		// compute sticky top (with delay for transition)
		if (!h) setTimeout(() => {
			sCol('--sti', (sti+f.offsetHeight) + "px"); // has an unpleasant consequence on palette offset
		}, 255);
		f.classList.remove('fade');	// immediately show (still has transition)
	}
	if (e.type === "blur") {
		setTimeout(() => {
			if (e.target === document.activeElement && document.hasFocus()) return;
			// do not hide if filter is active
			if (!c) {
				// compute sticky top
				sCol('--sti', (sti-h) + "px"); // has an unpleasant consequence on palette offset
				f.classList.add('fade');
			}
		}, 255);	// wait with hiding
	}
}

function filterFx() {
	const inputField = gId('fxFind').children[0];
	inputField.value = '';
	inputField.focus();
	clean(inputField.nextElementSibling);
	gId("fxlist").querySelectorAll('.lstI').forEach((listItem, i) => {
		const listItemName = listItem.querySelector('.lstIname').innerText;
		let hide = false;
		gId("filters").querySelectorAll("input[type=checkbox]").forEach((e) => { if (e.checked && !listItemName.includes(e.dataset.flt)) hide = i > 0 /*true*/; });
		listItem.style.display = hide && !listItem.classList.contains("selected") ? 'none' : '';
	});
}

function preventBlur(e) {
	if (e.target === gId("fxFind").children[0] || e.target === gId("filters")) return;
	e.preventDefault();
}
// make sure "dur" and "transition" are arrays with at least the length of "ps"
function formatArr(pl) {
	var l = pl.ps.length;
	if (!Array.isArray(pl.dur)) {
		var v = pl.dur;
		if (isNaN(v)) v = 100;
		pl.dur = [v];
	}
	var l2 = pl.dur.length;
	if (l2 < l)
	{
		for (var i = 0; i < l - l2; i++)
			pl.dur.push(pl.dur[l2-1]);
	}

	if (!Array.isArray(pl.transition)) {
		var v = pl.transition;
		if (isNaN(v)) v = tr;
		pl.transition = [v];
	}
	var l2 = pl.transition.length;
	if (l2 < l)
	{
		for (var i = 0; i < l - l2; i++)
			pl.transition.push(pl.transition[l2-1]);
	}
}

function expand(i)
{
	var seg = i<100 ? gId('seg' +i) : gId(`p${i-100}o`);
	let ps = gId("pcont").children; // preset wrapper
	if (i>100) for (let p of ps) { p.classList.remove('selected'); if (p!==seg) p.classList.remove('expanded'); } // collapse all other presets & remove selected

	seg.classList.toggle('expanded');

	// presets
	if (i >= 100) {
		var p = i-100;
		if (seg.classList.contains('expanded')) {
			if (isPlaylist(p)) {
				plJson[p] = pJson[p].playlist;
				// make sure all keys are present in plJson[p]
				formatArr(plJson[p]);
				if (isNaN(plJson[p].repeat)) plJson[p].repeat = 0;
				if (!plJson[p].r) plJson[p].r = false;
				if (isNaN(plJson[p].end)) plJson[p].end = 0;
				gId('seg' +i).innerHTML = makeP(p,true);
				refreshPlE(p);
			} else {
				gId('seg' +i).innerHTML = makeP(p);
			}
			var papi = papiVal(p);
			gId(`p${p}api`).value = papi;
			if (papi.indexOf("Please") == 0) gId(`p${p}cstgl`).checked = false;
			tglCs(p);
			gId('putil').classList.remove('staybot');
		} else {
			updatePA();
			gId('seg' +i).innerHTML = "";
			gId('putil').classList.add('staybot');
		}
	}

	seg.scrollIntoView({
		behavior: 'smooth',
		block: 'center'
	});
}

function unfocusSliders()
{
	gId("sliderBri").blur();
	gId("sliderSpeed").blur();
	gId("sliderIntensity").blur();
}

// sliding UI
const _C = d.querySelector('.container'), N = 4; // Overview Added as 5th UI tab
// const _C = d.querySelector('.container'), N = 5; // Overview Added as 5th UI tab

let iSlide = 0, x0 = null, scrollS = 0, locked = false;

function unify(e) {	return e.changedTouches ? e.changedTouches[0] : e; }

function hasIroClass(classList)
{
	for (var i = 0; i < classList.length; i++) {
		var element = classList[i];
		if (element.startsWith('Iro')) return true;
	}
	return false;
}
//required by rangetouch.js
function lock(e)
{
	if (pcMode || simplifiedUI) return;
	var l = e.target.classList;
	var pl = e.target.parentElement.classList;

	if (l.contains('noslide') || hasIroClass(l) || hasIroClass(pl)) return;

	x0 = unify(e).clientX;
	scrollS = gEBCN("tabcontent")[iSlide].scrollTop;

	_C.classList.toggle('smooth', !(locked = true));
}
//required by rangetouch.js
function move(e)
{
	if(!locked || pcMode || simplifiedUI) return;
	var clientX = unify(e).clientX;
	var dx = clientX - x0;
	var s = Math.sign(dx);
	var f = +(s*dx/wW).toFixed(2);

	if((clientX != 0) &&
		(iSlide > 0 || s < 0) && (iSlide < N - 1 || s > 0) &&
		f > 0.12 &&
		gEBCN("tabcontent")[iSlide].scrollTop == scrollS)
	{
		_C.style.setProperty('--i', iSlide -= s);
		f = 1 - f;
		updateTablinks(iSlide);
	}
	_C.style.setProperty('--f', f);
	_C.classList.toggle('smooth', !(locked = false));
	x0 = null;
}

function size()
{
	wW = window.innerWidth;
	var h = gId('top').clientHeight;
	sCol('--th', h + "px");
	sCol('--bh', gId('bot').clientHeight + "px");
	if (isLv) h -= 4;
	sCol('--tp', h + "px");
	togglePcMode();
	lastw = wW;
}

function togglePcMode(fromB = false)
{
	if (fromB) {
		pcModeA = !pcModeA;
		localStorage.setItem('pcm', pcModeA);
	}
	pcMode = (wW >= 1024) && pcModeA;
	if (cpick) cpick.resize(pcMode && wW>1023 && wW<1250 ? 230 : 260);
	if (!fromB && ((wW < 1024 && lastw < 1024) || (wW >= 1024 && lastw >= 1024))) return;
	if (pcMode) openTab(0, true);
	gId('buttonPcm').className = pcMode ? "active":"";
	gId('bot').style.height = (pcMode && !cfg.comp.pcmbot) ? "0":"auto";
	sCol('--bh', gId('bot').clientHeight + "px");
	_C.style.width = (pcMode || simplifiedUI) ? '100%':'400%';
}


function mergeDeep(target, ...sources)
{
	if (!sources.length) return target;
	const source = sources.shift();

	if (isObj(target) && isObj(source)) {
		for (const key in source) {
			if (isObj(source[key])) {
				if (!target[key]) Object.assign(target, { [key]: {} });
				mergeDeep(target[key], source[key]);
			} else {
				Object.assign(target, { [key]: source[key] });
			}
		}
	}
	return mergeDeep(target, ...sources);
}

// Global flag: when true, selecting from #pallist will send the "secondary palette" variable instead of the main one
window.useSecondaryPalette = false;

function initSecPalToggle() {
  const btn = document.getElementById('secPalToggle');
  if (!btn) return;

  const saved = localStorage.getItem('useSecondaryPalette');
  const active = (saved === 'true');
  btn.setAttribute('aria-pressed', String(active));
  btn.classList.toggle('active', active);

  btn.addEventListener('click', () => {
    const nowActive = !(btn.getAttribute('aria-pressed') === 'true');
    btn.setAttribute('aria-pressed', String(nowActive));
    btn.classList.toggle('active', nowActive);
    localStorage.setItem('useSecondaryPalette', String(nowActive));

    // show the correct “selected” pill immediately
    updateSelectedPalette(getActivePaletteIdForUI());
  }, { passive: true });
}




function tooltip(cont=null)
{
	d.querySelectorAll((cont?cont+" ":"")+"[title]").forEach((element)=>{
		element.addEventListener("mouseover", ()=>{
			// save title
			element.setAttribute("data-title", element.getAttribute("title"));
			const tooltip = d.createElement("span");
			tooltip.className = "tooltip";
			tooltip.textContent = element.getAttribute("title");

			// prevent default title popup
			element.removeAttribute("title");

			let { top, left, width } = element.getBoundingClientRect();

			d.body.appendChild(tooltip);

			const { offsetHeight, offsetWidth } = tooltip;

			const offset = element.classList.contains("sliderwrap") ? 4 : 10;
			top -= offsetHeight + offset;
			left += (width - offsetWidth) / 2;

			tooltip.style.top = top + "px";
			tooltip.style.left = left + "px";
			tooltip.classList.add("visible");
		});

		element.addEventListener("mouseout", ()=>{
			d.querySelectorAll('.tooltip').forEach((tooltip)=>{
				tooltip.classList.remove("visible");
				d.body.removeChild(tooltip);
			});
			// restore title
			element.setAttribute("title", element.getAttribute("data-title"));
		});
	});
};

// Transforms the default UI into the simple UI
function simplifyUI() {
	// Create dropdown dialog
	function createDropdown(id, buttonText, dialogElements = null) {
		// Create dropdown dialog
		const dialog = document.createElement("dialog");
		// Move every dialogElement to the dropdown dialog or if none are given, move all children of the element with the given id
		if (dialogElements) {
			dialogElements.forEach((e) => {
				dialog.appendChild(e);
			});
		} else {
			while (gId(id).firstChild) {
				dialog.appendChild(gId(id).firstChild);
			}
		}

		// Create button for the dropdown
		const btn = document.createElement("button");
		btn.id = id + "btn";
		btn.classList.add("btn");
		btn.innerText = buttonText;
		function toggleDialog(e) {
			if (e.target != btn && e.target != dialog) return;
			if (dialog.open) {
				dialog.close();
				return;
			}
			// Prevent autofocus on dialog open
			dialog.inert = true;
			dialog.showModal();
			dialog.inert = false;
			clean(dialog.firstElementChild.children[1]);
			dialog.scrollTop = 0;
		};
		btn.addEventListener("click", toggleDialog);
		dialog.addEventListener("click", toggleDialog);

		// Add the dialog and button to the element with the given id
		gId(id).append(btn);
		gId(id).append(dialog);
	}

	// Check if the UI was already simplified
	if (gId("Colors").classList.contains("simplified")) return;

	// Disable PC Mode as it does not exist in simple UI
	if (pcMode) togglePcMode(true);
	_C.style.width = '100%'
	_C.style.setProperty('--n', 1);

	gId("Colors").classList.add("simplified");
	// Put effects below palett list
	gId("Colors").append(gId("fx"));
	gId("Colors").append(gId("sliders"));
	// Put segments before palette list
	gId("Colors").insertBefore(gId("segcont"), gId("pall"));
	// Put preset quick load before palette list and segemts
	gId("Colors").insertBefore(gId("pql"), gId("pall"));

	// Create dropdown for palette list
	createDropdown("palw", "Change palette");
	createDropdown("fx", "Change effect", [gId("fxFind"), gId("fxlist")]);

	// Hide palette label
	gId("pall").style.display = "none";
	gId("Colors").insertBefore(document.createElement("br"), gId("pall"));
	// Hide effect label
	gId("modeLabel").style.display = "none";

	// Hide buttons in top bar
	
	// gId("buttonSync").style.display = "none";
	gId("buttonSr").style.display = "none";
	gId("buttonPcm").style.display = "none";

	// Hide bottom bar 
	gId("bot").style.display = "none";
	document.documentElement.style.setProperty('--bh', '0px');

	// Hide other tabs
	gId("Effects").style.display = "none";
	gId("Segments").style.display = "none";
	gId("Presets").style.display = "none";

	// Hide filter options
	gId("filters").style.display = "none";

	// Hide buttons for pixel art and custom palettes (add / delete)
	gId("btns").style.display = "none";
}

size();
_C.style.setProperty('--n', N);

window.addEventListener('resize', size, true);
window.addEventListener('hashchange', handleLocationHash);

_C.addEventListener('mousedown', lock, false);
_C.addEventListener('touchstart', lock, false);

_C.addEventListener('mouseout', move, false);
_C.addEventListener('mouseup', move, false);
_C.addEventListener('touchend', move, false);
