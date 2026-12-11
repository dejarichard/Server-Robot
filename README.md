# Server-Robot

**Sanitizer robot · روبوت التعقيم**

A Wi-Fi controlled four-wheel robot that follows a line on its own and sprays sanitizer when its sensor sees something in front of it. Built from a YouTube project, rewired around a Cytron MDD10A.

روبوت بأربع عجلات يُقاد عبر الواي فاي، يتبع خطًا مرسومًا على الأرض بمفرده، ويرشّ المعقّم عندما يرى حساسه شيئًا أمامه. مبني من مشروع على يوتيوب، وأُعيد توصيله حول داريفر Cytron MDD10A.

## Photos · صور

![The chassis from below: four motors, the sensor board and the wiring](photos/1-chassis-underside.jpg)

![The electronics bay: NodeMCU, MDD10A and the buck converter](photos/2-electronics-bay.jpg)

![The NodeMCU on its terminal block, with the driver behind](photos/3-node-and-driver.jpg)

من الأسفل: المحركات الأربعة ولوحة الحساسات والأسلاك. ثم حجرة الإلكترونيات: اللوحة والداريفر والمحوّل. ثم اللوحة على قاعدتها الخضراء.

| | |
|---|---|
| **Status** | Manual drive sketch compiles but has not been tested on the robot yet. Auto mode needs a Nano and a relay bank. · كود القيادة اليدوية يُترجم بنجاح لكنه لم يُختبر على الروبوت بعد. الوضع التلقائي يحتاج Arduino Nano ولوحة ريلاي. |
| **Board** | NodeMCU 1.0 (ESP8266) · نود إم سي يو |
| **Driver** | Cytron MDD10A, one DIR + one PWM per side · داريفر بمدخل اتجاه ومدخل سرعة لكل جهة |
| **Motors** | 4 × 12 V gear motors, two per driver channel · أربعة محركات 12 فولت، اثنان على كل قناة |
| **Power** | 12 V battery, buck converter set to 5 V for the NodeMCU · بطارية 12 فولت، ومحوّل خافض إلى 5 فولت للوحة |

---

## What is in the robot · مكوّنات الروبوت

| # | Part · القطعة | What it does | ما وظيفته |
|---|---|---|---|
| 1 | 12 V battery · البطارية | The only power source. Motors and spray run from it directly. | مصدر الطاقة الوحيد. المحركات والرشّاش تعمل منه مباشرة. |
| 2 | Green terminal block · القاعدة الخضراء | Power distribution. One screw per wire, so battery, buck converter and driver all meet here. | توزيع الطاقة. كل سلك في مسمار، فتلتقي البطارية والمحوّل والداريفر هنا. |
| 3 | Buck converter · محوّل خافض | Takes 12 V down to 5 V for the NodeMCU. Set it to 5.0 V before you connect the board. | يخفض 12 فولت إلى 5 فولت للوحة. اضبطه على 5.0 قبل التوصيل. |
| 4 | NodeMCU (ESP8266) · لوحة التحكم | The brain. Joins WiFi, serves the control page, sets direction and speed on the driver. | العقل. يتصل بالواي فاي، ويعرض صفحة التحكم، ويحدد الاتجاه والسرعة للداريفر. |
| 5 | Cytron MDD10A · الداريفر | One channel per side. Each channel takes a DIR pin and a PWM pin. PWM low means outputs off. | قناة لكل جهة، ولكل قناة طرف اتجاه وطرف سرعة. إشارة السرعة صفر تعني إيقاف الخرج. |
| 6 | 4 × 12 V gear motors · المحركات | Two per channel, wired in parallel per side. Four wheel drive, so every turn is a skid. | اثنان على كل قناة، موصولان على التوازي. دفع رباعي، أي أن كل دورة انزلاق. |
| 7 | 8-channel IR sensor board · لوحة الحساسات | Eight reflective sensors underneath, each reporting whether it sees the black line. | ثمانية حساسات انعكاس تحت الشاسيه، كل واحد يخبر إن كان فوق الخط الأسود. |
| 8 | Spray head + nozzle · رأس الرشّ | Driven by a relay, on for a timed cycle when the head sensor triggers. | يعمل عبر ريلاي لمدة محددة عند تحفيز الحساس. |
| 9 | Fan · المروحة | Cooling for the electronics bay. | تبريد حجرة الإلكترونيات. |
| 10 | Nano, relay bank, horn · نانو ولوحة ريلاي وبوق | Not fitted yet. The Nano runs the line follower; the relays choose whether the NodeMCU or the Nano drives the MDD10A. | غير مركّبة بعد. النانو يشغّل متتبع الخط، والريلاي يختار من يقود الداريفر. |

