/*
   robot_manual_drive.ino
   Deja's sanitizer robot - manual drive from the phone, plus the spray.

   BOARD:   NodeMCU 1.0 (ESP-12E Module)
            Tools > Board > ESP8266 Boards > NodeMCU 1.0 (ESP-12E Module)
   UPLOAD:  115200
   LIBRARIES: none. Everything below ships with the ESP8266 board package.

   WHAT IT DOES
   - The board joins your WiFi and serves a small control page.
   - Open the address printed in the Serial Monitor, or http://robot.local
     in your phone browser. No app, no account, no token.
   - Hold a direction button to drive, let go to stop.
   - Watchdog: if the phone stops sending for 0.8 s (WiFi drop, browser in
     the background, app closed), the motors stop by themselves.

   BEFORE YOU POWER THE MOTORS
   - Wheels off the ground for the first test.
   - A switch on the battery positive line that you can reach.
   - "Stop" here means PWM = 0. On the MDD10A the DIR pin alone never stops
     a motor; only PWM going low turns the outputs off.
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>

// ============================================================
// 1. FILL THESE TWO IN - nothing else is required
// ============================================================
const char* WIFI_NAME = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

// ============================================================
// 2. PIN MAP - this is the map from your own sketch
// ============================================================
// Two direction pins now, not four: the MDD10A takes one DIR and one PWM
// per channel. Right side = channel A, left side = channel B.
#define DIR_R   D1     // right side direction  (was IN_1 / IN_2)
#define DIR_L   D2     // left side direction   (was IN_3 / IN_4)
#define PWM_R   D5     // right side speed      (was En_A)
#define PWM_L   D6     // left side speed       (was En_B)
#define SPRAY   D8     // spray relay
#define BRAKE   D7     // brake relay - NOT WIRED YET, see the notes
#define AUTO    D0     // manual/auto select - NOT WIRED YET, see the notes
// Horn (D9 in your sketch) is left out on purpose: D9 is the serial RX pin
// and the horn is not on the robot. Add it later on D4 if you want it.

// ============================================================
// 3. DIRECTION - flip a single value here if one side runs backwards
// ============================================================
// If a side drives the wrong way, change its HIGH to LOW (or LOW to HIGH).
// Do it for one side at a time, wheels off the ground.
#define FWD_R   HIGH
#define FWD_L   HIGH
#define SPRAY_ON  HIGH   // flip to LOW if your relay board is active-low
#define BRAKE_ON  HIGH
#define AUTO_ON   HIGH

// ============================================================
// 4. TUNING
// ============================================================
const unsigned long WATCHDOG_MS = 800;   // silence from the phone before stop
const int PWM_MAX = 1023;                // ESP8266 analogWrite range

// ============================================================
// 5. STATE
// ============================================================
ESP8266WebServer server(80);

bool moving = false;                     // are we commanding the motors
unsigned long lastCmdAt = 0;             // when the last command arrived
int  sprayState = 0;                     // 0 off, 1 on
int  autoState  = 0;                     // 0 manual, 1 auto

// ============================================================
// 6. THE CONTROL PAGE (one file, lives in the board's flash)
// ============================================================
const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>Robot</title>
<style>
 body{margin:0;font-family:-apple-system,system-ui,sans-serif;background:#111;color:#eee;
      display:flex;flex-direction:column;align-items:center;padding:16px;gap:14px;
      -webkit-user-select:none;user-select:none}
 .pad{display:grid;grid-template-columns:repeat(3,84px);grid-template-rows:84px 84px 84px;gap:8px}
 button{font-size:26px;border:0;border-radius:14px;background:#2c2c2e;color:#eee;
        touch-action:none;-webkit-tap-highlight-color:transparent}
 button:active{background:#3a3a3c}
 .stop{background:#c0392b;font-size:18px}
 .wide{width:100%;max-width:340px;font-size:17px;padding:16px;border-radius:14px}
 label{width:100%;max-width:340px;font-size:16px;display:flex;flex-direction:column;gap:8px}
 input[type=range]{width:100%}
 #msg{font-size:14px;color:#888}
</style></head><body>

<div class="pad">
  <span></span><button data-m="f">&#9650;</button><span></span>
  <button data-m="l">&#9664;</button><button class="stop" data-m="s">STOP</button><button data-m="r">&#9654;</button>
  <span></span><button data-m="b">&#9660;</button><span></span>
</div>

<label>Speed <b id="sv">60</b>%
  <input id="sp" type="range" min="20" max="100" value="60">
</label>

<button class="wide" id="spray">Spray: off</button>
<button class="wide" id="auto">Mode: manual</button>
<div id="msg">hold a button to drive</div>

<script>
var cmd='s', speed=60, spray=0, auto=0, beat=null;
var sp=document.getElementById('sp');
var sv=document.getElementById('sv');

function pwm(){ return Math.round(speed*10.23); }
function send(){
  fetch('/cmd?m='+cmd+'&s='+pwm()+'&p='+spray+'&a='+auto).catch(function(){});
}
function startBeat(){ if(!beat) beat=setInterval(send,250); }
function stopBeat(){ if(beat){ clearInterval(beat); beat=null; } }

document.querySelectorAll('[data-m]').forEach(function(b){
  var m=b.getAttribute('data-m');
  b.addEventListener('pointerdown',function(e){
    e.preventDefault(); cmd=m; send();
    if(m==='s'){ stopBeat(); } else { startBeat(); }
  });
  b.addEventListener('pointerup',function(e){
    e.preventDefault(); cmd='s'; send(); stopBeat();
  });
  b.addEventListener('pointerleave',function(){
    if(cmd!=='s'){ cmd='s'; send(); stopBeat(); }
  });
  b.addEventListener('pointercancel',function(){
    cmd='s'; send(); stopBeat();
  });
});

sp.addEventListener('input',function(){ speed=Number(sp.value); sv.textContent=speed; send(); });

document.getElementById('spray').addEventListener('click',function(){
  spray = spray ? 0 : 1;
  this.textContent = 'Spray: ' + (spray ? 'on' : 'off');
  send();
});

document.getElementById('auto').addEventListener('click',function(){
  auto = auto ? 0 : 1;
  this.textContent = 'Mode: ' + (auto ? 'auto' : 'manual');
  send();
});

setInterval(function(){
  document.getElementById('msg').textContent = (cmd==='s' ? 'stopped' : 'driving') + ' | speed ' + speed + '%';
},500);
</script></body></html>
)rawliteral";

// ============================================================
// 7. MOTOR HELPERS
// ============================================================
// One place decides how a side moves. pwm 0 always means off, on this
// driver, whatever the direction pin says.
void setSide(int dirPin, int pwmPin, int forwardLevel, int pwm) {
  digitalWrite(dirPin, forwardLevel);
  analogWrite(pwmPin, pwm);
}

// Right turn = right side backwards, left side forwards. Skid steer.
void drive(int cmdR, int cmdL, int pwm) {
  if (pwm <= 0) { moving = false; return; }
  setSide(DIR_R, PWM_R, cmdR, pwm);
  setSide(DIR_L, PWM_L, cmdL, pwm);
  moving = true;
}

void motorsOff() {
  analogWrite(PWM_R, 0);      // this is the line that actually stops it
  analogWrite(PWM_L, 0);
  digitalWrite(DIR_R, LOW);
  digitalWrite(DIR_L, LOW);
  moving = false;
}

int other(int level) { return level == HIGH ? LOW : HIGH; }

// ============================================================
// 8. THE /cmd ENDPOINT - the page calls this about 4 times a second
// ============================================================
void handleCmd() {
  String m = server.arg("m");
  int s = server.arg("s").toInt();
  if (s < 0) s = 0;
  if (s > PWM_MAX) s = PWM_MAX;

  if (m == "f")      drive(FWD_R, FWD_L, s);
  else if (m == "b") drive(other(FWD_R), other(FWD_L), s);
  else if (m == "r") drive(other(FWD_R), FWD_L, s);
  else if (m == "l") drive(FWD_R, other(FWD_L), s);
  else               motorsOff();

  sprayState = server.arg("p").toInt();
  digitalWrite(SPRAY, sprayState ? SPRAY_ON : !SPRAY_ON);

  autoState = server.arg("a").toInt();
  digitalWrite(AUTO, autoState ? AUTO_ON : !AUTO_ON);

  lastCmdAt = millis();
  server.send(200, "text/plain", "ok");
}

void handleRoot() {
  server.send_P(200, "text/html", PAGE);
}

// ============================================================
// 9. SETUP
// ============================================================
void setup() {
  Serial.begin(115200);
  delay(200);

  pinMode(DIR_R, OUTPUT);  pinMode(PWM_R, OUTPUT);
  pinMode(DIR_L, OUTPUT);  pinMode(PWM_L, OUTPUT);
  pinMode(SPRAY, OUTPUT);  pinMode(BRAKE, OUTPUT);
  pinMode(AUTO, OUTPUT);

  motorsOff();
  digitalWrite(SPRAY, !SPRAY_ON);   // spray off
  digitalWrite(BRAKE, !BRAKE_ON);   // brake off (not wired yet)
  digitalWrite(AUTO, !AUTO_ON);     // manual

  analogWriteRange(PWM_MAX);

  Serial.println();
  Serial.print("Joining ");
  Serial.println(WIFI_NAME);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASS);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(300);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Open this in your phone browser: http://");
    Serial.println(WiFi.localIP());
    MDNS.begin("robot");
    Serial.println("or http://robot.local");
  } else {
    Serial.println("No WiFi. Check the name and password, and that it is a 2.4 GHz network.");
  }

  server.on("/", handleRoot);
  server.on("/cmd", handleCmd);
  server.begin();
}

// ============================================================
// 10. LOOP - three jobs, nothing blocking
// ============================================================
void loop() {
  server.handleClient();
  MDNS.update();

  // Job 1: the watchdog. No packet for 0.8 s means the phone is gone.
  if (moving && millis() - lastCmdAt > WATCHDOG_MS) {
    motorsOff();
    Serial.println("watchdog: motors off");
  }

  // Job 2: WiFi dropped on its own - stop and try to come back.
  if (WiFi.status() != WL_CONNECTED) {
    if (moving) motorsOff();
    static unsigned long lastTry = 0;
    if (millis() - lastTry > 5000) {
      lastTry = millis();
      WiFi.begin(WIFI_NAME, WIFI_PASS);
    }
  }
}
