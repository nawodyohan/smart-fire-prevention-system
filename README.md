# Smart Fire Prevention System

An **Arduino Mega 2560** system that watches **4 sections** of a building for the things that
start fires (heat, smoke, gas leaks and flames) and acts **before** a fire grows: it turns on
cooling or exhaust fans, sounds the alarm for the right section, and shows everything on an LCD.

> Mini project · Transducer Technology (ETE329TC3) · Department of Engineering Technology,
> Faculty of Technology, University of Jaffna · Supervised by Eng. A. Kunaraj
> Team (Group G): W.V.K. Warnakulasooriya, H.M.T.D. Herath, T.M.N.Y.M. Thennakoon

![Proteus simulation](images/proteus_simulation.jpg)

## The problem

Normal fire alarms only react **after** a fire has started. Many fires begin with changes that
can be noticed earlier: rising temperature, smoke, gas leaks. This system keeps checking these in
every section and warns (and acts) early, with the **section name**, so people know where to go.

## What it does

| Detected in a section | What the system does |
|---|---|
| Temperature above **40 °C** | Turns on that section's **cooling fan** |
| **Smoke** (MQ-2) | Turns on the **exhaust fan** + **buzzer** |
| **Gas leak** (MQ-2 reading above 600) | Exhaust fan + buzzer, prints "Gas leakage detected in … section" |
| **Flame** | Section **lamp** + buzzer, prints "Flame detected! In … Section" and whether the flame is growing |
| Humidity above **70 %** | Turns on the **water storage pump** (relay) |

The 20×4 LCD shows temperature and humidity of all sections, then the gas levels, then the tank level.

## Results (Proteus)

| LCD readings | Virtual terminal alerts |
|---|---|
| ![LCD](images/result_lcd.jpg) | ![Terminal](images/result_terminal.jpg) |

## Hardware

| Part | Per section | Pins (A, B, C, D) |
|---|---|---|
| DHT11 temperature + humidity | 1 | 7, 8, 9, 10 |
| MQ-2 smoke sensor (digital) | 1 | 3, 4, 5, 6 |
| MQ-2 gas sensor (analog) | 1 | A4, A5, A6, A7 |
| Flame sensor (digital / analog) | 1 | 11–14 / A8–A11 |
| Section lamp (LED) | 1 | 32, 33, 34, 35 |
| Buzzer | 1 | 36, 37, 38, 39 |
| Exhaust fan relay | 1 | 30, 23, 25, 27 |
| Cooling fan relay | 1 | 31, 22, 24, 26 |
| Water pump relay | shared | 40 |
| Tank level sensor | shared | A12 |
| 20×4 LCD (I2C, PCF8574, 0x27) | shared | SDA 20, SCL 21 |

| Sensors | | |
|---|---|---|
| ![DHT11](images/dht11_sensor.jpg) | ![Smoke](images/smoke_sensor.jpg) | ![Gas](images/gas_sensor.jpg) |
| ![Flame](images/flame_sensor.jpg) | ![Arduino Mega](images/arduino_mega.jpg) | ![LCD wiring](images/lcd_wiring.jpg) |

| Outputs | | |
|---|---|---|
| ![Cooling fan](images/cooling_fan.jpg) | ![Exhaust fan](images/exhaust_fan.jpg) | ![Section lamps](images/section_lamps.jpg) |
| ![Water storage](images/water_storage.jpg) | ![Powder tank](images/powder_tank.jpg) | ![Buzzers](images/buzzers.jpg) |

## Getting started

**Simulation:** open `simulation/Smart_Fire_Prevention.pdsprj` in **Proteus 8**, load the compiled
`.hex` into the Arduino Mega, and press Play. Change the sensor values (DHT11 buttons, test pins)
to see the fans, lamps and alerts react.

**Code / real board:**
1. Arduino IDE, board **Arduino Mega 2560**.
2. Install libraries: **DHT sensor library** (Adafruit) and **LiquidCrystal_I2C**.
3. Open `firmware/smart_fire_prevention/smart_fire_prevention.ino` and upload.
4. Open the Serial Monitor at 9600 baud to see the alerts.

> The code is put together from the source code printed in the report, tidied into one loop
> for the 4 sections (same pins and limits).

## Files

| File | What it is |
|---|---|
| `firmware/smart_fire_prevention/smart_fire_prevention.ino` | Arduino Mega code |
| `simulation/Smart_Fire_Prevention.pdsprj` | Proteus simulation project |
| [`docs/Smart_Fire_Prevention_Final_Report.pdf`](docs/Smart_Fire_Prevention_Final_Report.pdf) | Final report: design, code, results |
| [`docs/Smart_Fire_Prevention_Proposal.pdf`](docs/Smart_Fire_Prevention_Proposal.pdf) | Project proposal |
| `images/` | Simulation screenshots |

## Tech stack

Arduino Mega 2560 · Arduino C++ · Proteus 8 · DHT11 · MQ-2 · Flame sensors · I2C LCD

## Author

**Nawod Yohan** · Electronics & Automation
[LinkedIn](https://www.linkedin.com/in/nawod-yohan-mihiranga) · [Instagram](https://www.instagram.com/nawod.yohan/)
