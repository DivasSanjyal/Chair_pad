#include <HX711_ADC.h>
#include <EEPROM.h>

// ================================
// Pins
// ================================
const int HX711_dout_1 = 5;
const int HX711_sck_1  = 4;
const int HX711_dout_2 = 3;
const int HX711_sck_2  = 2;
const int BUZZER = 8;

// ================================
// HX711 Objects
// ================================
HX711_ADC LoadCell1(HX711_dout_1, HX711_sck_1);
HX711_ADC LoadCell2(HX711_dout_2, HX711_sck_2);

// Calibration factor (your value)
float calibrationValue = -24193.94;

unsigned long stabilizingtime = 2000;

// Alert logic variables
const float diffThreshold = 5.0;
unsigned long alertStartTime = 0;
bool alertTimerRunning = false;
const unsigned long alertDelay = 30000; // 30 seconds

void setup() {
  Serial.begin(57600);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  Serial.println("Starting system...");
  Serial.println("Remove all weight — Auto Tare Running...");

  LoadCell1.begin();
  LoadCell2.begin();
  LoadCell1.start(stabilizingtime, true);
  LoadCell2.start(stabilizingtime, true);

  LoadCell1.setCalFactor(calibrationValue);
  LoadCell2.setCalFactor(calibrationValue);

  Serial.println("Tare complete. Monitoring active...");
  digitalWrite(BUZZER, HIGH);
  delay(100); 
  digitalWrite(BUZZER, LOW); 
  delay(100); 
  digitalWrite(BUZZER, HIGH); 
  delay(100); 
  digitalWrite(BUZZER, LOW); 
  delay(100); 
  digitalWrite(BUZZER, HIGH); 
  delay(100); 
  digitalWrite(BUZZER, LOW); 
  delay(100); 
  digitalWrite(BUZZER, HIGH); 
  delay(100); 
  digitalWrite(BUZZER, LOW); 
  delay(100); 
  digitalWrite(BUZZER, HIGH); 
  delay(100); 
  digitalWrite(BUZZER, LOW); 
  delay(100);
}

void loop() {
  LoadCell1.update();
  LoadCell2.update();

  float w1 = LoadCell1.getData();
  float w2 = LoadCell2.getData();
  float diff = abs(w1 - w2);

  Serial.print("LC1: ");
  Serial.print(w1, 2);
  Serial.print(" kg   LC2: ");
  Serial.print(w2, 2);
  Serial.print(" kg   Diff: ");
  Serial.print(diff, 2);

  if (diff >= diffThreshold) {
    if (!alertTimerRunning) {
      alertStartTime = millis();
      alertTimerRunning = true;
    }

    if (millis() - alertStartTime >= alertDelay) {
      digitalWrite(BUZZER, HIGH);
      Serial.println("  *ALERT: >5kg for >30sec*");
    } else {
      digitalWrite(BUZZER, LOW);
      Serial.println("  Warning...monitoring");
    }

  } else {
    alertTimerRunning = false;
    digitalWrite(BUZZER, LOW);
    Serial.println("  OK");
  }

  delay(200);
}