---

## Pin map · خريطة الأطراف

### NodeMCU

| Pin | Signal | What it is | ما هو |
|---|---|---|---|
| D1 | `DIR_R` | Right side direction | اتجاه الجهة اليمنى |
| D2 | `DIR_L` | Left side direction | اتجاه الجهة اليسرى |
| D5 | `PWM_R` | Right side speed | سرعة الجهة اليمنى |
| D6 | `PWM_L` | Left side speed | سرعة الجهة اليسرى |
| D8 | `SPRAY` | Spray relay signal | إشارة ريلاي الرشّ |
| D7 | `BRAKE` | Brake relay, not wired yet | ريلاي الفرامل، غير موصول |
| D0 | `AUTO` | Manual/auto select, not wired yet | اختيار يدوي/تلقائي، غير موصول |

D3 and D4 are free now. The original sketch used four direction pins because it was written for two VNH2SP30 drivers; the MDD10A needs one per side.

الطرفان D3 و D4 صارا حرّين. الكود الأصلي استخدم أربعة أطراف اتجاه لأنه كُتب لداريفري VNH2SP30، أما MDD10A فيحتاج طرفًا واحدًا لكل جهة.

### Arduino Nano (not fitted yet)

| Pin | Signal | What it is | ما هو |
|---|---|---|---|
| 2–9 | `S1`–`S8` | The eight line sensors, left to right | الحساسات الثمانية من اليسار لليمين |
| 10 | `PWM_R` | Right side speed | سرعة اليمين |
| 11 | `PWM_L` | Left side speed | سرعة اليسار |
| 12 | `DIR_R` | Right side direction | اتجاه اليمين |
| 13 | `DIR_L` | Left side direction | اتجاه اليسار |

### Head board (spray)

| Pin | Signal | What it is | ما هو |
|---|---|---|---|
| 3 | sensor in | Trigger sensor | حساس التحفيز |
| 10 | spray relay | The pump / spray valve | المضخة أو صمام الرشّ |
| 11 | enable relay | Arms the spray for the cycle | يفتح خط الرشّ خلال الدورة |

---

## Wiring · التوصيلات

- Battery positive goes through a switch and a fuse, then to the driver's `B+`. · موجب البطارية يمرّ عبر مفتاح وفاصل ثم إلى `B+` في الداريفر.
- Battery negative to the driver's `B-`, and a common ground to the NodeMCU, the buck converter and the sensor board. Every board must share one ground. · سالب البطارية إلى `B-`، وأرضي مشترك للوحة والمحوّل والحساسات. لا بد أن تشترك كل اللوحات في أرضي واحد.
- Driver `M1A`/`M1B` to the two right motors in parallel, `M2A`/`M2B` to the two left motors. · `M1A` و `M1B` لمحرّكي اليمين على التوازي، و `M2A` و `M2B` لمحرّكي اليسار.
- Driver `DIR1` and `PWM1` to NodeMCU D1 and D5, `DIR2` and `PWM2` to D2 and D6. · `DIR1` و `PWM1` إلى D1 و D5، و `DIR2` و `PWM2` إلى D2 و D6.
- Buck converter IN from the battery, OUT set to 5 V, into the NodeMCU `VIN` (not `3V3`). · المحوّل من البطارية إلى `VIN` في اللوحة (لا إلى `3V3`)، والخرج مضبوط على 5 فولت.
- Spray relay signal on D8, relay contacts in series with the spray head's positive wire. · إشارة ريلاي الرشّ على D8، وتماس الريلاي على التوالي مع موجب الرشّاش.
- Sensor board: VCC to 5 V, GND to ground, outputs to Nano pins 2–9 when the Nano goes in. · لوحة الحساسات: التغذية 5 فولت، والأرضي مشترك، والمخارج إلى أطراف النانو 2–9 عند تركيبها.

