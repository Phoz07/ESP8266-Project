#define BLYNK_TEMPLATE_ID "TMPL6ji8eh0Ni"
#define BLYNK_TEMPLATE_NAME "Quickstart Template"
#define BLYNK_AUTH_TOKEN "IeVexskMA-7AUy_KCPAqDj_OMF2HemN_"

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char ssid[] = "Genial";     // ⚠️ ต้องเป็น 2.4GHz
char pass[] = "Geni@l020254";

#define MQ2_PIN A0
#define BUZZER_PIN D5

BlynkTimer timer;

// ====== PARAMETER ที่จูนแล้ว ======
float emaValue = 0;
float alpha = 0.15;          // ความนิ่ง (0.1–0.2 ดีสุด)
int baseline = 0;
int triggerOffset = 250;     // เผื่อจริง (ไม่ false alarm)
int hysteresis = 60;

// ====== STATE ======
bool smokeDetected = false;
bool eventSent = false;

// ---------- CALIBRATION ----------
void calibrateMQ2() {
  Serial.println("Warming MQ-2 & Calibrating (15s)...");
  long sum = 0;

  for (int i = 0; i < 150; i++) {
    sum += analogRead(MQ2_PIN);
    delay(100);
  }

  baseline = sum / 150;
  emaValue = baseline;

  Serial.print("Baseline: ");
  Serial.println(baseline);
  Serial.print("Trigger: ");
  Serial.println(baseline + triggerOffset);
}

// ---------- SENSOR LOOP ----------
void smokeTask() {
  int raw = analogRead(MQ2_PIN);

  // EMA filter (แทน resistor + capacitor)
  emaValue = (alpha * raw) + ((1 - alpha) * emaValue);

  int triggerHigh = baseline + triggerOffset;
  int triggerLow  = triggerHigh - hysteresis;

  Serial.print("RAW: ");
  Serial.print(raw);
  Serial.print(" | EMA: ");
  Serial.println((int)emaValue);

  Blynk.virtualWrite(V1, (int)emaValue);

  // ---- Detect Smoke ----
  if (!smokeDetected && emaValue > triggerHigh) {
    smokeDetected = true;
    digitalWrite(BUZZER_PIN, HIGH);

    if (!eventSent) {
      Blynk.logEvent("smoke_alert", "🔥 Smoke detected!");
      eventSent = true;
    }
  }

  // ---- Clear Smoke ----
  if (smokeDetected && emaValue < triggerLow) {
    smokeDetected = false;
    digitalWrite(BUZZER_PIN, LOW);
    eventSent = false;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  calibrateMQ2();

  timer.setInterval(1000L, smokeTask);
}

void loop() {
  Blynk.run();
  timer.run();
}
