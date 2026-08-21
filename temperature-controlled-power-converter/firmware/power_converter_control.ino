#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Bounce2.h>

/*
  Temperature-Controlled Closed-Loop Power Converter
  --------------------------------------------------
  Reference firmware reconstructed from the user's Design Lab projects:
  - LM35-based temperature sensing / fan control
  - Arduino temperature-control system with buttons, relays and I2C LCD

  Extended with:
  - PWM output for an external MOSFET gate-driver / buck-boost power stage
  - ADC output-voltage feedback using a resistor divider
  - PI closed-loop voltage regulation

  IMPORTANT: This firmware is the controller only. A real power converter requires
  an appropriate MOSFET gate driver, current limiting, snubber/protection,
  component sizing, thermal design and validation before hardware operation.
*/

LiquidCrystal_I2C lcd(0x27, 20, 4);

// ---------------- Pin assignment ----------------
const uint8_t PWM_PIN       = 9;   // OC1A: PWM to MOSFET gate driver
const uint8_t LM35_PIN      = A0;  // LM35 analog output
const uint8_t VOLTAGE_FB    = A1;  // resistor-divider feedback
const uint8_t HEATER_RELAY  = 3;
const uint8_t COOLER_RELAY  = 2;
const uint8_t UP_BUTTON     = 7;
const uint8_t DOWN_BUTTON   = 8;

Bounce debouncerUP;
Bounce debouncerDOWN;

// ---------------- ADC / feedback ----------------
const float ADC_REF_V       = 5.0f;
const float ADC_MAX         = 1023.0f;

// Divider: Vout -- R_TOP -- A1 -- R_BOTTOM -- GND
const float R_TOP           = 30000.0f;
const float R_BOTTOM        = 10000.0f;
const float DIVIDER_GAIN    = (R_TOP + R_BOTTOM) / R_BOTTOM; // 4.0

// ---------------- Setpoints ----------------
float setTemperature = 30.0f;
float targetVoltage  = 12.0f;

// ---------------- Measured values ----------------
float temperatureC = 0.0f;
float outputVoltage = 0.0f;

// ---------------- Thermal control ----------------
const float TEMP_HYST = 0.5f; // avoids relay chatter near setpoint
bool heaterState = false;
bool coolerState = false;

// ---------------- Voltage PI control ----------------
float kp = 7.0f;
float ki = 1.2f;
float integralTerm = 0.0f;
uint8_t pwmDuty = 100;

const uint8_t PWM_MIN = 15;
const uint8_t PWM_MAX = 240;
const float VOLTAGE_DEADBAND = 0.05f;

unsigned long lastControlMs = 0;
unsigned long lastDisplayMs = 0;

// 62.5 kHz 8-bit Fast PWM on Arduino Uno/Nano pin 9 (OC1A)
void setupHighFrequencyPWM() {
  pinMode(PWM_PIN, OUTPUT);
  TCCR1A = _BV(COM1A1) | _BV(WGM10);
  TCCR1B = _BV(WGM12) | _BV(CS10);
  OCR1A = pwmDuty;
}

void setPWMDuty(uint8_t duty) {
  pwmDuty = constrain(duty, PWM_MIN, PWM_MAX);
  OCR1A = pwmDuty;
}

float readAveragedADC(uint8_t pin, uint8_t samples = 12) {
  unsigned long total = 0;
  for (uint8_t i = 0; i < samples; i++) {
    total += analogRead(pin);
  }
  return (float)total / samples;
}

float readLM35C() {
  float adc = readAveragedADC(LM35_PIN);
  float sensorVoltage = adc * ADC_REF_V / ADC_MAX;
  return sensorVoltage * 100.0f; // LM35 = 10 mV/degC
}

float readOutputVoltage() {
  float adc = readAveragedADC(VOLTAGE_FB);
  float feedbackVoltage = adc * ADC_REF_V / ADC_MAX;
  return feedbackVoltage * DIVIDER_GAIN;
}

void updateButtons() {
  debouncerUP.update();
  debouncerDOWN.update();

  if (debouncerUP.fell()) {
    setTemperature += 1.0f;
  }
  if (debouncerDOWN.fell()) {
    setTemperature -= 1.0f;
  }

  setTemperature = constrain(setTemperature, 10.0f, 60.0f);
}