**The MDD10A has no brake input.** D7 can only ever work as a relay that cuts motor power. Until that relay is wired, the pin does nothing.

**الداريفر MDD10A لا يحتوي مدخل فرامل.** الطرف D7 لا يعمل إلا كريلاي يقطع تغذية المحركات. وحتى يُركّب ذلك الريلاي، الطرف لا يفعل شيئًا.

---

## Upload the code · رفع الكود

Which sketch goes where · أي كود لأي لوحة:

| Sketch · الكود | Board · اللوحة | Works today? · يعمل الآن؟ |
|---|---|---|
| `sketches/robot_manual_drive` | NodeMCU 1.0 (ESP-12E) | Compiled, not hardware tested · تُرجم بنجاح ولم يُختبر على العتاد |
| `sketches/line_follower` | Arduino Nano | No, needs the relay bank · لا، يحتاج لوحة الريلاي |
| `sketches/spray_head` | Nano or Uno | No, needs the head board · لا، يحتاج لوحة الرأس |

1. Use a micro-USB cable that carries data, not a charge-only one. That is the most common reason nothing shows up. · استخدم كبل بيانات لا كبل شحن فقط. هذا أكثر سبب شائع لعدم ظهور اللوحة.
2. Plug the NodeMCU in. Windows needs the CH340 driver (most boards) or CP2102. Install it, unplug, replug. · وصّل اللوحة. ويندوز يحتاج تعريف CH340 أو CP2102. ثبّته ثم افصل وأعد التوصيل.
3. Arduino IDE → File → Preferences → Additional Boards Manager URLs: `http://arduino.esp8266.com/stable/package_esp8266com_index.json`. Then Tools → Board → Boards Manager, search `esp8266`, install. · أضف الرابط في إعدادات البرنامج ثم ثبّت حزمة esp8266 من مدير اللوحات.
4. Tools → Board: **NodeMCU 1.0 (ESP-12E Module)**. Tools → Port: the new port (COM4 on Windows, `/dev/cu.wchusbserial…` on a Mac). · اختر اللوحة والمنفذ الجديد.
5. Paste `robot_manual_drive.ino`. Keep the placeholder WiFi name and password in the committed sketch. This repo is public, so never commit real credentials. Put your real values only in a local copy of the sketch that you never commit (for example a copy outside the repo folder), and upload from that copy. · الصق الكود. أبقِ اسم الشبكة وكلمة السر الوهميين في الكود المرفوع على المستودع، فالمستودع عام ولا يجوز رفع بيانات حقيقية. اكتب بياناتك الحقيقية فقط في نسخة محلية من الكود لا تُرفع أبدًا (مثلًا نسخة خارج مجلد المستودع)، وارفع إلى اللوحة من تلك النسخة.
6. Battery off, wheels off the ground, board on USB. Click Upload. · البطارية مفصولة، والعجلات مرفوعة، واللوحة على الكبل. ثم ارفع الكود.
7. If it hangs on "Connecting", hold **FLASH** until it starts writing. Still stuck: hold FLASH, tap **RST**, release FLASH, upload again. · إن توقف عند "Connecting" اضغط زر FLASH حتى يبدأ الكتابة. وإن بقي معلقًا: اضغط FLASH ثم RST ثم ارفع إصبعك عن FLASH وأعد الرفع.
8. Open Tools → Serial Monitor at **115200**. It prints the address, something like `http://192.168.1.24`. Type that into your phone browser, on the same WiFi. · افتح الشاشة التسلسلية على 115200، وسيطبع عنوانًا مثل `http://192.168.1.24`. اكتبه في متصفح هاتفك على نفس الشبكة.

