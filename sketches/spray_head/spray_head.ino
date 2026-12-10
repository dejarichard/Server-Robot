/*
   spray_head.ino
   Deja's sanitizer robot - the spray head on its own board.

   BOARD:   Arduino Nano or Uno
   LIBRARIES: none.

   This is your head_robo.txt, rebuilt so it does not freeze the board.
   Your version used delay(1500), delay(3100), delay(1100), which blocks
   everything else for nearly six seconds. This one runs the same three
   timings as a timer, so the sensor keeps being watched and the board can
   still do other work.

   NOT ON THE ROBOT YET: today the spray is a single relay off the NodeMCU
   (D8, in robot_manual_drive.ino). Use this sketch when you add the small
   head board.

   WHAT IT DOES
   Sensor on pin 3 goes HIGH  ->  enable relay on pin 11 goes on
                              ->  spray relay on pin 10 pulses: on 1.5 s,
                                  off 3.1 s, on 1.1 s
                              ->  both off, then a 3 s rest before it can
                                  fire again
*/

// ---------- pins, from your head_robo sketch ----------
const int SENSOR_PIN = 3;    // sensor input
const int RELAY_SPRAY = 10;  // your "Relay"
const int RELAY_ENABLE = 11; // your "Relay1"

// ---------- relay polarity ----------
// Most blue relay modules are active-low: LOW turns the relay ON.
// If yours clicks the wrong way round, swap these two.
const int RELAY_ON  = HIGH;
const int RELAY_OFF = LOW;

// ---------- timings, copied from your sketch ----------
const unsigned long T1 = 1500;   // spray on
const unsigned long T2 = 3100;   // spray off
const unsigned long T3 = 1100;   // spray on again
const unsigned long REST_MS = 3000;  // my addition: rest before retrigger
const unsigned long DEBOUNCE_MS = 30;

// ---------- state ----------
enum Phase { IDLE, ON1, OFF2, ON3, REST };
Phase phase = IDLE;
unsigned long phaseStart = 0;
bool lastRaw = false;
unsigned long lastRawChange = 0;

void relay(int pin, bool on) { digitalWrite(pin, on ? RELAY_ON : RELAY_OFF); }

void allOff() {
  relay(RELAY_SPRAY, false);
  relay(RELAY_ENABLE, false);
}

void setup() {
  pinMode(SENSOR_PIN, INPUT);
  pinMode(RELAY_SPRAY, OUTPUT);
  pinMode(RELAY_ENABLE, OUTPUT);
  allOff();
  Serial.begin(9600);
  Serial.println("spray head ready");
  phaseStart = millis();
}

void loop() {
  unsigned long now = millis();
  bool raw = (digitalRead(SENSOR_PIN) == HIGH);

  // debounce the sensor so a flaky wire does not spray twice
  if (raw != lastRaw) {
    lastRaw = raw;
    lastRawChange = now;
  }
  bool trigger = lastRaw && (now - lastRawChange > DEBOUNCE_MS);

  switch (phase) {
    case IDLE:
      if (trigger) {
        relay(RELAY_ENABLE, true);
        relay(RELAY_SPRAY, true);
        phase = ON1; phaseStart = now;
        Serial.println("spray: phase 1");
      }
      break;

    case ON1:
      if (now - phaseStart >= T1) {
        relay(RELAY_SPRAY, false);
        phase = OFF2; phaseStart = now;
        Serial.println("spray: phase 2");
      }
      break;

    case OFF2:
      if (now - phaseStart >= T2) {
        relay(RELAY_SPRAY, true);
        phase = ON3; phaseStart = now;
        Serial.println("spray: phase 3");
      }
      break;

    case ON3:
      if (now - phaseStart >= T3) {
        allOff();
        phase = REST; phaseStart = now;
        Serial.println("spray: done");
      }
      break;

    case REST:
      if (now - phaseStart >= REST_MS) phase = IDLE;
      break;
  }
}
