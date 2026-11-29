/*
 * Smart Water Pipeline Leakage Detection System
 * Platform : ESP32 + Blynk IoT
 * Features : Real-time flow rate (L/s), total consumption (L),
 *            soil moisture leakage detection, automatic solenoid
 *            shut-off via relay, push notifications, remote control.
 */

#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Water Pipeline Monitoring"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// ================= WIFI =================

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// ================= ESP32 PINS =================

#define FLOW_SENSOR_PIN 27
#define RELAY_PIN       5
#define SOIL_SENSOR_PIN 34

// ================= RELAY LOGIC =================
// Active HIGH relay logic.
// Verify with your relay module before connecting the valve.

#define RELAY_ON  HIGH
#define RELAY_OFF LOW

// ================= LEAKAGE SETTINGS =================

#define SOIL_LEAK_THRESHOLD 1
#define LEAK_CONFIRM_TIME   0

// ================= FLOW CALIBRATION =================
// Starting estimate only: calibrate for your sensor model.

const float PULSES_PER_LITRE = 450.0;

// ================= FLOW VARIABLES =================

volatile unsigned long pulseCount = 0;

float flowRate = 0.0;
float totalLitres = 0.0;

unsigned long lastFlowCalculation = 0;

// ================= SOIL VARIABLES =================

int soilMoisture = 0;

// Set true if your sensor reads LOWER ADC when wet (standard capacitive/resistive).
// Set false if your sensor reads HIGHER ADC when wet.
const bool WET_GIVES_LOWER_ADC = true;

// Calibrate these using Serial Monitor readings.
const int SOIL_DRY_ADC = 3000;
const int SOIL_WET_ADC = 1200;

// ================= VALVE =================

bool valveState = false;

// ================= LEAKAGE =================

bool leakageDetected = false;
bool leakageTimerRunning = false;

unsigned long leakageStartTime = 0;

// ================= BLYNK =================

BlynkTimer timer;

// Change to your actual pipeline location.
String placeName = "Pipeline 1 - Garden";

// ================= FLOW INTERRUPT =================

void IRAM_ATTR flowPulse()
{
  pulseCount++;
}

// ================= VALVE CONTROL =================

void setValve(bool state)
{
  // Never permit valve ON while leakage is latched.
  if (state && leakageDetected)
  {
    state = false;
  }

  valveState = state;

  digitalWrite(
    RELAY_PIN,
    valveState ? RELAY_ON : RELAY_OFF
  );

  if (Blynk.connected())
  {
    Blynk.virtualWrite(V3, valveState ? 1 : 0);
    Blynk.virtualWrite(V2, valveState ? 1 : 0);
  }

  Serial.print("Valve: ");
  Serial.println(valveState ? "ON" : "OFF");
}

// ================= BLYNK VALVE BUTTON V2 =================

BLYNK_WRITE(V2)
{
  int value = param.asInt();

  if (value == 1 && leakageDetected)
  {
    Blynk.virtualWrite(V2, 0);
    setValve(false);
    Serial.println("Valve ON blocked: leakage active.");
    return;
  }

  setValve(value == 1);
}

// ================= BLYNK LEAKAGE RESET V6 =================

BLYNK_WRITE(V6)
{
  if (param.asInt() == 1)
  {
    // Clear only when the sensor is no longer indicating leakage.
    if (soilMoisture < SOIL_LEAK_THRESHOLD)
    {
      leakageDetected = false;
      leakageTimerRunning = false;

      Blynk.virtualWrite(V5, 0);
      Serial.println("Leakage alarm reset.");
    }
    else
    {
      Serial.println("Reset blocked: soil sensor still indicates leakage.");
      Blynk.virtualWrite(V5, 1);
    }

    // Keep the valve OFF after reset.
    setValve(false);
    Blynk.virtualWrite(V2, 0);
    Blynk.virtualWrite(V6, 0);
  }
}

// ================= READ SOIL SENSOR =================

void readSoilSensor()
{
  // Average readings to reduce ADC noise.
  unsigned long sum = 0;

  for (int i = 0; i < 10; i++)
  {
    sum += analogRead(SOIL_SENSOR_PIN);
    delay(2);
  }

  int rawValue = sum / 10;

  if (WET_GIVES_LOWER_ADC)
  {
    soilMoisture = map(rawValue, SOIL_DRY_ADC, SOIL_WET_ADC, 0, 100);
  }
  else
  {
    soilMoisture = map(rawValue, SOIL_WET_ADC, SOIL_DRY_ADC, 0, 100);
  }

  soilMoisture = constrain(soilMoisture, 0, 100);

  if (Blynk.connected())
  {
    Blynk.virtualWrite(V1, soilMoisture);
  }

  Serial.print("Soil ADC: ");
  Serial.print(rawValue);
  Serial.print(" | Moisture: ");
  Serial.print(soilMoisture);
  Serial.println("%");
}