For the Nano: Tools → Board **Arduino Nano**, Processor **ATmega328P**. If the upload ends in an avrdude timeout, choose **ATmega328P (Old Bootloader)** and try again. Unplug the NodeMCU first so only one port is listed.

للنانو: اختر اللوحة Arduino Nano والمعالج ATmega328P، وإن فشل الرفع بمهلة avrdude اختر ATmega328P (Old Bootloader). افصل اللوحة الأخرى أولًا ليظهر منفذ واحد.

**Upload with the battery disconnected.** The pins float for a moment every time the board boots, so the motors can twitch.

**ارفع الكود والبطارية مفصولة.** الأطراف تكون حرة لحظة الإقلاع، فقد تتحرك المحركات فجأة.

---

## Known issues · مشاكل معروفة

### 1. Stop never stopped the motors · زر الإيقاف لم يكن يوقف المحركات

The original `stop()` only pulled the four direction pins low. On the MDD10A the direction pin alone never turns an output off; only PWM going low does. So pressing stop left both channels running at the last slider speed, and the "speed under 60 = stop" branch did the same.

The fix is two lines, inside `stop()`, and it is in sketch 1:

```cpp
analogWrite(PWM_R, 0);
analogWrite(PWM_L, 0);
```

في الكود الأصلي كان `stop()` يسحب أطراف الاتجاه فقط. وفي هذا الداريفر لا يكفي الاتجاه لإيقاف الخرج، بل يجب أن تصبح إشارة السرعة صفر. لذلك كان زر الإيقاف يترك المحركات تدور بالسرعة الأخيرة. الإصلاح سطران داخل `stop()`، وهما موجودان في الكود الأول.

### 2. No stop when the WiFi or the app drops · لا إيقاف عند انقطاع الواي فاي

The original sketch had no timeout. If the packet never arrived, the motors kept the last command forever. Sketch 1 adds a watchdog: no command for 0.8 s and the motors stop. The page sends a heartbeat four times a second while a button is held, so a dead battery in the phone, a closed browser or a WiFi drop all end in a stop. A WiFi disconnect also stops the motors and reconnects on its own.

الكود الأصلي لم يكن فيه أي مؤقت. إن لم تصل الحزمة، بقيت المحركات على آخر أمر. الكود الأول يضيف حارسًا: إن لم يصل أمر خلال 0.8 ثانية تتوقف المحركات. والصفحة ترسل نبضة أربع مرات في الثانية أثناء الضغط على الزر، فانقطاع الواي فاي أو إغلاق المتصفح ينتهي بالتوقف.

### 3. No fuse, no cutoff · لا يوجد فاصل ولا قاطع

There is nothing on the battery positive you can cut in a hurry, and no fuse. Four motors in a skid can pull well past the driver's rating. The MDD10A is rated 10 A continuous and 30 A peak for up to 10 seconds per channel. Size a DC fuse for the battery wiring and the current you expect, and fit a physical cutoff you can reach quickly, rated for that current. A main battery fuse is not per-channel stall protection: a stalled channel can sit above 10 A without blowing it. The code cannot protect the driver from a stall either, so keep the wheels off the ground for first tests and cut power at once if a motor stalls.

لا يوجد شيء على موجب البطارية يمكن قطعه بسرعة، ولا فاصل. أربعة محركات في انزلاق قد تسحب أكثر من قدرة الداريفر. الداريفر MDD10A يتحمل 10 أمبير بشكل مستمر و30 أمبير كذروة لمدة تصل إلى 10 ثوانٍ لكل قناة. اختر فاصل تيار مستمر مناسبًا لأسلاك البطارية والتيار المتوقع، وركّب قاطعًا فيزيائيًا في متناول يدك ومناسبًا لذلك التيار. فاصل البطارية الرئيسي ليس حماية لكل قناة من الانحشار، فقد تبقى القناة فوق 10 أمبير دون أن ينقطع. والكود لا يحمي الداريفر من الانحشار أيضًا، لذلك ارفع العجلات عن الأرض في الاختبارات الأولى واقطع الطاقة فورًا إن انحشر محرك.

