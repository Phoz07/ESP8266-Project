#define BLYNK_TEMPLATE_ID "TMPL6ji8eh0Ni"
#define BLYNK_TEMPLATE_NAME "Quickstart Template"
#define BLYNK_AUTH_TOKEN "IeVexskMA-7AUy_KCPAqDj_OMF2HemN_"

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char ssid[] = "Sakditad";
char pass[] = "12345678";

#define MQ2_PIN A0

int sensorValue = 0;
int smokeThreshold = 700;

BlynkTimer timer;

String getUptimeString() {
  unsigned long runMillis = millis();
  unsigned long allSeconds = runMillis / 1000;
  int runHours = allSeconds / 3600;
  int secsRemaining = allSeconds % 3600;
  int runMinutes = secsRemaining / 60;
  int runSeconds = secsRemaining % 60;

  char buf[20];
  sprintf(buf, "%02d:%02d:%02d", runHours, runMinutes, runSeconds);
  return String(buf);
}

void sendSensorData() {
  int sensorValue = analogRead(MQ2_PIN);
  Blynk.virtualWrite(V1, sensorValue);

  String uptime = getUptimeString();
  Blynk.virtualWrite(V2, uptime);

  Serial.print("Uptime: ");
  Serial.print(uptime);
  Serial.print(" | Smoke: ");
  Serial.println(sensorValue);

  if (sensorValue > smokeThreshold) {
    static unsigned long lastTrigger = 0;
    if (millis() - lastTrigger > 15000) {
      Blynk.logEvent("smoke_alert", "อันตราย! ตรวจพบควันไฟ!");
      Blynk.logEvent("smoke_alert");
      lastTrigger = millis();
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(MQ2_PIN, INPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(30000L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run();
}