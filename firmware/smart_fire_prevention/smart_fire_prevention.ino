/*
  Smart Fire Prevention System - Arduino Mega 2560
  -------------------------------------------------
  Watches 4 sections (A, B, C, D) of a building. Each section has:
    DHT11 (temperature + humidity), MQ-2 smoke sensor, MQ-2 gas sensor,
    flame sensor (digital + analog), LED, buzzer, cooling fan and exhaust fan.
  A 20x4 I2C LCD shows the readings, the Serial monitor (virtual terminal)
  shows which section has a flame or gas leak, and the system acts:
    - temperature above 40 C  -> cooling fan of that section
    - smoke or gas detected   -> exhaust fan + buzzer of that section
    - flame detected          -> LED + buzzer of that section
    - humidity above 70 %     -> water pump (relay on pin 40)
  Tank level sensor on A12 is shown on the LCD.

  Code put together from the source code in the project report
  (Transducer Technology ETE329TC3, University of Jaffna). Simulated in Proteus:
  simulation/Smart_Fire_Prevention.pdsprj

  Libraries: DHT sensor library (Adafruit), LiquidCrystal_I2C
*/
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define DHTTYPE DHT11
const uint8_t SECTIONS = 4;
const char SECTION_NAME[SECTIONS] = {'A', 'B', 'C', 'D'};

// ---------------- Pins (Arduino Mega 2560) ----------------
const uint8_t DHT_PIN[SECTIONS]         = {7, 8, 9, 10};
const uint8_t FLAME_DIGITAL[SECTIONS]   = {11, 12, 13, 14};   // LOW = flame
const uint8_t FLAME_ANALOG[SECTIONS]    = {A8, A9, A10, A11};
const uint8_t GAS_PIN[SECTIONS]         = {A4, A5, A6, A7};    // MQ-2 analog
const uint8_t SMOKE_PIN[SECTIONS]       = {3, 4, 5, 6};        // MQ-2 digital, HIGH = smoke
const uint8_t LED_PIN[SECTIONS]         = {32, 33, 34, 35};
const uint8_t BUZZER_PIN[SECTIONS]      = {36, 37, 38, 39};
const uint8_t EXHAUST_FAN[SECTIONS]     = {30, 23, 25, 27};    // relays FAN_PIN_1, 4, 6, 8 in the report
const uint8_t COOLING_FAN[SECTIONS]     = {31, 22, 24, 26};    // relays FAN_PIN_2, 3, 5, 7
#define WATER_PUMP_PIN 40                                       // "cool1" relay -> water storage pump
#define TANK_PIN A12

// ---------------- Limits ----------------
float tempThreshold = 40.0;   // Temperature threshold (C)
float humThreshold  = 70.0;   // Humidity threshold (%)
const int GAS_LIMIT = 600;    // MQ-2 analog reading

DHT dht[SECTIONS] = {DHT(7, DHTTYPE), DHT(8, DHTTYPE), DHT(9, DHTTYPE), DHT(10, DHTTYPE)};
LiquidCrystal_I2C lcd(0x27, 20, 4);   // LCD 20x4 with I2C (PCF8574)

bool flameLastState[SECTIONS] = {HIGH, HIGH, HIGH, HIGH};
int lastFlameIntensity[SECTIONS] = {0, 0, 0, 0};
bool gasLastState[SECTIONS] = {false, false, false, false};

float temp[SECTIONS], humidity[SECTIONS];
int gasLevel[SECTIONS];