### 4. Joints that will shake loose · وصلات ستفك بالاهتزاز

The motor wires are twisted and taped. On a skidding chassis they will work loose. Screw terminals or solder and heatshrink, especially where the pairs join.

أسلاك المحركات مجدولة ومغلّفة بشريط. على شاسيه ينزلق ستفك. استخدم أطرافًا لولبية أو لحامًا وأنبوب حراري، خاصة عند نقاط تجميع الأزواج.

### 5. The sensor board sits between the axles · لوحة الحساسات بين المحورين

It looks mounted back between the wheels. A line follower reads late from there. It belongs at the very front of the chassis, 1 to 2 cm off the ground. **CHECK** against the chassis in front of you.

يبدو أنها مركّبة للخلف بين العجلتين، وهذا يجعل تتبع الخط متأخرًا. مكانها في مقدمة الشاسيه تمامًا، على ارتفاع 1 إلى 2 سم من الأرض. **تحقّق** من الشاسيه أمامك.

---

## Still marked CHECK · ما زال يحتاج تحقّقًا

These are readings, not measurements. Test each one with the wheels off the ground.

هذه قراءات وليست قياسات. اختبر كل واحدة والعجلات مرفوعة.

- **Direction levels.** `FWD_R` and `FWD_L` assume HIGH drives forward. If a side runs backwards, flip that one value. · مستويات الاتجاه: إن دارت جهة للخلف، اقلب القيمة الخاصة بها.
- **Which pins the wires are actually on.** The sketches assume D1, D2, D5, D6. Change the `#define` if yours differ. · الأطراف الفعلية: الكود يفترض D1 و D2 و D5 و D6، عدّله إن اختلف.
- **Relay polarity.** `SPRAY_ON` assumes an active-high relay. Most blue relay boards are active-low, so flip it to `LOW` if the spray is on when it should be off. · قطبية الريلاي: أكثر اللوحات الزرقاء تعمل بإشارة منخفضة، اقلب القيمة إن عمل الرشّاش بالمقلوب.
- **Sensor polarity.** `LINE_LEVEL = LOW` follows your original code. If it steers away from the line, change it to HIGH. · قطبية الحساسات: إن ابتعد عن الخط، غيّر القيمة.
- **The fan.** Not on any pin in the sketches. If it is wired to a relay, say which pin. · المروحة غير موصولة بأي طرف في الكود.
- **Booting.** The NodeMCU will not start if D8 (GPIO15) is held high at power-on. If the Serial Monitor stays silent, move the spray wire from D8 to D4. · الإقلاع: اللوحة لا تعمل إن كان D8 مرتفعًا عند التغذية. إن لم تظهر أي رسالة، انقل سلك الرشّ من D8 إلى D4.
- **Blynk.** The original sketch used the Blynk app. The old Blynk cloud is gone, so sketch 1 serves its own control page instead: no app, no token, no library. · البلينك: السحابة القديمة أُغلقت، فالكود الأول يعرض صفحته بنفسه دون تطبيق أو رمز.

---

## What is in this repo · محتوى المستودع

```
sketches/
  robot_manual_drive/robot_manual_drive.ino   NodeMCU: manual drive, spray, watchdog
  line_follower/line_follower.ino             Nano: eight-sensor line following
  spray_head/spray_head.ino                   Nano/Uno: timed spray cycle
photos/                                       three photos of the build, 10 Dec 2026
```

All three sketches were compiled with arduino-cli 1.6.0 against `esp8266:esp8266:nodemcuv2` and `arduino:avr:nano`. None of them has been run on the robot yet.

الكودات الثلاثة جُرِّبت في الترجمة على اللوحتين بدون أخطاء، لكن أياً منها لم يُشغَّل على الروبوت بعد.
