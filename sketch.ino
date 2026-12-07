#define BLYNK_TEMPLATE_ID "TMPL343DihRgT"
#define BLYNK_TEMPLATE_NAME "Gas Leakage Detection"
#define BLYNK_AUTH_TOKEN "VEeQu2yR9lEXE8nkRbrssWSdHq_5OSXQ"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

// Sensor pins
#define MQ135_PIN 34
#define MQ6_PIN   35
#define DHT_PIN   15
#define DHT_TYPE  DHT22

// Output pins
#define RED_LED    18
#define YELLOW_LED 19
#define GREEN_LED  21
#define BUZZER_PIN 23

#define WARNING_LEVEL 350
#define DANGER_LEVEL 650

DHT dht(DHT_PIN, DHT_TYPE);
BlynkTimer timer;

int gas135 = 0;
int gas6 = 0;
int gasLevel = 0;
int previousStatus = -1;

float temperature = 0;
float humidity = 0;

void setIndicators(bool red, bool yellow,
                   bool green, bool buzzer) {
  digitalWrite(RED_LED, red);
  digitalWrite(YELLOW_LED, yellow);
  digitalWrite(GREEN_LED, green);
  digitalWrite(BUZZER_PIN, buzzer);
}

void checkBlynk() {
  if (WiFi.status() == WL_CONNECTED && !Blynk.connected()) {
    Serial.println("Connecting to Blynk...");
    Blynk.connect(1000);
  }
}

void readSensors() {
  int raw135 = analogRead(MQ135_PIN);
  int raw6 = analogRead(MQ6_PIN);

  // Approximate simulation scaling
  gas135 = constrain(
    (int)(raw135 * 660.0 / 4095.0), 0, 1000);

  gas6 = map(raw6, 0, 4095, 0, 1000);

  gasLevel = max(gas135, gas6);

  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  Serial.println("--------------------------");
  Serial.print("MQ135: ");
  Serial.println(gas135);

  Serial.print("MQ6: ");
  Serial.println(gas6);

  Serial.print("Gas Level: ");
  Serial.println(gasLevel);

  int currentStatus;

  if (gasLevel >= DANGER_LEVEL) {
    currentStatus = 2;
    setIndicators(true, false, false, true);
    Serial.println("DANGER: GAS LEAKAGE DETECTED!");
  }
  else if (gasLevel >= WARNING_LEVEL) {
    currentStatus = 1;
    setIndicators(false, true, false, false);
    Serial.println("WARNING: GAS LEVEL HIGH");
  }
  else {
    currentStatus = 0;
    setIndicators(false, false, true, false);
    Serial.println("SAFE: NORMAL AIR CONDITION");
  }

  if (!isnan(temperature)) {
    Serial.print("Temperature: ");
    Serial.println(temperature);
  }

  if (!isnan(humidity)) {
    Serial.print("Humidity: ");
    Serial.println(humidity);
  }

  if (Blynk.connected()) {
    Blynk.virtualWrite(V0, gas135);
    Blynk.virtualWrite(V1, gas6);

    if (!isnan(temperature))
      Blynk.virtualWrite(V2, temperature);

    if (!isnan(humidity))
      Blynk.virtualWrite(V3, humidity);

    if (currentStatus == 0)
      Blynk.virtualWrite(V4, "SAFE");
    else if (currentStatus == 1)
      Blynk.virtualWrite(V4, "WARNING");
    else
      Blynk.virtualWrite(V4, "DANGER");

    // Send notification only when status changes
    if (currentStatus != previousStatus) {
      Serial.print("Status changed: ");
Serial.println(currentStatus);

if (Blynk.connected()) {
  Serial.println("Sending Blynk notification...");

  if (currentStatus == 1) {
    Blynk.logEvent("gas_alert",
      "WARNING! Gas level is increasing.");
  }
  else if (currentStatus == 2) {
    Blynk.logEvent("gas_alert",
      "DANGER! Harmful gas leakage detected!");
  }
  else {
    Blynk.logEvent("gas_alert",
      "Gas level returned to SAFE.");
  }
}
else {
  Serial.println("Blynk is disconnected!");
}
    }
  }

  previousStatus = currentStatus;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("HARMFUL GAS LEAKAGE DETECTION");
  Serial.println("ESP32 INITIALIZING...");

  analogReadResolution(12);

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  setIndicators(false, false, true, false);

  dht.begin();

  // Wi-Fi and Blynk configuration
  WiFi.begin(ssid, pass);
  Blynk.config(BLYNK_AUTH_TOKEN);

  timer.setInterval(2000L, readSensors);
  timer.setInterval(10000L, checkBlynk);

  Serial.println("SYSTEM STARTED");
  Serial.println("Connecting to Wi-Fi...");
}

void loop() {
  if (Blynk.connected()) {
    Blynk.run();
  }

  timer.run();
}
