#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <ESPmDNS.h>

// SESAME_FARIS — V12 drawing repair
// Dashboard prototype: eight servo controls, movement frames, RGB expansion planner and face pixel editor.
// Servo outputs remain disabled; do not connect servos during this test.
// NO SERVO PWM IS GENERATED. Keep servos disconnected for this stage.

const char* AP_NAME = "SESAME-FARIS";
const char* DEFAULT_PASSWORD = "12345678";

WebServer server(80);
Preferences prefs;

const char* JOINTS[8] = {"R1","R2","L1","L2","R4","R3","L3","L4"};
const char* CHANNELS[8] = {"S0","S1","S2","S3","S4","S5","S6","S7"};
int angles[8] = {90,90,90,90,90,90,90,90};
int gpioPins[8] = {-1,-1,-1,-1,-1,-1,-1,-1};



const char IMAGE_B64[] PROGMEM =
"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";

const char PAGE[] PROGMEM = R"SESAME(
<!doctype html><html lang="en"><head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>SESAME FARIS</title>
<style>
:root{--bg:#111512;--panel:#1a211c;--panel2:#232c25;--line:#37443a;--txt:#f2f4ee;--muted:#aab7ac;--accent:#a8c7ad;--accent2:#d5b995;--red:#ff8585}
*{box-sizing:border-box}body{margin:0;background:radial-gradient(ellipse at 15% 0%,#293525 0,transparent 42%),var(--bg);color:var(--txt);font:14px Inter,system-ui,Arial}
.app{max-width:1450px;margin:auto;padding:22px}.top{display:flex;align-items:center;justify-content:space-between;gap:15px;margin-bottom:22px;flex-wrap:wrap}
.brand{display:flex;align-items:center;gap:12px}.face{width:45px;height:45px;border:2px solid var(--accent);border-radius:14px;display:grid;place-items:center;color:var(--accent);font-size:25px;background:#26332a}
h1{font-size:20px;letter-spacing:1.5px;margin:0}.sub{color:var(--muted);font-size:11px;margin-top:4px}
.online{display:flex;gap:9px;align-items:center;border:1px solid #52623d;background:#26332a;color:var(--accent);border-radius:30px;padding:10px 13px;font-size:12px}
.dot{width:8px;height:8px;border-radius:50%;background:var(--accent);box-shadow:0 0 12px var(--accent)}.dot.off{background:var(--red);box-shadow:0 0 10px var(--red)}
.layout{display:grid;grid-template-columns:205px minmax(0,1fr);gap:18px}.side,.panel,.stat{background:linear-gradient(145deg,#1d241d,#171c17);border:1px solid var(--line);border-radius:17px;box-shadow:0 12px 35px #0005}
.side{padding:11px;height:max-content;position:sticky;top:12px}.nav{width:100%;padding:13px;border:0;border-radius:11px;background:transparent;color:var(--muted);text-align:left;margin:3px 0;cursor:pointer}.nav.active,.nav:hover{background:#2c3728;color:var(--txt)}.nav.active{box-shadow:inset 3px 0 var(--accent)}
main{min-width:0}.page{display:none}.page.active{display:block;animation:in .2s ease}@keyframes in{from{opacity:.3;transform:translateY(5px)}to{opacity:1;transform:none}}
.heading{margin:2px 0 16px}.heading h2{font-size:24px;margin:0 0 6px}.heading p{margin:0;color:var(--muted);line-height:1.5}
.stats{display:grid;grid-template-columns:repeat(3,1fr);gap:12px;margin-bottom:15px}.stat{padding:15px}.stat small{color:var(--muted);font-size:10px;letter-spacing:1px}.stat strong{display:block;font-size:22px;margin-top:8px}
.panel{padding:17px;margin-bottom:15px}.pt{display:flex;justify-content:space-between;align-items:center;gap:10px;margin-bottom:14px}.pt h3{font-size:15px;margin:0}.pill{border-radius:30px;background:#303b25;color:var(--accent);font-size:10px;padding:6px 9px}
.diagram-wrap{background:#050605;border:1px solid #41483e;border-radius:13px;padding:8px;position:relative;overflow:hidden}.diagram{width:100%;display:block;height:auto;user-select:none}
.hotspot{position:absolute;transform:translate(-50%,-50%);border:1px solid #fff8;border-radius:8px;background:#161b14eF;color:#fff;padding:5px 8px;font-weight:800;font-size:12px;cursor:pointer;min-width:43px;box-shadow:0 2px 10px #0009}
.hotspot.active{background:var(--accent);color:#11180b;border:2px solid white;box-shadow:0 0 0 4px #c6ef6540}
.h0{left:63%;top:25%}.h1{left:63%;top:80%}.h2{left:37%;top:25%}.h3{left:37%;top:80%}.h4{left:79%;top:94%}.h5{left:79%;top:22%}.h6{left:21%;top:22%}.h7{left:21%;top:94%}
.controls{display:grid;grid-template-columns:1fr 1fr;gap:14px}.anglebox{background:#121710;border:1px solid var(--line);border-radius:13px;padding:15px}.big{font-size:38px;font-weight:800;color:var(--accent);margin:6px 0}.choices{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}.choice,.btn{border:1px solid var(--line);background:#2a3327;color:var(--txt);padding:11px;border-radius:10px;cursor:pointer;font-weight:700}.choice.active,.btn.primary{background:var(--accent);color:#151b0d;border-color:var(--accent)}.btn.warn{background:#4b3025;color:#ffd4aa}.btn:disabled{opacity:.4;cursor:not-allowed}
.actions{display:flex;gap:8px;flex-wrap:wrap;margin-top:12px}.muted{color:var(--muted);font-size:12px;line-height:1.55}.step{display:grid;grid-template-columns:48px 1fr auto;align-items:center;gap:10px;border-bottom:1px solid var(--line);padding:11px 0}.step:last-child{border:0}.stepnum{width:34px;height:34px;display:grid;place-items:center;border-radius:10px;background:#303a28;color:var(--accent);font-weight:800}.step strong{font-size:13px}.step small{display:block;color:var(--muted);margin-top:3px}.mini{padding:7px 9px;border-radius:8px;border:1px solid var(--line);background:#283126;color:white;cursor:pointer}
input,select{background:#10160f;border:1px solid var(--line);border-radius:9px;padding:10px;color:var(--txt);width:100%}.field{margin:11px 0}.field label{display:block;color:var(--muted);font-size:11px;margin-bottom:6px}
.grid2{display:grid;grid-template-columns:1fr 1fr;gap:12px}.notice{padding:12px;border-radius:10px;background:#292e20;border:1px solid #505b38;color:#d9e7b8;font-size:12px;line-height:1.5}
@media(max-width:1024px){.layout{grid-template-columns:1fr}.side{position:static;display:flex;overflow:auto}.nav{white-space:nowrap;width:auto}.controls{grid-template-columns:1fr}}
@media(max-width:520px){.app{padding:12px}.stats{grid-template-columns:1fr 1fr}.stats .stat:last-child{grid-column:span 2}.panel{padding:12px}.hotspot{font-size:10px;padding:4px 5px;min-width:34px}}

.preset-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(145px,1fr));gap:10px}.preset-card{border:1px solid var(--line);border-radius:12px;padding:12px;background:var(--panel2)}.preset-card strong{display:block;margin-bottom:8px}.servo-editor{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px;margin:12px 0}.servo-row{background:var(--panel2);border:1px solid var(--line);border-radius:12px;padding:11px}.servo-row .rowhead{display:flex;justify-content:space-between;gap:8px;margin-bottom:6px}.servo-row input{width:100%;accent-color:var(--accent)}.filetypes{font-size:12px;margin:8px 0 0}.editor-panel{border-color:var(--accent)}@media(max-width:700px){.servo-editor{grid-template-columns:1fr}}.image-error{color:#ffaaaa;padding:18px;text-align:center}.diagram-wrap{display:flex;justify-content:center;align-items:center;min-height:300px;padding:14px;max-width:800px;width:100%;margin:0 auto}.diagram{width:100%;max-width:none;max-height:68vh;object-fit:contain}.angle-slider{width:100%;accent-color:var(--accent);margin-top:12px}.slider-labels{display:flex;justify-content:space-between;color:var(--muted);font-size:11px}.mini{white-space:nowrap}.mini.danger{background:#4b2927;color:#ffd5d1}.face-preview{margin-top:12px;min-height:130px;background:#070907;border:1px solid var(--line);border-radius:12px;display:flex;align-items:center;justify-content:center;padding:12px}.face-preview img,.face-preview video{max-width:100%;max-height:250px;object-fit:contain;image-rendering:pixelated}.face-preview audio{width:100%}#faceCanvas{width:min(100%,768px);height:auto;aspect-ratio:2/1;image-rendering:pixelated;border:1px solid var(--line);background:#000;touch-action:none;display:block;margin:12px auto;cursor:crosshair;user-select:none;-webkit-user-select:none}
:root.light{--bg:#edf0e8;--line:#d5ddcf;--txt:#20271d;--muted:#65715f;--accent:#557d22}
:root.light body{background:#edf0e8}:root.light .side,:root.light .panel,:root.light .stat{background:#fff;box-shadow:0 8px 25px #26351a12}:root.light .nav{color:#65715f}:root.light .nav.active,:root.light .nav:hover{background:#e8efdf;color:#20271d}:root.light .anglebox{background:#f4f7ef}:root.light input,:root.light select{background:#fff;color:#20271d}:root.light .btn,:root.light .mini{background:#edf2e7;color:#26321f;border-color:#cbd5c1}:root.light .btn.primary{background:#557d22;color:#fff}:root.light .notice{background:#f2f6e8;color:#44572f;border-color:#cbd8b8}

.diagram-wrap{position:relative;width:min(100%,900px);height:auto;margin:0 auto;overflow:hidden;border-radius:16px;background:#050605;border:1px solid var(--line);display:block}.diagram-top{position:relative;width:100%;line-height:0;background:#000}.diagram-wrap .diagram{width:100%;height:auto;object-fit:contain;display:block;image-rendering:auto;filter:contrast(1.12) brightness(1.08)}.diagram-guide-label{padding:10px 14px;color:var(--muted);font-size:11px;font-weight:800;letter-spacing:.12em;background:var(--panel2)}.diagram-guide{width:100%;height:auto;display:block;object-fit:contain;background:#000;image-rendering:auto;filter:contrast(1.12) brightness(1.08)}.diagram-top .hotspot{position:absolute}.diagram-degree{position:absolute;top:12px;left:12px;z-index:4;padding:9px 14px;border-radius:12px;background:rgba(12,20,18,.92);border:1px solid #9bb99f;color:#d8ead9;font-size:clamp(18px,3vw,28px);font-weight:800;box-shadow:0 6px 18px #0005}.channel-picker{display:grid;grid-template-columns:repeat(8,minmax(0,1fr));gap:8px;margin-top:14px}.channel-picker button{border:1px solid var(--line);background:var(--panel2);color:var(--text);border-radius:10px;padding:10px 4px;font-weight:700}.channel-picker button.active{background:var(--accent);color:#172019;border-color:var(--accent)}@media(max-width:600px){.channel-picker{grid-template-columns:repeat(4,minmax(0,1fr))}}
:root.light{--bg:#f3f5f1;--panel:#fff;--panel2:#e9eee8;--line:#cbd5cc;--txt:#17231a;--muted:#4c5d50;--accent:#527c60;color-scheme:light}.light body{background:#f3f5f1;color:var(--txt)}.light .side,.light .panel,.light .stat{background:#fff;border-color:#cbd5cc}.light .nav{color:#405246}.light .nav.active,.light .nav:hover{background:#e7eee7;color:#17231a}.light .anglebox,.light .btn{background:#edf2ec;color:#17231a;border-color:#cbd5cc}.light .muted,.light .heading p,.light .sub,.light .stat small{color:#4c5d50}.diagram-wrap{overflow:hidden}.diagram{object-fit:cover;object-position:center 48%}@media(max-width:900px){.layout{grid-template-columns:1fr}.side{position:static;display:flex;overflow-x:auto}.nav{white-space:nowrap;width:auto;flex:0 0 auto}}@media(max-width:560px){.app{padding:10px}.diagram-wrap{aspect-ratio:1/1}.hotspot{font-size:11px;min-width:35px;padding:6px}}

.angle-readouts{display:grid;grid-template-columns:repeat(8,minmax(0,1fr));gap:7px;margin:8px 0 12px}.angle-chip{min-width:0;padding:9px 3px;display:flex;flex-direction:column;align-items:center;gap:3px;border:1px solid var(--line);border-radius:10px;background:var(--panel2);color:var(--txt);cursor:pointer}.angle-chip strong{font-size:18px;color:var(--accent)}.angle-chip small{font-size:10px;color:var(--muted)}
.block-layout{display:grid;grid-template-columns:minmax(180px,.7fr) minmax(0,1.4fr);gap:12px;align-items:start}.block-add{display:block;width:100%;padding:13px;margin:6px 0;border:0;border-radius:10px;text-align:left;font-weight:700;cursor:pointer}.motion{background:#b9d9f2;color:#17314a}.timing{background:#f8d68b;color:#49340b}.control{background:#d9baf0;color:#39214d}.block-stack{display:flex;flex-direction:column;gap:9px;min-height:150px;padding:10px;border:1px dashed var(--line);border-radius:12px;background:var(--panel2)}.code-block{display:grid;grid-template-columns:1fr 1fr;gap:8px;padding:12px;border-radius:12px;color:#17231a}.code-block>b,.block-tools{grid-column:1/-1}.code-block label{display:flex;flex-direction:column;gap:4px;font-size:12px;font-weight:700}.code-block select,.code-block input[type=number]{padding:8px;max-width:100%;border:1px solid #0003;border-radius:7px}.block-tools{display:flex;justify-content:flex-end;gap:5px}.block-tools button{padding:6px 12px;border:0;border-radius:7px}@media(max-width:850px){.angle-readouts{grid-template-columns:repeat(4,minmax(0,1fr))}.block-layout{grid-template-columns:1fr}}@media(max-width:560px){.angle-readouts{grid-template-columns:repeat(4,minmax(0,1fr))}.code-block{grid-template-columns:1fr}}
 #faceCanvas{display:block;width:min(100%,1024px);height:auto;aspect-ratio:2/1;image-rendering:pixelated;touch-action:none;border:1px solid var(--line);background:#000;margin:12px auto}.canvas-tools,.password-row{display:flex;gap:8px;flex-wrap:wrap}.password-row input{flex:1;min-width:0}.face-preview{max-height:75vh;overflow:auto}.face-preview img,.face-preview video{max-width:100%;max-height:70vh;object-fit:contain}.light .field input,.light .field select,.light input,.light select{background:#fff;color:#17231a;border-color:#bdc9bd}.light .muted,.light .step small,.light .heading p{color:#4c5d50}.light .btn{background:#edf2ec;color:#17231a}.expansion-card{margin-top:12px}.expansion-card label{display:block;margin:10px 0 5px;color:var(--muted);font-size:13px}.expansion-card input[type=range]{width:100%}.led-colors{display:flex;gap:9px;flex-wrap:wrap;margin:12px 0}.led-color{display:flex!important;align-items:center;gap:5px}.led-color input{width:36px;height:32px;padding:2px}.led-preview{display:flex;align-items:center;justify-content:center;gap:12px;flex-wrap:wrap;min-height:66px;padding:12px;border:1px solid var(--line);border-radius:12px;background:#0b100d}.led-dot{width:25px;height:25px;border-radius:50%;box-shadow:0 0 13px var(--led-color);background:var(--led-color)}.led-preview.rainbow .led-dot{animation:ledHue 3s linear infinite}.led-preview.breathe .led-dot{animation:ledPulse 2s ease-in-out infinite}.led-preview.chase .led-dot{animation:ledPulse .8s ease-in-out infinite}.led-preview.rainbow .led-dot{filter:hue-rotate(0deg)}@keyframes ledHue{to{filter:hue-rotate(360deg)}}@keyframes ledPulse{0%,100%{opacity:.25;transform:scale(.75)}50%{opacity:1;transform:scale(1.12)}}.expansion-list{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,280px),1fr));gap:12px;margin-top:12px}#faceCanvas{cursor:crosshair;user-select:none;-webkit-user-select:none;touch-action:none;image-rendering:pixelated}#pinRows .step small{display:block;margin-top:4px}.light .expansion-card label{color:#465647}</style></head><body><div class="app">
<header class="top"><div class="brand"><div class="face">☻</div><div><h1>SESAME FARIS</h1><div class="sub">ROBOT CONTROL STUDIO · DASHBOARD TEST</div></div></div><div style="display:flex;align-items:center;gap:8px;flex-wrap:wrap"><button class="btn" onclick="toggleTheme()">◐ Theme</button><div class="online"><span id="dot" class="dot"></span><span id="connection">Checking ESP32…</span></div></div></header>
<div class="layout"><aside class="side">
<button class="nav active" data-page="studio">◈ Robot Studio</button>
<button class="nav" data-page="animation">▤ Movement Studio</button>
<button class="nav" data-page="faces">☻ Face Studio</button>
<button class="nav" data-page="pins">⌁ GPIO & Expansion</button>
<button class="nav" data-page="settings">⚙ Settings</button>
</aside><main>
<section id="studio" class="page active">
<div class="heading"><h2>Robot Studio</h2><p>Select a joint on the diagram and set its angle from 0° to 180°.</p></div>
<div class="stats"><div class="stat"><small>SELECTED CHANNEL</small><strong id="statChannel">S0 · R1</strong></div><div class="stat"><small>CURRENT ANGLE</small><strong id="statAngle">90°</strong></div><div class="stat"><small>OUTPUT MODE</small><strong style="color:var(--accent)">SIMULATION</strong></div></div>
<div class="panel"><div class="pt"><h3>Sesame joint map</h3><span class="pill">YOUR REFERENCE IMAGE</span></div>
<div class="angle-readouts" id="angleReadouts"></div><div class="diagram-wrap"><div id="diagramDegree" class="diagram-degree">S0 · 90°</div><div class="diagram-top"><img id="robotImage" class="diagram" alt="Sesame top-down joint map"><div id="imageError" class="image-error" hidden>Joint map could not load.</div><button class="hotspot h0 active" data-i="0">S0</button><button class="hotspot h1" data-i="1">S1</button><button class="hotspot h2" data-i="2">S2</button><button class="hotspot h3" data-i="3">S3</button><button class="hotspot h4" data-i="4">S4</button><button class="hotspot h5" data-i="5">S5</button><button class="hotspot h6" data-i="6">S6</button><button class="hotspot h7" data-i="7">S7</button></div><div class="diagram-guide-label">JOINT ANGLE / SIDE REFERENCE</div><img id="angleGuideImage" class="diagram-guide" alt="Sesame joint angle guide"></div><div class="muted" style="margin-top:9px">The first eight channels match the Sesame diagram; Only eight physical servos are assigned: S0–S7.</div></div>
<div class="panel"><div class="pt"><h3 id="selectedTitle">S0 · R1</h3><span class="pill">INDEPENDENT CONTROL</span></div>
<div class="controls"><div class="anglebox"><div class="muted">Selected servo angle</div><div class="big" id="angleBig">90°</div><input id="angleSlider" class="angle-slider" type="range" min="0" max="180" value="90" step="1" oninput="sliderAngle(this.value)"><input id="angleNumber" type="number" min="0" max="180" step="1" value="90" oninput="setAngle(this.value)"><div class="slider-labels"><span>0°</span><span>90°</span><span>180°</span></div><p class="muted">Use the slider for any whole-degree position.</p></div>
<div class="anglebox"><div class="muted">Animation frame</div><p class="muted">Set this servo. The other fifteen keep their current angles. Then add the full position as a frame.</p><button class="btn primary" style="width:100%" onclick="addFrame()">＋ Add current position as frame</button></div></div>
<div class="panel"><div class="pt"><h3>Preloaded Sesame movements</h3><span class="pill">SOURCE-BASED TEMPLATES</span></div><p class="muted">Load a built-in sequence into Movement Studio, then edit every joint, delay and face before saving your own copy. Preview only in this demo.</p><div id="presetMoves" class="preset-grid"></div></div>
<div class="panel"><div class="pt"><h3>Servo calibration</h3><span class="pill">REFERENCE POINTS</span></div><p class="muted">When hardware is connected, place the servo at the physical reference position and record it here. This test stores reference values only; it does not move a physical servo.</p><div class="actions"><button class="btn" onclick="calibratePoint(0)">Calibrate 0°</button><button class="btn" onclick="calibratePoint(90)">Calibrate 90°</button><button class="btn" onclick="calibratePoint(180)">Calibrate 180°</button><button class="btn warn" onclick="resetCalibration()">Reset calibration</button></div><p id="calStatus" class="muted">No calibration recorded.</p></div><div class="actions"><button class="btn" onclick="setAngle(90)">Set selected to 90°</button><button class="btn warn" onclick="resetAll()">Reset all to 90°</button></div></div>
<div class="notice">Dashboard test mode: angles and frames are preview data only. This firmware does not drive servo pins.</div>
</section>
<section id="animation" class="page">
<div class="heading"><h2>Movement Studio</h2><p>Build a movement like Scratch: add blocks, stack them, adjust values, and preview the robot as you go.</p></div>
<div class="panel"><h3>Example program</h3><p class="muted">Start with Sit & Wave, then customize every block.</p><button class="btn primary" onclick="loadExampleBlocks()">Load Sit & Wave</button><button class="btn" onclick="clearBlocks()">New program</button></div>
<div class="block-layout"><div class="panel"><h3>Block toolbox</h3><button class="block-add motion" onclick="addBlock('motor')">＋ Set one motor angle</button><button class="block-add motion" onclick="addBlock('multi')">＋ Set a motor group (add motors)</button><button class="block-add timing" onclick="addBlock('delay')">＋ Wait / delay</button><button class="block-add timing" onclick="addBlock('speed')">＋ Set speed</button><button class="block-add control" onclick="addBlock('repeat')">＋ Repeat</button><p class="muted">Tap a block to add it. Reorder with the up/down controls.</p></div>
<div class="panel"><div class="pt"><h3>Program stack</h3><span class="pill" id="blockCount">0 BLOCKS</span></div><div id="blockStack" class="block-stack">Add blocks from the toolbox.</div><div class="actions"><button class="btn primary" onclick="runBlocks()">▶ Preview</button><button class="btn" onclick="stopBlocks()">Stop</button><button class="btn" onclick="exportBlocks()">Export</button><button class="btn" onclick="document.getElementById('blockImport').click()">Import</button><input id="blockImport" type="file" accept=".json" hidden onchange="importBlocks(this.files[0])"></div><p id="blockStatus" class="muted">Preview only. No physical servos move.</p></div></div>
<div class="panel"><h3>Live movement angles</h3><div class="angle-readouts" id="blockAngles"></div></div></section>

<section id="faces" class="page">
<div class="heading"><h2>Face Studio</h2><p>Separate OLED face animations for the 128 × 64 monochrome screen.</p></div>
<div class="panel"><h3>Media preview</h3><p class="muted">Accepted for browser preview: PNG, JPG, GIF, MP4, WebM and MP3. Face Studio can also import its own .json pixel-frame files. This demo does not yet convert every media type into OLED frames or store uploads permanently on the ESP32.</p><div class="field"><label>Choose file</label><input id="faceFile" type="file" accept=".png,.jpg,.jpeg,.gif,.mp4,.webm,.mp3"></div><div class="actions"><button class="btn primary" onclick="previewFaceFile()">Preview file</button><button class="btn" onclick="clearFacePreview()">Clear</button></div><div id="facePreview" class="face-preview">No file selected.</div></div>
<div class="panel"><div class="pt"><h3>128 × 64 pixel editor</h3><span class="pill">MONOCHROME</span></div><div class="field"><label>Brightness <span id="brightnessValue">100%</span></label><input id="faceBrightness" type="range" min="10" max="100" value="100" oninput="updateBrightness(this.value)"></div><div class="actions"><button class="btn" onclick="setFaceTool('white')">Draw</button><button class="btn" onclick="setFaceTool('black')">Erase</button><button class="btn" onclick="clearFaceCanvas()">Clear</button><button class="btn primary" onclick="saveFaceFrame()">＋ Add face frame</button></div><div class="canvas-tools"><button class="btn" onclick="setFaceShape('free')">Free draw</button><button class="btn" onclick="setFaceShape('rect')">Rectangle</button><button class="btn" onclick="setFaceShape('circle')">Circle</button></div><canvas id="faceCanvas" width="128" height="64"></canvas><div class="actions"><button class="btn" onclick="playFaceFrames()">▶ Preview face animation</button><button class="btn" onclick="exportFaceFrames()">Export face file</button><button class="btn" onclick="document.getElementById('faceImport').click()">Add face animation file</button><input id="faceImport" type="file" accept=".json" hidden onchange="importFaceFrames(this.files[0])"></div><div id="faceFrameList" class="muted">No face frames yet.</div></div>
</section>

<section id="pins" class="page">
<div class="heading"><h2>GPIO & Expansion</h2><p>Plan connections for future hardware. Pins are not activated in this test.</p></div>
<div class="panel"><div class="pt"><h3>Servo GPIO assignment</h3><span class="pill">CONFIG ONLY</span></div><div id="pinRows"></div><div class="actions"><button class="btn primary" onclick="savePins()">Save GPIO map</button><button class="btn" onclick="unassignPins()">Unassign all</button><button class="btn" onclick="restoreSuggestedPins()">Restore suggested pins</button></div></div>
<div class="panel"><h3>Expansion pin planner</h3><p class="muted">Keep pins free for future speaker, microphone, addressable RGB LEDs or sensors. This list is a planning aid, not a verified pinout for every ESP32 board.</p><div class="grid2"><div class="field"><label>Expansion feature</label><select id="expType"><option>Addressable RGB LEDs</option><option>Speaker</option><option>Microphone</option><option>Sensor</option><option>Other</option></select></div><div class="field"><label>GPIO</label><select id="expPin"></select></div></div><div class="field"><label>Notes / LED count</label><input id="expNote" placeholder="e.g. 24 LEDs"></div><button class="btn primary" onclick="addExpansion()">＋ Add planned connection</button><div id="expList" class="expansion-list"></div><div id="ledConfig"></div></div>
</section>
<section id="settings" class="page">
<div class="heading"><h2>Settings</h2><p>Connection and dashboard preferences.</p></div>
<div class="panel"><h3>Home Wi-Fi</h3><p class="muted">Connect Sesame to your home network. The fallback SESAME-FARIS access point stays available.</p><button class="btn primary" onclick="scanWifi()">Search Wi-Fi</button><div class="field"><label>Available networks</label><select id="wifiList"><option value="">Search for networks first</option></select></div><div class="field"><label>Wi-Fi password</label><div class="password-row"><input id="wifiPassword" type="password" placeholder="Enter network password"><button class="btn" type="button" onclick="toggleWifiPassword()">👁</button></div></div><button class="btn primary" onclick="connectWifi()">Connect</button><p id="wifiStatus" class="muted">Home Wi-Fi address: <a href="http://sesame-faris.local">http://sesame-faris.local</a> (same network only).</p></div><div class="panel"><h3>Emergency direct connection</h3><div class="field"><label>Network name</label><input value="SESAME-FARIS" readonly></div><div class="field"><label>Password</label><input value="12345678" readonly></div><div class="muted">This is a separate Wi-Fi network broadcast by the ESP32 itself. Use it only if home Wi-Fi is unavailable; it is not your home router.</div></div>
<div class="panel"><h3>Appearance</h3><div class="actions"><button class="btn" onclick="setTheme('dark')">Dark theme</button><button class="btn" onclick="setTheme('light')">Light theme</button></div></div>
<div class="panel"><h3>ESP32 status</h3><p class="muted">The status indicator checks the ESP32 repeatedly. If the board disconnects, it will switch to OFFLINE.</p><p id="lastCheck" class="muted">Waiting for connection check…</p></div>
</section>
</main></div></div>
<script>
const joints=['R1','R2','L1','L2','R4','R3','L3','L4'];
const channels=['S0','S1','S2','S3','S4','S5','S6','S7'];
let selected=0,angles=Array(8).fill(90),frames=[],movementFace='rest',movementColor='#a8c7ad',pins=[13,14,16,17,18,19,25,26],expansions=JSON.parse(localStorage.getItem('sesame-expansions')||'[]'),calibration=Array.from({length:8},()=>({zero:null,mid:null,full:null})),faceFrames=[],faceTool='white',faceShape='free';
const localMapFallback=()=>fetch('/robot-image',{cache:'no-store'}).then(r=>{if(!r.ok)throw Error();return r.text()}).then(b=>{document.getElementById('robotImage').src='data:image/webp;base64,'+b;document.getElementById('angleGuideImage').hidden=true;document.querySelector('.diagram-guide-label').hidden=true}).catch(()=>{document.getElementById('imageError').hidden=false});
const officialTop='https://raw.githubusercontent.com/dorianborian/sesame-studio/main/sesame-topdown.png';
const officialGuide='https://raw.githubusercontent.com/dorianborian/sesame-studio/main/sesame-angle-guide.png';
const topImg=document.getElementById('robotImage'),guideImg=document.getElementById('angleGuideImage');let topLoaded=false;
topImg.onload=()=>{topLoaded=true};topImg.onerror=()=>localMapFallback();guideImg.onerror=()=>{guideImg.hidden=true;document.querySelector('.diagram-guide-label').hidden=true};
topImg.src=officialTop;guideImg.src=officialGuide;
setTimeout(()=>{if(!topLoaded)localMapFallback()},3500);
document.querySelectorAll('.nav').forEach(b=>b.onclick=()=>{document.querySelectorAll('.nav').forEach(x=>x.classList.remove('active'));document.querySelectorAll('.page').forEach(x=>x.classList.remove('active'));b.classList.add('active');document.getElementById(b.dataset.page).classList.add('active')});
document.querySelectorAll('.hotspot').forEach(b=>b.onclick=()=>selectServo(+b.dataset.i));

function renderChannelPicker(){}
function selectServo(i){selected=i;syncMovementControls();document.querySelectorAll('.hotspot').forEach(b=>b.classList.toggle('active',+b.dataset.i===i));document.getElementById('statChannel').textContent=channels[i]+' · '+joints[i];document.getElementById('selectedTitle').textContent=channels[i]+' · '+joints[i];refreshAngle()}

let blocks=[],blockRunning=false;
function renderAngleReadouts(){['angleReadouts','blockAngles'].forEach(id=>{let box=document.getElementById(id);if(!box)return;box.innerHTML='';joints.forEach((j,i)=>{let q=document.createElement('button');q.className='angle-chip'+(i===selected?' active':'');q.innerHTML='<b>'+channels[i]+'</b><strong>'+angles[i]+'°</strong><small>'+j+'</small>';q.onclick=()=>selectServo(i);box.append(q)})})}
function addBlock(type){blocks.push({type,servo:0,angle:90,a:0,aa:90,b:1,ab:90,motors:[{servo:0,angle:90,speed:180,delay:0},{servo:1,angle:90,speed:180,delay:0}],ms:400,speed:180,count:2});renderBlocks()}
function clearBlocks(){stopBlocks();blocks=[];renderBlocks()}
function loadExampleBlocks(){blocks=[{type:'motor',servo:0,angle:135},{type:'motor',servo:1,angle:45},{type:'motor',servo:2,angle:45},{type:'motor',servo:3,angle:135},{type:'delay',ms:500},{type:'pair',a:4,aa:0,b:5,ab:180},{type:'delay',ms:250},{type:'motor',servo:4,angle:60},{type:'delay',ms:250},{type:'motor',servo:4,angle:0},{type:'repeat',count:2}];renderBlocks();document.getElementById('blockStatus').textContent='Sit & Wave loaded. Edit it and press Preview.'}
function renderBlocks(){let box=document.getElementById('blockStack');if(!box)return;box.innerHTML='';document.getElementById('blockCount').textContent=blocks.length+' BLOCKS';if(!blocks.length){box.textContent='Add blocks from the toolbox.';renderAngleReadouts();return}blocks.forEach((v,i)=>{let el=document.createElement('div');el.className='code-block '+(v.type==='delay'||v.type==='speed'?'timing':v.type==='repeat'?'control':'motion');let h=document.createElement('b');h.textContent=({motor:'SET MOTOR ANGLE',pair:'SET TWO MOTORS',multi:'SET MOTOR GROUP',delay:'WAIT',speed:'SET SPEED',repeat:'REPEAT'})[v.type];el.append(h);function select(k,label){let l=document.createElement('label');l.textContent=label;let x=document.createElement('select');joints.forEach((j,n)=>{let o=document.createElement('option');o.value=n;o.textContent=channels[n]+' · '+j;x.append(o)});x.value=v[k];x.onchange=()=>v[k]=+x.value;l.append(x);el.append(l)}function range(k,label){let l=document.createElement('label');l.textContent=label+' '+v[k]+'°';let x=document.createElement('input');x.type='range';x.min=0;x.max=180;x.value=v[k];x.oninput=()=>{v[k]=+x.value;l.firstChild.textContent=label+' '+v[k]+'°'};l.append(x);el.append(l)}function number(k,label,min,max){let l=document.createElement('label');l.textContent=label;let x=document.createElement('input');x.type='number';x.min=min;x.max=max;x.value=v[k];x.onchange=()=>v[k]=Math.max(min,Math.min(max,+x.value||0));l.append(x);el.append(l)}if(v.type==='motor'){select('servo','Motor');range('angle','Angle')}if(v.type==='pair'){select('a','Motor A');range('aa','Angle A');select('b','Motor B');range('ab','Angle B')}if(v.type==='multi'){if(!Array.isArray(v.motors)||!v.motors.length)v.motors=[{servo:0,angle:90,speed:180,delay:0}];v.motors.forEach((m,mi)=>{let row=document.createElement('div');row.className='motor-row';let title=document.createElement('b');title.textContent='Motor '+String.fromCharCode(65+mi);row.append(title);let sel=document.createElement('select');joints.forEach((j,n)=>{let o=document.createElement('option');o.value=n;o.textContent=channels[n]+' · '+j;sel.append(o)});sel.value=m.servo;sel.onchange=()=>m.servo=+sel.value;row.append(sel);let angle=document.createElement('input');angle.type='range';angle.min=0;angle.max=180;angle.value=m.angle;let value=document.createElement('output');value.textContent=m.angle+'°';angle.oninput=()=>{m.angle=+angle.value;value.textContent=m.angle+'°';num.value=m.angle};row.append(angle,value);let num=document.createElement('input');num.type='number';num.min=0;num.max=180;num.value=m.angle;num.onchange=()=>{m.angle=Math.max(0,Math.min(180,+num.value||0));angle.value=m.angle;value.textContent=m.angle+'°'};row.append(num);let speed=document.createElement('label');speed.textContent='Speed °/s';let sp=document.createElement('input');sp.type='range';sp.min=1;sp.max=720;sp.value=m.speed;sp.oninput=()=>{m.speed=+sp.value;speed.firstChild.textContent='Speed '+m.speed+' °/s'};speed.append(sp);row.append(speed);let delay=document.createElement('label');delay.textContent='Delay after motor (ms)';let de=document.createElement('input');de.type='range';de.min=0;de.max=5000;de.value=m.delay;de.oninput=()=>{m.delay=+de.value;delay.firstChild.textContent='Delay after motor '+m.delay+' ms'};delay.append(de);row.append(delay);el.append(row)});let add=document.createElement('button');add.className='btn';add.textContent='＋ Add another motor';add.onclick=()=>{v.motors.push({servo:0,angle:90,speed:180,delay:0});renderBlocks()};el.append(add)}if(v.type==='delay')number('ms','Delay (ms)',0,10000);if(v.type==='speed')number('speed','Degrees per second',1,720);if(v.type==='repeat')number('count','Repeat count',1,20);let tools=document.createElement('div');tools.className='block-tools';['↑','↓','×'].forEach((t,k)=>{let x=document.createElement('button');x.textContent=t;x.onclick=()=>{if(k===2)blocks.splice(i,1);else{let n=i+(k===0?-1:1);if(n<0||n>=blocks.length)return;[blocks[i],blocks[n]]=[blocks[n],blocks[i]]}renderBlocks()};tools.append(x)});el.append(tools);box.append(el)});renderAngleReadouts()}
function stopBlocks(){blockRunning=false;document.getElementById('blockStatus').textContent='Preview stopped.'}
async function runBlocks(){if(!blocks.length)return;blockRunning=true;let speed=180;document.getElementById('blockStatus').textContent='Preview running…';for(let i=0;i<blocks.length&&blockRunning;i++){let v=blocks[i];if(v.type==='motor'){angles[v.servo]=v.angle;selectServo(v.servo)}if(v.type==='pair'){angles[v.a]=v.aa;angles[v.b]=v.ab;selectServo(v.a)}if(v.type==='multi'){for(const m of v.motors){let old=angles[m.servo];angles[m.servo]=m.angle;selectServo(m.servo);renderAngleReadouts();let travel=Math.abs(m.angle-old);await new Promise(r=>setTimeout(r,m.delay||Math.max(20,Math.round(travel*1000/Math.max(1,m.speed)))));}}if(v.type==='speed')speed=v.speed;if(v.type==='delay')await new Promise(r=>setTimeout(r,v.ms));if(v.type==='repeat'){for(let n=1;n<v.count;n++){for(let j=0;j<i;j++){let p=blocks[j];if(p.type==='motor')angles[p.servo]=p.angle;if(p.type==='pair'){angles[p.a]=p.aa;angles[p.b]=p.ab}if(p.type==='delay')await new Promise(r=>setTimeout(r,p.ms))}renderAngleReadouts()}}renderAngleReadouts();await new Promise(r=>setTimeout(r,Math.max(80,1000/speed)))}blockRunning=false;document.getElementById('blockStatus').textContent='Preview complete. No physical servos moved.'}
function exportBlocks(){downloadJSON({format:'sesame-blocks-v1',blocks},'sesame-blocks.json')}
function importBlocks(file){if(!file)return;let fr=new FileReader();fr.onload=()=>{try{let d=JSON.parse(fr.result);if(!Array.isArray(d.blocks))throw 0;blocks=d.blocks;renderBlocks()}catch(e){alert('Invalid program file.')}};fr.readAsText(file)}

async function scanWifi(){let box=document.getElementById('wifiList'),status=document.getElementById('wifiStatus');status.textContent='Searching…';try{let r=await fetch('/api/wifi-scan'),a=await r.json();box.innerHTML='';a.forEach(n=>{let o=document.createElement('option');o.value=n.ssid;o.textContent=n.ssid+' ('+n.rssi+' dBm)';box.append(o)});status.textContent=a.length?'Choose your network.':'No networks found.'}catch(e){status.textContent='Wi-Fi scan failed.'}}async function connectWifi(){let ssid=document.getElementById('wifiList').value,password=document.getElementById('wifiPassword').value,status=document.getElementById('wifiStatus');if(!ssid){status.textContent='Search and select a Wi-Fi network first.';return}status.textContent='Connecting…';let body=new URLSearchParams({ssid,password});try{let r=await fetch('/api/wifi-connect',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body});status.textContent=await r.text()}catch(e){status.textContent='Connection request failed. Fallback access point remains available.'}}
function refreshAngle(){document.getElementById('angleBig').textContent=angles[selected]+'°';document.getElementById('statAngle').textContent=angles[selected]+'°';document.getElementById('angleSlider').value=angles[selected];let n=document.getElementById('angleNumber');if(n)n.value=angles[selected];let d=document.getElementById('diagramDegree');if(d)d.textContent=channels[selected]+' · '+angles[selected]+'°';if(typeof renderAngleReadouts==='function')renderAngleReadouts()}
function resetAll(){if(!confirm('Reset all eight servo angles to 90°?'))return;angles.fill(90);selectServo(selected);syncMovementControls()}
function addFrame(){let delay=+document.getElementById('frameDelay').value;if(!Number.isFinite(delay)||delay<20||delay>5000){alert('Frame delay must be 20–5000 ms.');return}movementFace=document.getElementById('movementFace').value;movementColor=document.getElementById('movementColor').value;frames.push({angles:[...angles],delay,face:movementFace,color:movementColor});renderFrames();document.getElementById('animStatus').textContent='Frame '+frames.length+' added. Your current eight-servo position was captured.';document.querySelector('.nav[data-page=\'animation\']').click()}
function renderFrames(){document.getElementById('frameCount').textContent=frames.length+' FRAMES';let box=document.getElementById('frames');box.innerHTML='';if(!frames.length){box.innerHTML='<p class="muted">No frames yet. Add your first frame from Robot Studio.</p>';return}frames.forEach((f,i)=>{let row=document.createElement('div');row.className='step';let n=document.createElement('div');n.className='stepnum';n.textContent=i+1;let info=document.createElement('div');let changed=f.angles.map((a,j)=>channels[j]+': '+a+'°').join(' · ');info.innerHTML='<strong>Frame '+(i+1)+'</strong><small>'+changed+' | '+f.delay+' ms · Face: '+(f.face||'rest')+'</small>';let tools=document.createElement('div');let up=document.createElement('button');up.className='mini';up.textContent='Move up';up.onclick=()=>moveFrame(i,-1);let down=document.createElement('button');down.className='mini';down.textContent='Move down';down.onclick=()=>moveFrame(i,1);let load=document.createElement('button');load.className='mini';load.textContent='Load frame';load.onclick=()=>{angles=[...f.angles];selectServo(selected);document.getElementById('animStatus').textContent='Frame '+(i+1)+' loaded.'};let del=document.createElement('button');del.className='mini danger';del.textContent='Delete';del.onclick=()=>deleteFrame(i);tools.append(up,down,load,del);row.append(n,info,tools);box.append(row)})}
function moveFrame(i,d){let j=i+d;if(j<0||j>=frames.length)return;[frames[i],frames[j]]=[frames[j],frames[i]];renderFrames()}
function deleteFrame(i){if(!confirm('Delete frame '+(i+1)+'? This cannot be undone.'))return;frames.splice(i,1);renderFrames()}
function clearAnimation(){if(!frames.length)return;if(!confirm('Delete every frame in this animation?'))return;frames=[];renderFrames();document.getElementById('animStatus').textContent='Animation cleared.'}
async function playAnimation(){if(!frames.length){alert('Add at least one frame first.');return}document.getElementById('animStatus').textContent='Preview playing…';for(let i=0;i<frames.length;i++){angles=[...frames[i].angles];movementColor=frames[i].color||'#a8c7ad';document.documentElement.style.setProperty('--accent',movementColor);document.getElementById('movementFace').value=frames[i].face||'rest';renderMovementControls();selectServo(selected);await new Promise(r=>setTimeout(r,frames[i].delay))}document.getElementById('animStatus').textContent='Preview complete. No physical servos moved.'}
async function saveAnimation(){if(!frames.length){alert('Add frames first.');return}let data={format:'sesame-movement-v2',name:document.getElementById('animName').value,frames};try{let r=await fetch('/api/animation',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(data)});document.getElementById('animStatus').textContent=await r.text()}catch(e){document.getElementById('animStatus').textContent='Could not save to ESP32.'}}
function exportAnimation(){downloadJSON({format:'sesame-movement-v2',name:document.getElementById('animName').value,frames},'sesame-movement.json')}
const PRESETS={REST:[[90,90,90,90,90,90,90,90,300]],STAND:[[135,45,45,135,0,180,0,180,300]],WAVE:[[135,45,45,135,0,180,0,180,200],[100,45,45,90,80,180,180,180,200],[100,45,45,90,80,180,100,180,300],[100,45,45,90,80,180,180,180,300],[100,45,45,90,80,180,100,180,300],[135,45,45,135,0,180,0,180,400]],DANCE:[[90,90,90,90,160,160,10,10,300],[90,90,90,90,115,115,10,10,300],[90,90,90,90,160,160,65,65,300],[90,90,90,90,115,115,10,10,300],[90,90,90,90,160,160,65,65,300],[135,45,45,135,0,180,0,180,400]],SWIM:[[90,90,90,90,90,90,90,90,200],[135,45,45,135,90,90,90,90,400],[90,90,90,90,90,90,90,90,400],[135,45,45,135,90,90,90,90,400],[90,90,90,90,90,90,90,90,400],[135,45,45,135,0,180,0,180,400]],POINT:[[90,90,90,90,90,90,90,90,200],[135,100,25,90,80,170,145,180,2000],[135,45,45,135,0,180,0,180,400]],BOW:[[135,45,45,135,0,180,0,180,200],[180,0,0,180,0,180,0,180,600],[180,0,0,180,0,90,90,180,3000],[135,45,45,135,0,180,0,180,400]],SHAKE:[[135,45,45,135,0,180,0,180,200],[135,90,45,90,45,90,90,90,200],[135,90,45,90,0,90,90,180,300],[135,90,45,90,45,90,90,135,300],[135,90,45,90,0,90,90,180,300],[135,45,45,135,0,180,0,180,400]],CRAB:[[135,45,45,135,0,180,0,180,200],[90,90,90,90,45,135,0,180,300],[90,90,90,90,0,180,45,135,300],[135,45,45,135,0,180,0,180,400]]};
function renderMovementControls(){let box=document.getElementById('movementServoControls');if(!box)return;box.innerHTML='';joints.forEach((j,i)=>{let row=document.createElement('div');row.className='servo-row';let h=document.createElement('div');h.className='rowhead';let name=document.createElement('strong');name.textContent=channels[i]+' · '+j;let val=document.createElement('b');val.id='moveVal'+i;val.textContent=angles[i]+'°';let sl=document.createElement('input');sl.type='range';sl.min=0;sl.max=180;sl.step=1;sl.value=angles[i];sl.oninput=()=>{angles[i]=+sl.value;val.textContent=angles[i]+'°';if(i===selected)refreshAngle()};h.append(name,val);row.append(h,sl);box.append(row)})}
function syncMovementControls(){joints.forEach((_,i)=>{let e=document.querySelector('#movementServoControls .servo-row:nth-child('+(i+1)+') input');let v=document.getElementById('moveVal'+i);if(e)e.value=angles[i];if(v)v.textContent=angles[i]+'°'})}
function loadPreset(name){let seq=PRESETS[name];if(!seq)return;if(!confirm('Load '+name+' into Movement Studio? This replaces the current unsaved timeline.'))return;frames=seq.map(a=>({angles:Array.from({length:8},(_,i)=>a[i]??90),delay:a[8],face:name.toLowerCase(),color:'#a8c7ad'}));document.getElementById('animName').value='Sesame '+name.charAt(0)+name.slice(1).toLowerCase();angles=[...frames[0].angles];renderFrames();renderMovementControls();selectServo(selected);document.getElementById('animStatus').textContent=name+' loaded as editable frames. You can change any servo and delay.';document.querySelector('.nav[data-page="animation"]').click()}
function renderPresets(){let box=document.getElementById('presetMoves');if(!box)return;box.innerHTML='';Object.keys(PRESETS).forEach(name=>{let card=document.createElement('div');card.className='preset-card';let title=document.createElement('strong');title.textContent=name.charAt(0)+name.slice(1).toLowerCase();let count=document.createElement('div');count.className='muted';count.textContent=PRESETS[name].length+' frames';let btn=document.createElement('button');btn.className='btn primary';btn.textContent='Load & edit';btn.onclick=()=>loadPreset(name);card.append(title,count,btn);box.append(card)})}
function setTheme(t){document.documentElement.classList.toggle('light',t==='light');localStorage.setItem('sesame-theme',t)}
function toggleTheme(){setTheme(document.documentElement.classList.contains('light')?'dark':'light')} function toggleWifiPassword(){let p=document.getElementById('wifiPassword');p.type=p.type==='password'?'text':'password'}
const GPIO_OPTIONS=[4,13,14,16,17,18,19,21,22,23,25,26,27,32,33];
function pinOwners(pin){let owners=[];joints.forEach((j,i)=>{if(pins[i]===pin)owners.push(channels[i]+' / '+j)});expansions.forEach((x,i)=>{if(x.pin===pin)owners.push('Expansion '+(i+1)+' / '+x.type)});return owners}
function renderPins(){let box=document.getElementById('pinRows');box.innerHTML='';joints.forEach((j,i)=>{let row=document.createElement('div');row.className='step';let info=document.createElement('div');info.innerHTML='<strong>'+channels[i]+' · '+j+'</strong><small id="pinUse'+i+'"></small>';let sel=document.createElement('select');sel.id='pin'+i;[-1,...GPIO_OPTIONS].forEach(p=>{let o=document.createElement('option');o.value=p;o.textContent=p<0?'Not assigned':'GPIO '+p;sel.append(o)});sel.value=pins[i];sel.onchange=()=>{pins[i]=+sel.value;updatePinUsage();renderExpansionPinOptions()};row.append(info,sel);box.append(row)});updatePinUsage();renderExpansionPinOptions()}
function updatePinUsage(){joints.forEach((j,i)=>{let el=document.getElementById('pinUse'+i);if(!el)return;let pin=+document.getElementById('pin'+i).value;let users=pinOwners(pin).filter(x=>x!==channels[i]+' / '+j);el.textContent=pin<0?'Not assigned':users.length?'GPIO '+pin+' · CONFLICT: '+users.join(', '):'GPIO '+pin+' · Available for this servo';el.style.color=users.length?'#d66':''})}
function renderExpansionPinOptions(){let sel=document.getElementById('expPin');if(!sel)return;let previous=sel.value;sel.innerHTML='<option value="">Choose a GPIO pin…</option>';GPIO_OPTIONS.forEach(pin=>{let users=pinOwners(pin);let o=document.createElement('option');o.value=pin;o.textContent='GPIO '+pin+(users.length?' · IN USE: '+users.join(', '):' · FREE');sel.append(o)});if([...sel.options].some(o=>o.value===previous))sel.value=previous}

function unassignPins(){if(confirm('Unassign all eight servo GPIO pins?')){pins.fill(-1);renderPins()}}

function restoreSuggestedPins(){pins=[13,14,16,17,18,19,25,26];renderPins()}

function addExpansion(){
 let type=document.getElementById('expType').value,raw=document.getElementById('expPin').value;
 if(raw===''){alert('Choose a GPIO pin first.');return}
 let pin=+raw,note=document.getElementById('expNote').value,users=pinOwners(pin);
 if(users.length&&!confirm('GPIO '+pin+' is already assigned to: '+users.join(', ')+'. Add this plan anyway?'))return;
 let item={type,pin,note,count:3,brightness:70,speed:50,effect:'static',colors:['#ff3355','#33cc88','#4488ff']};
 expansions.push(item);persistExpansions();renderExpansionCards();renderExpansionPinOptions();document.getElementById('expNote').value='';
}
function persistExpansions(){localStorage.setItem('sesame-expansions',JSON.stringify(expansions))}
function renderExpansionCards(){
 let box=document.getElementById('expList');box.innerHTML='';
 expansions.forEach((item,index)=>{
  let card=document.createElement('div');card.className='panel expansion-card';
  let head=document.createElement('div');head.className='pt';
  let title=document.createElement('h3');title.textContent=item.type+' · GPIO '+item.pin;
  let remove=document.createElement('button');remove.className='mini danger';remove.textContent='Remove';remove.onclick=()=>{expansions.splice(index,1);persistExpansions();renderExpansionCards();renderExpansionPinOptions()};
  head.append(title,remove);card.append(head);
  let note=document.createElement('p');note.className='muted';note.textContent=item.type==='Addressable RGB LEDs'?'LED count cannot be detected automatically: these LEDs do not report their chain length. Enter the number of pixels you connected.':'Planned connection only. This does not turn on or electrically reserve the GPIO.';
  card.append(note);
  if(item.type==='Addressable RGB LEDs'){
   let countLabel=document.createElement('label');countLabel.textContent='Number of LEDs';let count=document.createElement('input');count.type='number';count.min=1;count.max=300;count.value=item.count;count.onchange=()=>{item.count=Math.max(1,Math.min(300,+count.value||1));item.colors=Array.from({length:item.count},(_,i)=>item.colors[i]||'#ffffff');persistExpansions();renderExpansionCards()};countLabel.append(count);card.append(countLabel);
   let effectLabel=document.createElement('label');effectLabel.textContent='Animation';let effect=document.createElement('select');[['static','Static colors'],['rainbow','Rainbow'],['breathe','Breathing'],['chase','Color chase']].forEach(([v,t])=>{let o=document.createElement('option');o.value=v;o.textContent=t;effect.append(o)});effect.value=item.effect;effect.onchange=()=>{item.effect=effect.value;persistExpansions();renderExpansionCards()};effectLabel.append(effect);card.append(effectLabel);
   let brightness=document.createElement('label');brightness.textContent='Brightness: '+item.brightness+'%';let br=document.createElement('input');br.type='range';br.min=1;br.max=100;br.value=item.brightness;br.oninput=()=>{item.brightness=+br.value;persistExpansions();brightness.firstChild.textContent='Brightness: '+item.brightness+'%';preview.style.opacity=item.brightness/100};brightness.append(br);card.append(brightness);
   let speedLabel=document.createElement('label');speedLabel.textContent='Animation speed: '+item.speed+'%';let speed=document.createElement('input');speed.type='range';speed.min=1;speed.max=100;speed.value=item.speed;speed.oninput=()=>{item.speed=+speed.value;persistExpansions();speedLabel.firstChild.textContent='Animation speed: '+item.speed+'%';preview.style.animationDuration=(5.5-item.speed/25)+'s'};speedLabel.append(speed);card.append(speedLabel);
   let colors=document.createElement('div');colors.className='led-colors';item.colors=Array.from({length:item.count},(_,i)=>item.colors[i]||'#ffffff');
   item.colors.forEach((color,i)=>{let wrap=document.createElement('label');wrap.className='led-color';wrap.textContent='LED '+(i+1);let input=document.createElement('input');input.type='color';input.value=color;input.oninput=()=>{item.colors[i]=input.value;persistExpansions();drawLedPreview(preview,item)};wrap.append(input);colors.append(wrap)});card.append(colors);
   let preview=document.createElement('div');preview.className='led-preview '+(item.effect==='rainbow'?'rainbow':item.effect==='breathe'?'breathe':item.effect==='chase'?'chase':'');drawLedPreview(preview,item);card.append(preview);
  }
  box.append(card);
 });
}
function drawLedPreview(preview,item){preview.innerHTML='';preview.className='led-preview '+(item.effect==='rainbow'?'rainbow':item.effect==='breathe'?'breathe':item.effect==='chase'?'chase':'');item.colors.forEach((color,i)=>{let dot=document.createElement('span');dot.className='led-dot';dot.style.background=item.effect==='static'?color:color;dot.style.setProperty('--led-color',color);dot.style.animationDelay=(-i*.12)+'s';preview.append(dot)})}

function sliderAngle(v){setAngle(+v)}
function setAngle(a){angles[selected]=Math.max(0,Math.min(180,Math.round(+a)));refreshAngle()}
function calibratePoint(p){let k=p===0?'zero':p===90?'mid':'full';calibration[selected][k]=angles[selected];document.getElementById('calStatus').textContent=channels[selected]+' reference '+p+'° recorded at displayed angle '+angles[selected]+'° (simulation only).'}
function resetCalibration(){calibration[selected]={zero:null,mid:null,full:null};document.getElementById('calStatus').textContent='Calibration cleared for '+channels[selected]+'.'}
function downloadJSON(data,name){let u=URL.createObjectURL(new Blob([JSON.stringify(data,null,2)],{type:'application/json'}));let a=document.createElement('a');a.href=u;a.download=name;a.click();setTimeout(()=>URL.revokeObjectURL(u),1000)}
function importAnimation(file){if(!file)return;let r=new FileReader();r.onload=()=>{try{let d=JSON.parse(r.result);if(!Array.isArray(d.frames))throw Error();frames=d.frames.map(f=>({angles:Array.from({length:16},(_,i)=>Math.max(0,Math.min(180,Math.round(Number((f.angles||[])[i]??90))))),delay:Math.max(20,Math.min(5000,+f.delay||200)),face:f.face||'rest',color:f.color||'#a8c7ad'}));if(d.name)document.getElementById('animName').value=d.name;renderFrames();document.getElementById('animStatus').textContent='Imported '+frames.length+' frames.'}catch(e){alert('Invalid movement animation file.')}};r.readAsText(file)}
function setFaceShape(t){faceShape=t}
function initFaceEditor(){
 const c=document.getElementById('faceCanvas');
 if(!c || c.dataset.editorReady==='1') return;
 const ctx=c.getContext('2d');
 if(!ctx) return;
 c.dataset.editorReady='1';
 ctx.imageSmoothingEnabled=false;
 ctx.fillStyle='#000';
 ctx.fillRect(0,0,c.width,c.height);
 let drawing=false,last=null;
 function getPixel(e){
  const r=c.getBoundingClientRect();
  if(!r.width||!r.height)return null;
  return {
   x:Math.max(0,Math.min(127,Math.floor((e.clientX-r.left)*128/r.width))),
   y:Math.max(0,Math.min(63,Math.floor((e.clientY-r.top)*64/r.height)))
  };
 }
 function paintLine(a,b){
  if(!a||!b)return;
  ctx.save();
  ctx.strokeStyle=faceTool==='black'?'#000000':'#ffffff';
  ctx.fillStyle=ctx.strokeStyle;
  ctx.lineWidth=1;
  ctx.lineCap='round';
  ctx.lineJoin='round';
  ctx.beginPath();
  ctx.moveTo(a.x+0.5,a.y+0.5);
  ctx.lineTo(b.x+0.5,b.y+0.5);
  ctx.stroke();
  ctx.restore();
 }
 function start(e){
  if(e.pointerType==='mouse' && e.button!==0)return;
  e.preventDefault();
  drawing=true;
  last=getPixel(e);
  if(last)paintLine(last,last);
  try{c.setPointerCapture(e.pointerId)}catch(err){}
 }
 function move(e){
  if(!drawing)return;
  e.preventDefault();
  const p=getPixel(e);
  if(!p)return;
  if(last)paintLine(last,p); else paintLine(p,p);
  last=p;
 }
 function stop(e){
  if(!drawing)return;
  drawing=false;
  last=null;
  try{if(e && c.hasPointerCapture(e.pointerId))c.releasePointerCapture(e.pointerId)}catch(err){}
 }
 c.addEventListener('pointerdown',start);
 c.addEventListener('pointermove',move);
 c.addEventListener('pointerup',stop);
 c.addEventListener('pointercancel',stop);
 c.addEventListener('lostpointercapture',()=>{drawing=false;last=null});
 window.addEventListener('pointerup',stop);
 window.addEventListener('blur',()=>{drawing=false;last=null});
 c.addEventListener('contextmenu',e=>e.preventDefault());
 c.style.touchAction='none';
 c.style.pointerEvents='auto';
 c.style.cursor='crosshair';
}
function setFaceTool(t){
 faceTool=t;
}
function clearFaceCanvas(){let c=document.getElementById('faceCanvas'),x=c.getContext('2d');x.clearRect(0,0,c.width,c.height);x.fillStyle='#000';x.fillRect(0,0,c.width,c.height);}
function updateBrightness(v){document.getElementById('brightnessValue').textContent=v+'%';document.getElementById('faceCanvas').style.opacity=v/100}
function saveFaceFrame(){let d=document.getElementById('faceCanvas').getContext('2d').getImageData(0,0,128,64).data,rows=[];for(let y=0;y<64;y++){let row='';for(let x=0;x<128;x++)row+=d[(y*128+x)*4]>127?'1':'0';rows.push(row)}faceFrames.push(rows);renderFaceFrames()}
function renderFaceFrames(){let b=document.getElementById('faceFrameList');b.innerHTML='';if(!faceFrames.length){b.textContent='No face frames yet.';return}faceFrames.forEach((f,i)=>{let row=document.createElement('div');row.className='step';let n=document.createElement('strong');n.textContent='Face frame '+(i+1);let load=document.createElement('button');load.className='mini';load.textContent='Load';load.onclick=()=>drawFaceFrame(f);let del=document.createElement('button');del.className='mini danger';del.textContent='Delete';del.onclick=()=>{if(confirm('Delete face frame '+(i+1)+'?')){faceFrames.splice(i,1);renderFaceFrames()}};row.append(n,load,del);b.append(row)})}
function drawFaceFrame(f){let c=document.getElementById('faceCanvas'),x=c.getContext('2d');x.fillStyle='#000';x.fillRect(0,0,c.width,c.height);x.fillStyle='#fff';f.forEach((r,y)=>{for(let i=0;i<128;i++)if(r[i]==='1')x.fillRect(i,y,1,1)})}
function playFaceFrames(){if(!faceFrames.length){alert('Add a face frame first.');return}let i=0;function tick(){drawFaceFrame(faceFrames[i]);i++;if(i<faceFrames.length)setTimeout(tick,150)}tick()}
function exportFaceFrames(){if(!faceFrames.length){alert('Add face frames first.');return}downloadJSON({format:'milo-oled-face-v1',width:128,height:64,fps:6,frames:faceFrames},'sesame-face-animation.json')}
function importFaceFrames(file){if(!file)return;let r=new FileReader();r.onload=()=>{try{let d=JSON.parse(r.result);if(!Array.isArray(d.frames))throw Error();faceFrames=d.frames;renderFaceFrames()}catch(e){alert('Invalid face animation file.')}};r.readAsText(file)}
function clearFacePreview(){document.getElementById('facePreview').textContent='No file selected.'}
function previewFaceFile(){let f=document.getElementById('faceFile').files[0];if(!f){alert('Choose a file first.');return}let u=URL.createObjectURL(f),b=document.getElementById('facePreview');b.innerHTML='';if(f.type.startsWith('image/')){let i=document.createElement('img');i.src=u;b.append(i)}else if(f.type.startsWith('video/')){let v=document.createElement('video');v.src=u;v.controls=true;v.muted=true;b.append(v)}else if(f.type.startsWith('audio/')){let a=document.createElement('audio');a.src=u;a.controls=true;b.append(a)}else{b.textContent='Preview not available for this file type.'}}

async function heartbeat(){try{let r=await fetch('/api/heartbeat',{cache:'no-store'});if(!r.ok)throw 0;document.getElementById('dot').classList.remove('off');document.getElementById('connection').textContent='ESP32 ONLINE';document.getElementById('lastCheck').textContent='Last successful check: '+new Date().toLocaleTimeString()}catch(e){document.getElementById('dot').classList.add('off');document.getElementById('connection').textContent='ESP32 OFFLINE';document.getElementById('lastCheck').textContent='No response from ESP32.'}}
initFaceEditor();renderPins();renderFrames();renderMovementControls();renderPresets();renderAngleReadouts();renderBlocks();renderExpansionCards();setTheme(localStorage.getItem('sesame-theme')||'dark');selectServo(0);heartbeat();setInterval(heartbeat,2000);
</script></body></html>
)SESAME";

String getPassword() {
  return prefs.getString("password", DEFAULT_PASSWORD);
}

void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", PAGE);
}

void handleRobotImage() { server.send_P(200, "text/plain", IMAGE_B64); }

void handleHeartbeat() {
  server.send(200, "text/plain", "ok");
}

void handleAnimation() {
  String body = server.arg("plain");
  if (body.length() == 0 || body.length() > 3500) {
    server.send(413, "text/plain", "Animation too large or empty.");
    return;
  }
  prefs.putString("animation", body);
  server.send(200, "text/plain", "Animation saved in ESP32 NVS memory.");
}

void handlePins() {
  String body = server.arg("plain");
  if (body.length() > 200) {
    server.send(400, "text/plain", "Invalid GPIO data.");
    return;
  }
  // Store the submitted mapping as a configuration string.
  prefs.putString("pins", body);
  server.send(200, "text/plain", "GPIO plan saved. Pins remain inactive in this test.");
}

void handleWifiScan(){int n=WiFi.scanNetworks();String out="[";for(int i=0;i<n;i++){if(i)out+=",";String name=WiFi.SSID(i);name.replace("\\","");name.replace("\"","");out+="{\"ssid\":\""+name+"\",\"rssi\":"+String(WiFi.RSSI(i))+"}";}out+="]";server.send(200,"application/json",out);}
void handleWifiConnect(){String ssid=server.arg("ssid"),pass=server.arg("password");if(!ssid.length()){server.send(400,"text/plain","Choose a Wi-Fi network.");return;}prefs.putString("wifi_ssid",ssid);prefs.putString("wifi_pass",pass);WiFi.begin(ssid.c_str(),pass.c_str());unsigned long t=millis();while(WiFi.status()!=WL_CONNECTED&&millis()-t<15000)delay(250);if(WiFi.status()==WL_CONNECTED){MDNS.end();MDNS.begin("sesame-faris");server.send(200,"text/plain","Connected. Open http://sesame-faris.local");}else server.send(408,"text/plain","Could not connect. Check password or signal. Fallback access point remains available.");}
void handleNotFound() {
  server.send(404, "text/plain", "Not found");
}

void setup() {
  Serial.begin(115200);
  delay(400);
  prefs.begin("sesame-faris", false);

  String password = getPassword();
  WiFi.mode(WIFI_AP_STA);
  WiFi.setSleep(false);
  bool ok = WiFi.softAP(AP_NAME, password.c_str());
  String saved = prefs.getString("wifi_ssid", "");
  if(saved.length()) WiFi.begin(saved.c_str(), prefs.getString("wifi_pass", "").c_str());
  MDNS.begin("sesame-faris");

  Serial.println();
  Serial.println("===== SESAME FARIS =====");
  Serial.println(ok ? "Access point started" : "Access point failed");
  Serial.print("Wi-Fi: "); Serial.println(AP_NAME);
  Serial.print("Password: "); Serial.println(password);
  Serial.print("Dashboard: http://"); Serial.println(WiFi.softAPIP());
  Serial.println("Dashboard-only: servo outputs are disabled.");

  server.on("/", HTTP_GET, handleRoot);
  server.on("/robot-image", HTTP_GET, handleRobotImage);
  server.on("/api/heartbeat", HTTP_GET, handleHeartbeat);
  server.on("/api/animation", HTTP_POST, handleAnimation);
  server.on("/api/pins", HTTP_POST, handlePins);
  server.on("/api/wifi-scan", HTTP_GET, handleWifiScan);
  server.on("/api/wifi-connect", HTTP_POST, handleWifiConnect);
  server.onNotFound(handleNotFound);
  server.begin();
}

void loop() {
  server.handleClient();
  delay(2);
}