// irene_sky_official
#include <WiFi.h>
#include <WebServer.h>

// Enter your Wi-Fi network name below (example: "Irene Sky Internet")
const char* ssid = "YOUR_WIFI_NAME";

// Enter your Wi-Fi password below (example:12345)
const char* password = "YOUR_WIFI_PASSWORD";

WebServer server(80);

const int steeringPin = 34;
const int gasButton = 12;
const int brakeButton = 14;
const int turboButton = 27;
const int reverseButton = 13;

const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
<title>Irene Sky Racer</title>
<style>
* { box-sizing: border-box; font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; user-select: none; -webkit-tap-highlight-color: transparent; }
body { margin: 0; background: #0b0b10; color: #fff; overflow: hidden; text-align: center; }
canvas { display: block; margin: 0 auto; background: #1a1a24; position: absolute; top: 0; left: 0; z-index: 1; }

#garage {
position: fixed; top: 0; left: 0; width: 100%; height: 100vh;
background: rgba(10, 10, 15, 0.98); display: flex; flex-direction: column;
justify-content: flex-start; align-items: center; padding: 12px; overflow-y: auto; z-index: 100; pointer-events: auto;
}
.box { background: #1c1c28; padding: 10px; border-radius: 12px; margin: 6px 0; width: 100%; max-width: 420px; border: 1px solid #444; }
h1 { color: #ff007f; font-size: 22px; margin: 6px 0; text-shadow: 0 0 10px rgba(255,0,127,0.5); }
h2 { margin: 0 0 6px 0; color: #00ffcc; font-size: 13px; text-transform: uppercase; letter-spacing: 1px; }
.btn-group { display: flex; justify-content: center; gap: 8px; flex-wrap: wrap; }

input[type="text"] {
background: #252535; color: #fff; border: 2px solid #555; border-radius: 10px;
padding: 8px; font-size: 14px; width: 90%; max-width: 250px; margin: 5px 0 10px 0; text-align: center;
}
input[type="text"]:focus { border-color: #ff007f; outline: none; }

.selection-btn {
padding: 8px; border: 2px solid #555; border-radius: 10px;
background: #252535; color: #fff; font-weight: bold; cursor: pointer;
font-size: 11px; display: flex; flex-direction: column; align-items: center; gap: 4px;
width: 115px; transition: 0.2s; pointer-events: auto;
}
.selection-btn.active { border-color: #ff007f; background: #3a1c38; box-shadow: 0 0 12px rgba(255,0,127,0.6); }

.car-icon { width: 50px; height: 35px; background: #111; border: 1px solid; border-radius: 6px; }
.driver-icon { width: 40px; height: 40px; background: #111; border-radius: 50%; border: 1px solid; }

.swatch { width: 32px; height: 32px; border-radius: 50%; border: 3px solid #fff; cursor: pointer; pointer-events: auto; }
.swatch.active-swatch { border-color: #ff007f; transform: scale(1.15); box-shadow: 0 0 10px #ff007f; }

#startBtn {
margin: 15px 0 30px 0; padding: 14px 40px; font-size: 18px;
background: linear-gradient(135deg, #ff007f, #00ffcc); color: #000; border: none;
border-radius: 30px; font-weight: bold; cursor: pointer; pointer-events: auto;
box-shadow: 0 0 20px rgba(255,0,127,0.6); width: 85%; max-width: 280px;
}

#hud {
position: absolute; top: 10px; left: 0; width: 100%;
display: flex; justify-content: space-around; pointer-events: none;
font-size: 15px; font-weight: bold; text-shadow: 2px 2px 4px #000; z-index: 5;
}
.hud-pill { background: rgba(0,0,0,0.75); padding: 5px 10px; border-radius: 15px; border: 1px solid #555; }
#posDisplay { color: #ff007f; font-size: 17px; }
#speedDisplay { color: #00ffcc; }
</style>
</head>
<body>

<!-- GARAGE MENU -->
<div id="garage">
<h1>🎷 IRENE SKY RACER 🎷</h1>

<div class="box">
<h2>Player Name</h2>
<input type="text" id="playerNameInput" value="Irene Sky" placeholder="Enter your name">
</div>

<div class="box">
<h2>1. Choose City Track</h2>
<div class="btn-group" id="cityGroup">
<button class="selection-btn active" data-city="New York">🗽 New York</button>
<button class="selection-btn" data-city="Paris">🗼 Paris</button>
<button class="selection-btn" data-city="San Diego">☀️ San Diego</button>
</div>
</div>

<div class="box">
<h2>2. Choose Car (4 Options)</h2>
<div class="btn-group" id="brandGroup">
<button class="selection-btn active" data-brand="Ferrari" data-speed="270" data-handling="1.0">
<div class="car-icon" style="border-color:#ff1744;"><svg viewBox="0 0 50 35"><path d="M5,25 L15,12 L35,12 L45,25 Z" fill="#ff1744"/></svg></div>
Ferrari
</button>
<button class="selection-btn" data-brand="BMW" data-speed="240" data-handling="1.1">
<div class="car-icon" style="border-color:#00e5ff;"><svg viewBox="0 0 50 35"><path d="M5,25 L15,14 L35,14 L45,25 Z" fill="#00e5ff"/></svg></div>
BMW
</button>
<button class="selection-btn" data-brand="Lamborghini" data-speed="290" data-handling="0.9">
<div class="car-icon" style="border-color:#ffea00;"><svg viewBox="0 0 50 35"><path d="M8,26 L18,10 L32,10 L42,26 Z" fill="#ffea00"/></svg></div>
Lamborghini
</button>
<button class="selection-btn" data-brand="Porsche" data-speed="260" data-handling="1.15">
<div class="car-icon" style="border-color:#d500f9;"><svg viewBox="0 0 50 35"><path d="M6,25 L16,13 L34,13 L44,25 Z" fill="#d500f9"/></svg></div>
Porsche
</button>
</div>
</div>

<div class="box">
<h2>3. Paint Color</h2>
<div class="btn-group" id="colorGroup">
<div class="swatch active-swatch" style="background:#ff1744;" data-color="#ff1744"></div>
<div class="swatch" style="background:#00e5ff;" data-color="#00e5ff"></div>
<div class="swatch" style="background:#ffea00;" data-color="#ffea00"></div>
<div class="swatch" style="background:#76ff03;" data-color="#76ff03"></div>
<div class="swatch" style="background:#d500f9;" data-color="#d500f9"></div>
</div>
</div>

<div class="box">
<h2>4. Select Anime Driver</h2>
<div class="btn-group" id="driverGroup">
<button class="selection-btn active" data-driver="Pink Visor Girl">
<div class="driver-icon" style="border-color:#ff1493; background:#ff1493;"><svg viewBox="0 0 40 40"><circle cx="20" cy="18" r="8" fill="#fff"/><circle cx="17" cy="17" r="2" fill="#00ffff"/><circle cx="23" cy="17" r="2" fill="#00ffff"/></svg></div>
Pink Visor Girl
</button>
<button class="selection-btn" data-driver="Dark Hair Guy">
<div class="driver-icon" style="border-color:#2b2b3d; background:#2b2b3d;"><svg viewBox="0 0 40 40"><path d="M10,20 Q20,8 30,20 Z" fill="#111"/><circle cx="16" cy="22" r="2" fill="#ff0"/><circle cx="24" cy="22" r="2" fill="#ff0"/></svg></div>
Dark Hair Guy
</button>
<button class="selection-btn" data-driver="Helmet Ace">
<div class="driver-icon" style="border-color:#008b8b; background:#008b8b;"><svg viewBox="0 0 40 40"><rect x="10" y="14" width="20" height="12" rx="4" fill="#fff"/><rect x="14" y="16" width="12" height="6" fill="#111"/></svg></div>
Helmet Ace
</button>
</div>
</div>

<button id="startBtn">START RACE 🏁</button>
</div>

<!-- LIVE RACE HUD -->
<div id="hud" style="display:none;">
<div class="hud-pill" id="posDisplay">10th/10</div>
<div class="hud-pill" id="cityTag">New York</div>
<div class="hud-pill" id="speedDisplay">0 km/h</div>
</div>

<canvas id="gameCanvas"></canvas>

<script>
const canvas = document.getElementById('gameCanvas');
const ctx = canvas.getContext('2d');
canvas.width = window.innerWidth;
canvas.height = window.innerHeight;

let cityName = 'New York';
let carBrand = 'Ferrari';
let maxSpeedKmh = 270;
let handling = 1.0;
let carColor = '#ff1744';
let driverName = 'Pink Visor Girl';
let playerName = 'Irene Sky';
let gameRunning = false;

// --- BUTTON EVENT LISTENERS ---
document.querySelectorAll('#cityGroup .selection-btn').forEach(btn => {
btn.addEventListener('click', () => {
document.querySelectorAll('#cityGroup .selection-btn').forEach(b => b.classList.remove('active'));
btn.classList.add('active');
cityName = btn.getAttribute('data-city');
});
});

document.querySelectorAll('#brandGroup .selection-btn').forEach(btn => {
btn.addEventListener('click', () => {
document.querySelectorAll('#brandGroup .selection-btn').forEach(b => b.classList.remove('active'));
btn.classList.add('active');
carBrand = btn.getAttribute('data-brand');
maxSpeedKmh = parseFloat(btn.getAttribute('data-speed'));
handling = parseFloat(btn.getAttribute('data-handling'));
});
});

document.querySelectorAll('#colorGroup .swatch').forEach(swatch => {
swatch.addEventListener('click', () => {
document.querySelectorAll('#colorGroup .swatch').forEach(s => s.classList.remove('active-swatch'));
swatch.classList.add('active-swatch');
carColor = swatch.getAttribute('data-color');
});
});

document.querySelectorAll('#driverGroup .selection-btn').forEach(btn => {
btn.addEventListener('click', () => {
document.querySelectorAll('#driverGroup .selection-btn').forEach(b => b.classList.remove('active'));
btn.classList.add('active');
driverName = btn.getAttribute('data-driver');
});
});

document.getElementById('startBtn').addEventListener('click', () => {
let pInput = document.getElementById('playerNameInput').value.trim();
if (pInput !== "") playerName = pInput;
startGame();
});

// --- AUDIO & SMOOTH JAZZ MUSIC ENGINE ---
let audioCtx, engineOsc, engineGain, brakeOsc, brakeGain, turboNoise, turboFilter, turboGain;

function initAudio() {
audioCtx = new (window.AudioContext || window.webkitAudioContext)();
if (audioCtx.state === 'suspended') {
audioCtx.resume();
}

// Engine Rev ("brrrnnnn")
engineOsc = audioCtx.createOscillator();
engineGain = audioCtx.createGain();
engineOsc.type = 'sawtooth';
engineOsc.frequency.value = 55;
engineGain.gain.value = 0.05;
engineOsc.connect(engineGain);
engineGain.connect(audioCtx.destination);
engineOsc.start();

// Brake Screech ("shreech")
brakeOsc = audioCtx.createOscillator();
brakeGain = audioCtx.createGain();
brakeOsc.type = 'triangle';
brakeOsc.frequency.value = 2100;
brakeGain.gain.value = 0.0;
brakeOsc.connect(brakeGain);
brakeGain.connect(audioCtx.destination);
brakeOsc.start();

// Turbo Whoosh ("shooosh")
const bufferSize = audioCtx.sampleRate * 2;
const noiseBuffer = audioCtx.createBuffer(1, bufferSize, audioCtx.sampleRate);
const output = noiseBuffer.getChannelData(0);
for (let i = 0; i < bufferSize; i++) output[i] = Math.random() * 2 - 1;

turboNoise = audioCtx.createBufferSource();
turboNoise.buffer = noiseBuffer;
turboNoise.loop = true;

turboFilter = audioCtx.createBiquadFilter();
turboFilter.type = 'bandpass';
turboFilter.frequency.value = 800;

turboGain = audioCtx.createGain();
turboGain.gain.value = 0.0;

turboNoise.connect(turboFilter);
turboFilter.connect(turboGain);
turboGain.connect(audioCtx.destination);
turboNoise.start();

playSmoothJazz();
}

// Smooth Cool Jazz Chord Arpeggio Loop
function playSmoothJazz() {
const jazzNotes = [261.63, 293.66, 329.63, 392.00, 440.00, 523.25];
setInterval(() => {
if (!gameRunning || !audioCtx) return;
let jOsc = audioCtx.createOscillator();
let jGain = audioCtx.createGain();
jOsc.type = 'sine';
jOsc.frequency.value = jazzNotes[Math.floor(Math.random() * jazzNotes.length)];
jGain.gain.setValueAtTime(0.04, audioCtx.currentTime);
jGain.gain.exponentialRampToValueAtTime(0.0001, audioCtx.currentTime + 0.4);
jOsc.connect(jGain);
jGain.connect(audioCtx.destination);
jOsc.start();
jOsc.stop(audioCtx.currentTime + 0.45);
}, 300);
}

let hw = { steering: 2048, gas: 1, brake: 1, turbo: 1, reverse: 1 };

setInterval(() => {
if (!gameRunning) return;
fetch('/readings').then(r => r.json()).then(data => { hw = data; }).catch(() => {});
}, 50);

let roadCenter = canvas.width / 2;
let roadWidth = 140;
let player = { x: roadCenter, y: canvas.height - 140, speed: 0, distance: 0 };

// Rivals with distinct target speeds (100 to 300 km/h) + proximity radar & turbo boosters
let rivals = [];
const rivalColors = ['#00bcd4', '#ff9800', '#9c27b0', '#76ff03', '#e91e63', '#00e5ff', '#ffea00', '#ab47bc', '#26a69a'];
const rivalSpeeds = [100, 150, 185, 215, 240, 260, 278, 290, 300];
const initialGaps = [45, 75, 110, 145, 18, -12, 32, 62, 95];

for (let i = 0; i < 9; i++) {
let side = (i % 2 === 0) ? -1 : 1;
let spd = rivalSpeeds[i];
rivals.push({
name: 'Rival ' + (i + 1) + ' (' + spd + ')',
targetCruise: spd,
sidePref: side,
x: roadCenter + side * (25 + (i % 3) * 32),
y: canvas.height - 140,
speed: spd * 0.6,
distance: initialGaps[i],
color: rivalColors[i],
canBoost: (spd >= 215),
boostTimer: 0,
boostCooldown: 55 + i * 20,
steerTimer: 18 + i * 10,
steerDir: side
});
}

let ramps = [{ z: 500 }, { z: 1200 }, { z: 2000 }, { z: 2900 }, { z: 3800 }];

function startGame() {
initAudio();
document.getElementById('garage').style.display = 'none';
document.getElementById('hud').style.display = 'flex';
document.getElementById('cityTag').innerText = cityName;
gameRunning = true;
requestAnimationFrame(gameLoop);
}

function drawCar(x, y, color, label, isTurbo) {
if (isTurbo) {
ctx.fillStyle = '#ff007f';
ctx.beginPath();
ctx.moveTo(x - 10, y + 35);
ctx.lineTo(x + 10, y + 35);
ctx.lineTo(x, y + 72 + Math.random() * 22);
ctx.fill();
}
ctx.fillStyle = color;
ctx.fillRect(x - 20, y - 35, 40, 70);
ctx.fillStyle = '#111';
ctx.fillRect(x - 15, y - 15, 30, 18);
ctx.fillStyle = '#fff';
ctx.font = '11px Arial';
ctx.textAlign = 'center';
ctx.fillText(label, x, y - 42);
}

let roadOffset = 0;

function gameLoop() {
if (!gameRunning) return;

roadCenter = canvas.width / 2;

let isGas = hw.gas === 0;
let isBrake = hw.brake === 0;
let isTurbo = hw.turbo === 0;
let isReverse = hw.reverse === 0;

let playerTopKmh = Math.max(maxSpeedKmh, 304);
let currentMax = isTurbo ? playerTopKmh * 1.25 : playerTopKmh;

if (isReverse) {
player.speed -= 0.6;
player.speed = Math.max(-40, player.speed);
} else if (isTurbo && player.speed > 10) {
player.speed += 2.2;
} else if (isGas) {
player.speed += 1.05;
} else {
player.speed *= 0.98;
}

if (isBrake && player.speed > 0) {
player.speed -= 2.5;
}

if (!isReverse) {
player.speed = Math.max(0, Math.min(player.speed, currentMax));
}

player.distance += player.speed * 0.1;

// Steering movement with fixed still camera view
let steerNorm = (hw.steering - 2048) / 2048;
if (Math.abs(steerNorm) > 0.08 && Math.abs(player.speed) > 2) {
player.x += steerNorm * 7 * handling * (player.speed < 0 ? -1 : 1);
}

player.x = Math.max(roadCenter - roadWidth, Math.min(roadCenter + roadWidth, player.x));

if (audioCtx) {
engineOsc.frequency.setTargetAtTime(55 + (Math.abs(player.speed) * 1.1), audioCtx.currentTime, 0.05);

if (isTurbo && player.speed > 20) {
turboGain.gain.setTargetAtTime(0.3, audioCtx.currentTime, 0.05);
turboFilter.frequency.setTargetAtTime(1500, audioCtx.currentTime, 0.1);
} else {
turboGain.gain.setTargetAtTime(0.0, audioCtx.currentTime, 0.08);
}

if (isBrake && player.speed > 40) {
brakeGain.gain.setTargetAtTime(0.15, audioCtx.currentTime, 0.02);
brakeOsc.frequency.setValueAtTime(2000 + Math.random() * 300, audioCtx.currentTime);
} else {
brakeGain.gain.setTargetAtTime(0.0, audioCtx.currentTime, 0.05);
}
}

ctx.clearRect(0, 0, canvas.width, canvas.height);

// Still city background skyline
ctx.fillStyle = cityName === 'Paris' ? '#2a1a2e' : cityName === 'San Diego' ? '#1a2a3a' : '#151522';
ctx.fillRect(0, 0, canvas.width, canvas.height / 2);

ctx.fillStyle = '#0d0d14';
let buildingOffset = (-player.distance * 0.2) % 200;
for (let i = -2; i < 15; i++) {
let bx = i * 120 + buildingOffset;
ctx.fillRect(bx, canvas.height / 2 - 120, 90, 140);
ctx.fillStyle = '#ffea00';
ctx.fillRect(bx + 15, canvas.height / 2 - 90, 15, 20);
ctx.fillRect(bx + 55, canvas.height / 2 - 90, 15, 20);
ctx.fillStyle = '#0d0d14';
}

roadOffset = (roadOffset + player.speed * 0.15) % 80;

// Fixed straight road perspective
ctx.fillStyle = '#2c2c35';
ctx.beginPath();
ctx.moveTo(roadCenter - 180, canvas.height);
ctx.lineTo(roadCenter + 180, canvas.height);
ctx.lineTo(roadCenter + 50, 0);
ctx.lineTo(roadCenter - 50, 0);
ctx.fill();

ctx.strokeStyle = '#fff';
ctx.lineWidth = 4;
ctx.setLineDash([30, 30]);
ctx.lineDashOffset = -roadOffset;
ctx.beginPath();
ctx.moveTo(roadCenter, canvas.height);
ctx.lineTo(roadCenter, 0);
ctx.stroke();
ctx.setLineDash([]);

// Speed Boost Ramps
ramps.forEach(ramp => {
let distDiff = ramp.z - (player.distance % 4000);
if (distDiff > 0 && distDiff < 600) {
let ry = canvas.height - (distDiff * 1.2);
let rw = 120 - (distDiff * 0.1);
ctx.fillStyle = '#ff9800';
ctx.fillRect(roadCenter - rw / 2, ry, rw, 15);
ctx.fillStyle = '#fff';
ctx.font = '10px Arial';
ctx.fillText('⚡ BOOST RAMP', roadCenter, ry + 11);

if (distDiff < 40 && Math.abs(player.x - roadCenter) < 60) {
player.speed += 15;
}
}
});

let standings = [{ name: playerName, dist: player.distance }];
let nowSec = Date.now() / 1000;

rivals.forEach((r, idx) => {
// Turbo boosters for high-tier rivals
if (r.canBoost) {
if (r.boostTimer > 0) {
r.boostTimer--;
} else if (r.boostCooldown > 0) {
r.boostCooldown--;
} else if (Math.abs(r.distance - player.distance) < 180 && Math.random() < 0.08) {
r.boostTimer = 50;
r.boostCooldown = 100 + idx * 15;
}
}

// Each rival holds its assigned speed plus boost surge
let boostBonus = r.boostTimer > 0 ? 45 : 0;
let wave = Math.sin(nowSec * (1.4 + idx * 0.15) + idx) * 6;
let targetSpeed = r.targetCruise + boostBonus + wave;

r.speed += (targetSpeed - r.speed) * 0.08;
r.distance += r.speed * 0.1;

// Recycle traffic so obstacles stay in action
if (r.distance < player.distance - 140) {
r.distance = player.distance + 210 + Math.random() * 90;
r.x = roadCenter + (Math.random() * 2 - 1) * (roadWidth - 20);
} else if (r.distance > player.distance + 360) {
r.distance = player.distance + 240 + (idx % 3) * 35;
}

// Proximity sensor: reacts to player position and shifts left/right
r.steerTimer--;
if (r.steerTimer <= 0) {
r.steerTimer = 18 + Math.floor(Math.random() * 24);
let dxToPlayer = player.x - r.x;
let dyToPlayer = r.distance - player.distance;

if (dyToPlayer > 0 && dyToPlayer < 85 && Math.abs(dxToPlayer) < 65) {
r.steerDir = (dxToPlayer > 0) ? 1 : -1;
} else if (Math.abs(dyToPlayer) <= 35 && Math.abs(dxToPlayer) < 55) {
r.steerDir = (player.x > roadCenter) ? -1 : 1;
} else {
r.steerDir = (Math.random() < 0.5) ? -1 : 1;
}
}

let targetX = r.x + r.steerDir * 3.5;

// Prevent rivals from overlapping directly on top of one another
rivals.forEach((other, j) => {
if (idx === j) return;
let dDist = Math.abs(r.distance - other.distance);
let dX = r.x - other.x;
if (dDist < 22 && Math.abs(dX) < 32) {
targetX += (dX >= 0 ? 2.8 : -2.8);
}
});

r.x += (targetX - r.x) * 0.16;
r.x = Math.max(roadCenter - roadWidth + 15, Math.min(roadCenter + roadWidth - 15, r.x));

standings.push({ name: r.name, dist: r.distance });

let relativeY = player.y - (r.distance - player.distance) * 2.5;
if (relativeY > -100 && relativeY < canvas.height + 100) {
drawCar(r.x, relativeY, r.color, r.name, r.boostTimer > 0);
}
});

standings.sort((a, b) => b.dist - a.dist);
let myRank = standings.findIndex(s => s.name === playerName) + 1;

// Draw player's car with custom input player name
drawCar(player.x, player.y, carColor, playerName, isTurbo && player.speed > 20);
document.getElementById('speedDisplay').innerText = `${Math.round(Math.abs(player.speed))} km/h${player.speed < 0 ? ' (REV)' : ''}`;
document.getElementById('posDisplay').innerText = `${myRank}th / 10`;

requestAnimationFrame(gameLoop);
}
</script>
</body>
</html>
)rawliteral";

void handleRoot() {
server.send_P(200, "text/html", HTML_PAGE);
}

void handleReadings() {
String json = "{";
json += "\"steering\": " + String(analogRead(steeringPin)) + ",";
json += "\"gas\":" + String(digitalRead(gasButton)) + ",";
json += "\"brake\":" + String(digitalRead(brakeButton)) + ",";
json += "\"turbo\":" + String(digitalRead(turboButton)) + ",";
json += "\"reverse\":" + String(digitalRead(reverseButton));
json += "}";
server.send(200, "application/json", json);
}

void setup() {
Serial.begin(115200);
pinMode(gasButton, INPUT_PULLUP);
pinMode(brakeButton, INPUT_PULLUP);
pinMode(turboButton, INPUT_PULLUP);
pinMode(reverseButton, INPUT_PULLUP);

WiFi.begin(ssid, password);
Serial.print("Connecting to Wi-Fi");
while (WiFi.status() != WL_CONNECTED) {
delay(500);
Serial.print(".");
}
Serial.println();
Serial.println("Connected successfully!");
Serial.print("Open your phone browser to: http://");
Serial.println(WiFi.localIP());

server.on("/", handleRoot);
server.on("/readings", handleReadings);
server.begin();
}

void loop() {
server.handleClient();
}
// irene_sky_official
