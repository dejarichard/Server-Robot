/*
   line_follower.ino
   Deja's sanitizer robot - automatic line following.

   BOARD:   Arduino Nano (Tools > Board > Arduino AVR Boards > Arduino Nano,
            Processor: ATmega328P (Old Bootloader) if the upload fails)
   LIBRARIES: none.

   THIS DOES NOTHING UNTIL THE RELAY BANK IS IN.
   Today the MDD10A is driven straight from the NodeMCU. This sketch is the
   Nano half of the auto/manual changeover: the Nano drives the same four
   MDD10A inputs (DIR_R, PWM_R, DIR_L, PWM_L) and the relays pick which board
   is connected. Without those relays, both boards push into the same pins.

   SENSORS: the 8-channel IR board, pins 2 to 9, as in your sketch.
   In your original code the sensor reads LOW when it is over the black line,
   so that is the default below. If it drives away from the line, change
   LINE_LEVEL to HIGH - that is the whole calibration.
*/

// ---------- pins, from your own sketch ----------
const int SENSOR_PIN[8] = {2, 3, 4, 5, 6, 7, 8, 9};   // S1 .. S8, left to right
const int DIR_R = 12;   // was IN_3 / IN_4, now one pin per side
const int DIR_L = 13;
const int PWM_R = 10;   // PWM-capable on the Nano
const int PWM_L = 11;

// ---------- tuning ----------
const int  LINE_LEVEL = LOW;     // LOW = sensor over the line
const int  BASE_SPEED = 620;     // 0..1023, the speed on a straight
const int  MAX_STEER  = 620;     // how hard it may swing at full error
const float KP        = 90.0;    // steer = error * KP
const int  MIN_PWM    = 260;     // under this the gear motors only hum
const unsigned long LOST_MS = 400;  // no sensor sees the line this long = stop

const int FWD_R = HIGH;
const int FWD_L = HIGH;

int  lastError = 0;
unsigned long lastSeenAt = 0;
bool running = false;

void setSide(int dirPin, int pwmPin, int fwd, int pwm) {
  if (pwm <= 0) { analogWrite(pwmPin, 0); return; }
  if (pwm > 1023) pwm = 1023;
  digitalWrite(dirPin, fwd);
  analogWrite(pwmPin, pwm);
}

// pwm 0 is the only thing that stops an MDD10A. Direction alone never does.
void motorsOff() {
  analogWrite(PWM_R, 0);
  analogWrite(PWM_L, 0);
  digitalWrite(DIR_R, LOW);
  digitalWrite(DIR_L, LOW);
  running = false;
}

void steer(int pwmLeft, int pwmRight) {
  // positive numbers mean "this side forwards", negative mean backwards
  setSide(DIR_L, PWM_L, pwmLeft  >= 0 ? FWD_L : (FWD_L == HIGH ? LOW : HIGH), abs(pwmLeft));
  setSide(DIR_R, PWM_R, pwmRight >= 0 ? FWD_R : (FWD_R == HIGH ? LOW : HIGH), abs(pwmRight));
  running = true;
}

void setup() {
  for (int i = 0; i < 8; i++) pinMode(SENSOR_PIN[i], INPUT);
  pinMode(DIR_R, OUTPUT); pinMode(PWM_R, OUTPUT);
  pinMode(DIR_L, OUTPUT); pinMode(PWM_L, OUTPUT);
  motorsOff();
  Serial.begin(9600);
  Serial.println("line follower ready");
  lastSeenAt = millis();
}

void loop() {
  // 1. read the eight sensors and turn them into one number: where is the line
  int sum = 0, seen = 0;
  for (int i = 0; i < 8; i++) {
    if (digitalRead(SENSOR_PIN[i]) == LINE_LEVEL) {
      sum += (i - 3) * 2 + 1;   // weights -7,-5,-3,-1, 1, 3, 5, 7
      seen++;
    }
  }

  // 2. nothing under the sensors
  if (seen == 0) {
    if (millis() - lastSeenAt > LOST_MS) {
      motorsOff();               // line lost: stop rather than run away
      return;
    }
    // short gap: keep doing what we were doing
    int steerAmt = (int)(lastError * KP);
    if (steerAmt >  MAX_STEER) steerAmt =  MAX_STEER;
    if (steerAmt < -MAX_STEER) steerAmt = -MAX_STEER;
    int l = BASE_SPEED + steerAmt;
    int r = BASE_SPEED - steerAmt;
    if (l > 0 && l < MIN_PWM) l = MIN_PWM;
    if (r > 0 && r < MIN_PWM) r = MIN_PWM;
    steer(l, r);
    return;
  }

  lastSeenAt = millis();

  // 3. average position of the sensors that see the line, -7 .. +7
  float error = (float)sum / (float)seen;
  lastError = (int)error;

  // 4. steer. error > 0 means the line is to the right, so the left wheel
  //    must run faster than the right one.
  int steerAmt = (int)(error * KP);
  if (steerAmt >  MAX_STEER) steerAmt =  MAX_STEER;
  if (steerAmt < -MAX_STEER) steerAmt = -MAX_STEER;

  int l = BASE_SPEED + steerAmt;
  int r = BASE_SPEED - steerAmt;

  // 5. never let a side sit in the dead band where it only buzzes
  if (l > 0 && l < MIN_PWM) l = MIN_PWM;
  if (r > 0 && r < MIN_PWM) r = MIN_PWM;
  if (l < 0 && l > -MIN_PWM) l = -MIN_PWM;
  if (r < 0 && r > -MIN_PWM) r = -MIN_PWM;

  steer(l, r);
}
