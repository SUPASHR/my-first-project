#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin connections
const int trigPin = 9;
const int echoPin = 10;
const int relayPin = 7;

// Tank calibration (in centimetres)
const float emptyDistance = 30.0;
const float fullDistance = 5.0;

// Relay configuration (most modules are active LOW)
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

bool pumpState = false;

void setup() {

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(relayPin, OUTPUT);

  // Keep pump OFF at startup
  digitalWrite(relayPin, RELAY_OFF);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART WATER");
  lcd.setCursor(0, 1);
  lcd.print("TANK MONITOR");
  delay(2000);

  lcd.clear();
}

void loop() {

  // Send ultrasonic signal
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Receive reflected signal
  long duration = pulseIn(echoPin, HIGH, 30000);

  // Sensor error protection
  if (duration == 0) {

    pumpState = false;
    digitalWrite(relayPin, RELAY_OFF);

    lcd.setCursor(0, 0);
    lcd.print("SENSOR ERROR    ");
    lcd.setCursor(0, 1);
    lcd.print("PUMP: OFF       ");

    delay(500);
    return;
  }

  // Calculate distance
  float distance = duration * 0.0343 / 2.0;

  // Calculate water percentage
  int waterLevel = (int)(
    (emptyDistance - distance) /
    (emptyDistance - fullDistance) * 100.0
  );

  waterLevel = constrain(waterLevel, 0, 100);

  // Automatic pump control
  if (waterLevel <= 20) {
    pumpState = true;
  }

  if (waterLevel >= 80) {
    pumpState = false;
  }

  // Control relay
  digitalWrite(
    relayPin,
    pumpState ? RELAY_ON : RELAY_OFF
  );

  // Display water level
  lcd.setCursor(0, 0);
  lcd.print("WATER LEVEL: ");
  if (waterLevel < 100) lcd.print(" ");
  if (waterLevel < 10) lcd.print(" ");
  lcd.print(waterLevel);
  lcd.print("%");

  // Display pump status
  lcd.setCursor(0, 1);

  if (pumpState) {
    lcd.print("PUMP: ON        ");
  }
  else {
    lcd.print("PUMP: OFF       ");
  }

  delay(500);
}