void setup() {
  Serial.begin(9600);
  for (uint8_t i = 0; i < SECTIONS; i++) {
    dht[i].begin();
    pinMode(FLAME_DIGITAL[i], INPUT);
    pinMode(SMOKE_PIN[i], INPUT);
    pinMode(GAS_PIN[i], INPUT);
    pinMode(LED_PIN[i], OUTPUT);
    pinMode(BUZZER_PIN[i], OUTPUT);
    pinMode(EXHAUST_FAN[i], OUTPUT);
    pinMode(COOLING_FAN[i], OUTPUT);
    digitalWrite(EXHAUST_FAN[i], LOW);
    digitalWrite(COOLING_FAN[i], LOW);
  }
  pinMode(WATER_PUMP_PIN, OUTPUT);
  pinMode(TANK_PIN, INPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Fire Prevention");
  lcd.setCursor(0, 1);
  lcd.print("System Active");
  delay(1000);
  lcd.clear();
}

// ---------------- LCD pages ----------------
void showTempHumidity() {
  for (uint8_t i = 0; i < SECTIONS; i++) {
    lcd.setCursor(0, i);
    lcd.print("T S"); lcd.print(i + 1); lcd.print(":"); lcd.print(temp[i], 1);
    lcd.setCursor(10, i);
    lcd.print("H S"); lcd.print(i + 1); lcd.print(":"); lcd.print(humidity[i], 1);
  }
  delay(1000);
  lcd.clear();
}

void showGasLevels() {
  for (uint8_t i = 0; i < SECTIONS; i++) {
    lcd.setCursor(0, i);
    lcd.print("Gas level"); lcd.print(i + 1); lcd.print(" : ");
    lcd.print(gasLevel[i]);
  }
  delay(1000);
  lcd.clear();
}

void showTank() {
  lcd.setCursor(3, 0);
  lcd.print("Tank Storage :");
  lcd.setCursor(8, 1);
  lcd.print(map(analogRead(TANK_PIN), 0, 1023, 0, 100));
  lcd.print(" %");
  delay(500);
  lcd.clear();
}

// ---------------- Checks for one section ----------------
void checkFlame(uint8_t i) {
  int flameDetected = digitalRead(FLAME_DIGITAL[i]);
  int flameIntensity = analogRead(FLAME_ANALOG[i]);

  if (flameDetected != flameLastState[i]) {
    flameLastState[i] = flameDetected;
    if (flameDetected == LOW) {
      Serial.print("Flame detected! In "); Serial.print(SECTION_NAME[i]); Serial.println(" Section");
      digitalWrite(LED_PIN[i], HIGH);
    } else {
      Serial.println("No flame detected.");
      digitalWrite(LED_PIN[i], LOW);
    }
  }
  if (flameDetected == LOW && flameIntensity != lastFlameIntensity[i]) {
    Serial.print(flameIntensity > lastFlameIntensity[i] ? "Flame intensity increasing: "
                                                         : "Flame intensity decreasing: ");
    Serial.println(flameIntensity);
    lastFlameIntensity[i] = flameIntensity;
  }
}

void checkSection(uint8_t i) {
  checkFlame(i);

  // overheating -> cooling fan
  digitalWrite(COOLING_FAN[i], temp[i] > tempThreshold ? HIGH : LOW);

  // smoke or flammable gas -> exhaust fan to clear it, buzzer to warn
  bool smoke = digitalRead(SMOKE_PIN[i]) == HIGH;
  bool gas = gasLevel[i] > GAS_LIMIT;
  if (gas && !gasLastState[i]) {
    Serial.print("Gas leakage detected in "); Serial.print(SECTION_NAME[i]); Serial.println(" section");
  }
  gasLastState[i] = gas;
  digitalWrite(EXHAUST_FAN[i], (smoke || gas) ? HIGH : LOW);

  bool flame = digitalRead(FLAME_DIGITAL[i]) == LOW;
  digitalWrite(BUZZER_PIN[i], (smoke || gas || flame) ? HIGH : LOW);
}

void loop() {
  // Read sensor values for each section
  for (uint8_t i = 0; i < SECTIONS; i++) {
    temp[i] = dht[i].readTemperature();
    humidity[i] = dht[i].readHumidity();
    gasLevel[i] = analogRead(GAS_PIN[i]);
  }

  showTempHumidity();
  showGasLevels();
  showTank();

  bool humid = false;
  for (uint8_t i = 0; i < SECTIONS; i++) {
    checkSection(i);
    if (humidity[i] > humThreshold) humid = true;
  }
  digitalWrite(WATER_PUMP_PIN, humid ? HIGH : LOW);

  delay(500);   // next read cycle
}
