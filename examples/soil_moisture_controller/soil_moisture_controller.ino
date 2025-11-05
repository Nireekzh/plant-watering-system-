#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

int sensorPin = 8;  
int relayPin = 7;

int sensorState = 0;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Soil Moisture");

  pinMode(sensorPin, INPUT);
  pinMode(relayPin, OUTPUT);

  // Assume relay is active-LOW
  digitalWrite(relayPin, HIGH); // Relay OFF initially
}

void loop() {
  sensorState = digitalRead(sensorPin);

  lcd.setCursor(0,1);
  lcd.print("                "); 
  lcd.setCursor(0,1);

  if (sensorState == HIGH) {
    digitalWrite(relayPin, LOW); 
    lcd.print("DRY: PUMP ON");
    Serial.println("Soil is Dry - Pump ON");
  } else {
    digitalWrite(relayPin, HIGH); 
    lcd.print("WET: PUMP OFF");
    Serial.println("Soil is Wet - Pump OFF");
  }

  delay(1000);
}