// ================= FLOW CALCULATION =================

void calculateFlow()
{
  unsigned long currentTime = millis();
  unsigned long elapsed = currentTime - lastFlowCalculation;

  if (elapsed >= 1000)
  {
    noInterrupts();
    unsigned long pulses = pulseCount;
    pulseCount = 0;
    interrupts();

    float litres = pulses / PULSES_PER_LITRE;

    // Flow rate in litres per second.
    flowRate = litres / (elapsed / 1000.0);

    if (pulses > 0)
    {
      totalLitres += litres;
    }

    lastFlowCalculation = currentTime;

    if (Blynk.connected())
    {
      Blynk.virtualWrite(V0, flowRate);
      Blynk.virtualWrite(V4, totalLitres);
    }

    Serial.print("Pulses: ");
    Serial.println(pulses);

    Serial.print("Flow Rate: ");
    Serial.print(flowRate, 3);
    Serial.println(" L/s");

    Serial.print("Total Water: ");
    Serial.print(totalLitres, 3);
    Serial.println(" L");
  }
}

// ================= LEAKAGE DETECTION =================

void checkLeakage()
{
  if (leakageDetected)
  {
    return;
  }

  if (soilMoisture >= SOIL_LEAK_THRESHOLD)
  {
    if (!leakageTimerRunning)
    {
      leakageTimerRunning = true;
      leakageStartTime = millis();
    }

    if (millis() - leakageStartTime >= LEAK_CONFIRM_TIME)
    {
      leakageDetected = true;
      leakageTimerRunning = false;

      // Immediately switch the valve OFF.
      setValve(false);

      if (Blynk.connected())
      {
        Blynk.virtualWrite(V2, 0);
        Blynk.virtualWrite(V3, 0);
        Blynk.virtualWrite(V5, 1);

        Blynk.logEvent(
          "water_leakage",
          "Leakage at " + placeName +
          ". Soil moisture: " + String(soilMoisture) +
          "%. Valve switched OFF."
        );
      }

      Serial.println("!!! WATER LEAKAGE DETECTED !!!");
      Serial.println("Valve switched OFF.");
    }
  }
  else
  {
    leakageTimerRunning = false;
  }
}

// ================= PERIODIC SENSOR TASK =================

void sendSensorData()
{
  readSoilSensor();
  checkLeakage();
}

// ================= BLYNK RECONNECT SYNC =================

BLYNK_CONNECTED()
{
  // Keep the physical valve OFF on reconnection
  // if leakage is active. Otherwise sync the status.
  Blynk.virtualWrite(V2, valveState ? 1 : 0);
  Blynk.virtualWrite(V3, valveState ? 1 : 0);
  Blynk.virtualWrite(V5, leakageDetected ? 1 : 0);
  Blynk.virtualWrite(V0, flowRate);
  Blynk.virtualWrite(V1, soilMoisture);
  Blynk.virtualWrite(V4, totalLitres);
}

// ================= SETUP =================

void setup()
{
  Serial.begin(115200);
  delay(300);

  pinMode(RELAY_PIN, OUTPUT);

  // Set valve OFF before network initialization.
  digitalWrite(RELAY_PIN, RELAY_OFF);
  valveState = false;

  pinMode(FLOW_SENSOR_PIN, INPUT_PULLUP);

  analogReadResolution(12); // ESP32 ADC: 0-4095

  attachInterrupt(
    digitalPinToInterrupt(FLOW_SENSOR_PIN),
    flowPulse,
    FALLING
  );

  lastFlowCalculation = millis();

  Serial.println("Smart Water Leakage System");
  Serial.println("Starting Wi-Fi and Blynk...");

  Blynk.begin(
    BLYNK_AUTH_TOKEN,
    ssid,
    pass
  );

  timer.setInterval(1000L, sendSensorData);

  Serial.println("System ready.");
}

// ================= MAIN LOOP =================

void loop()
{
  Blynk.run();
  timer.run();
  calculateFlow();
}