void updateThermalControl() {
  temperatureC = readLM35C();

  if (temperatureC < setTemperature - TEMP_HYST) {
    heaterState = true;
    coolerState = false;
  } else if (temperatureC > setTemperature + TEMP_HYST) {
    heaterState = false;
    coolerState = true;
  } else {
    heaterState = false;
    coolerState = false;
  }

  digitalWrite(HEATER_RELAY, heaterState ? HIGH : LOW);
  digitalWrite(COOLER_RELAY, coolerState ? HIGH : LOW);
}

void updateVoltageControl(float dtSeconds) {
  outputVoltage = readOutputVoltage();
  float error = targetVoltage - outputVoltage;

  if (fabs(error) < VOLTAGE_DEADBAND) {
    error = 0.0f;
  }

  integralTerm += error * dtSeconds;
  integralTerm = constrain(integralTerm, -30.0f, 30.0f); // anti-windup

  float correction = kp * error + ki * integralTerm;
  int newDuty = (int)pwmDuty + (int)correction;
  newDuty = constrain(newDuty, PWM_MIN, PWM_MAX);
  setPWMDuty((uint8_t)newDuty);
}

void updateLCD() {
  lcd.setCursor(0, 0);
  lcd.print("Vout:");
  lcd.print(outputVoltage, 2);
  lcd.print("/12.0V   ");

  lcd.setCursor(0, 1);
  lcd.print("PWM:");
  lcd.print((pwmDuty * 100UL) / 255UL);
  lcd.print("%           ");

  lcd.setCursor(0, 2);
  lcd.print("T:");
  lcd.print(temperatureC, 1);
  lcd.print("C Set:");
  lcd.print(setTemperature, 1);
  lcd.print(" ");

  lcd.setCursor(0, 3);
  lcd.print("H:");
  lcd.print(heaterState ? "ON " : "OFF");
  lcd.print(" C:");
  lcd.print(coolerState ? "ON " : "OFF");
  lcd.print("   ");
}

void printSerialStatus() {
  Serial.print("Vout=");
  Serial.print(outputVoltage, 2);
  Serial.print("V, Target=");
  Serial.print(targetVoltage, 2);
  Serial.print("V, PWM=");
  Serial.print((pwmDuty * 100UL) / 255UL);
  Serial.print("%, Temp=");
  Serial.print(temperatureC, 1);
  Serial.print("C, SetTemp=");
  Serial.print(setTemperature, 1);
  Serial.print("C, Heater=");
  Serial.print(heaterState ? "ON" : "OFF");
  Serial.print(", Cooler=");
  Serial.println(coolerState ? "ON" : "OFF");
}

void setup() {
  Serial.begin(9600);

  pinMode(LM35_PIN, INPUT);
  pinMode(VOLTAGE_FB, INPUT);
  pinMode(HEATER_RELAY, OUTPUT);
  pinMode(COOLER_RELAY, OUTPUT);
  pinMode(UP_BUTTON, INPUT_PULLUP);
  pinMode(DOWN_BUTTON, INPUT_PULLUP);

  debouncerUP.attach(UP_BUTTON);
  debouncerDOWN.attach(DOWN_BUTTON);
  debouncerUP.interval(25);
  debouncerDOWN.interval(25);

  digitalWrite(HEATER_RELAY, LOW);
  digitalWrite(COOLER_RELAY, LOW);

  setupHighFrequencyPWM();

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Closed-Loop Power");
  lcd.setCursor(0, 1);
  lcd.print("& Temp Controller");
  delay(1200);
  lcd.clear();

  lastControlMs = millis();
}

void loop() {
  updateButtons();
  updateThermalControl();

  unsigned long now = millis();
  if (now - lastControlMs >= 20) { // 50 Hz control-loop update
    float dt = (now - lastControlMs) / 1000.0f;
    lastControlMs = now;
    updateVoltageControl(dt);
  }

  if (now - lastDisplayMs >= 500) {
    lastDisplayMs = now;
    updateLCD();
    printSerialStatus();
  }
}
