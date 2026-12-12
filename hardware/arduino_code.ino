#include <Wire.h>
#include <LiquidCrystal_I2C.h>


const int CURRENT_PIN = A0;  
const int VOLTAGE_PIN = A1;  
const int TEMP_PIN = A2;    
const int LED_PIN = 2;       


const float VCC = 5.0;

const float VOLTAGE_RATIO = 2.0;     

const float TEMP_COEFFICIENT = 0.4883; 

LiquidCrystal_I2C lcd(0x27, 16, 2); 


float readCurrentAvg(int pin, int samples = 20) {
  long sum = 0;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(pin);
    delay(2);  
  }
  float avgRaw = sum / float(samples);
  float voltage = (avgRaw / 1023.0) * VCC;
  return voltage;  
}

void setup() {
  Serial.begin(9600);
  
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("V:      C:");
  lcd.setCursor(0, 1);
  lcd.print("T:");

 
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  static unsigned long lastUpdate = 0;
  static unsigned long lastLEDToggle = 0;
  static bool ledState = LOW;
  static float voltage = 0.0;

  unsigned long now = millis();

  if (now - lastUpdate >= 1000) {
    lastUpdate = now;

 
    float currentVoltage = readCurrentAvg(CURRENT_PIN);
    float current = currentVoltage; 

    int voltageRaw = analogRead(VOLTAGE_PIN);
    voltage = (voltageRaw / 1023.0) * VCC * VOLTAGE_RATIO;

    int tempRaw = analogRead(TEMP_PIN);
    float temperature = tempRaw * TEMP_COEFFICIENT;

  
    Serial.print("Voltage: ");
    Serial.print(voltage, 2);
    Serial.print("V | Current: ");
    Serial.print(current, 2);
    Serial.print("A | Temp: ");
    Serial.print(temperature, 1);
    Serial.println("C");

   
    Serial.print(voltage, 2);
    Serial.print(",");
    Serial.print(current, 2);
    Serial.print(",");
    Serial.println(temperature, 1);

  }


  if (voltage < 2.5) {
    if (now - lastLEDToggle >= 200) {
      lastLEDToggle = now;
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
    }
  } else {
    digitalWrite(LED_PIN, LOW);
    ledState = LOW;
  }

  delay(10);
}
