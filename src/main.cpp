#define BLYNK_TEMPLATE_ID "TMPL6BSW58z-_"
#define BLYNK_TEMPLATE_NAME "iot smart guard"
#define BLYNK_AUTH_TOKEN "QsH6DJVwHIDJli_j7bwHGFhbkmEib4Wx"

#include <Arduino.h>
#include <DHT.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <ESP8266HTTPClient.h>  // Added for HTTP client

// === WiFi & Blynk Auth Token ===
char auth[] = "QsH6DJVwHIDJli_j7bwHGFhbkmEib4Wx";
char ssid[] = "Jezina Light 1";
char pass[] = "12345678";

// XAMPP server IP and dashboard path
const char* xamppServer = "http://192.168.1.6/dashboard";

// === Blynk Virtual Pins ===
#define V0 0  // Virtual Pin untuk sensor suara
#define V1 1  // Virtual Pin untuk sensor PIR
#define V2 2  // Virtual Pin untuk sensor suhu
#define V3 3  // Virtual Pin untuk XAMPP dashboard status (new)

// === PIN SETUP ===
#define SOUND_PIN A0
#define PIR_PIN D4
#define DHT_PIN D1
#define BUZZER_PIN D6
#define SOUND_LED D8
#define PIR_LED D7
#define TEMP_LED D5
#define BUTTON_PIN D2

// === SENSOR SETUP ===
#define DHTTYPE DHT11
DHT dht(DHT_PIN, DHTTYPE);

// === LOGIC FLAGS ===
bool systemOn = true;
unsigned long buttonPressTime = 0;
bool buttonHeld = false;

// === TRIGGER FLAGS ===
bool motionTriggered = false;
bool soundTriggered = false;
bool tempTriggered = false;

// Timing for XAMPP dashboard fetch
unsigned long lastXamppFetch = 0;
const unsigned long xamppFetchInterval = 30000; // 30 seconds

void fetchXAMPPDashboard() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(xamppServer);
    int httpCode = http.GET();
    if (httpCode > 0) {
      if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        Serial.println("XAMPP Dashboard fetched successfully:");
        Serial.println(payload.substring(0, 200)); // Print first 200 chars for brevity
        // Optionally, send a status to Blynk virtual pin V3
        Blynk.virtualWrite(V3, "Dashboard fetched");
      } else {
        Serial.printf("Failed to fetch XAMPP dashboard, HTTP code: %d\n", httpCode);
        Blynk.virtualWrite(V3, "Fetch failed");
      }
    } else {
      Serial.printf("HTTP GET failed, error: %s\n", http.errorToString(httpCode).c_str());
      Blynk.virtualWrite(V3, "Fetch error");
    }
    http.end();
  } else {
    Serial.println("WiFi not connected");
    Blynk.virtualWrite(V3, "WiFi disconnected");
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(PIR_PIN, INPUT);
  pinMode(SOUND_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(SOUND_LED, OUTPUT);
  pinMode(PIR_LED, OUTPUT);
  pinMode(TEMP_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(SOUND_LED, LOW);
  digitalWrite(PIR_LED, LOW);
  digitalWrite(TEMP_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // Connect to WiFi and Blynk
  WiFi.begin(ssid, pass);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  // === HANDLE BUTTON (Tahan 3 detik untuk ON/OFF sistem) ===
  if (digitalRead(BUTTON_PIN) == LOW) {
    if (!buttonHeld) {
      buttonPressTime = millis();
      buttonHeld = true;
    } else if (millis() - buttonPressTime >= 3000) {
      systemOn = !systemOn;
      Serial.println(systemOn ? "Sistem AKTIF" : "Sistem NONAKTIF");
      delay(1000);  // debouncing
    }
  } else {
    buttonHeld = false;
  }

  if (!systemOn) {
    // Matikan semua output dan reset flags
    digitalWrite(SOUND_LED, LOW);
    digitalWrite(PIR_LED, LOW);
    digitalWrite(TEMP_LED, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    motionTriggered = false;
    soundTriggered = false;
    tempTriggered = false;
    return;
  }

  // === SENSOR SUARA ===
  int soundValue = analogRead(SOUND_PIN);  // 0–1023
  if (soundValue > 600) {
    digitalWrite(SOUND_LED, HIGH);
    soundTriggered = true;
  } else {
    digitalWrite(SOUND_LED, LOW);
    soundTriggered = false;
  }

  // === SENSOR PIR ===
  motionTriggered = digitalRead(PIR_PIN);
  digitalWrite(PIR_LED, motionTriggered ? HIGH : LOW);

  // === SENSOR SUHU/KELEMBABAN ===
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  if (!isnan(temp) && !isnan(hum) && (temp > 30.0 || hum > 70.0)) {
    digitalWrite(TEMP_LED, HIGH);
    tempTriggered = true;
  } else {
    digitalWrite(TEMP_LED, LOW);
    tempTriggered = false;
  }

  // === LOGIKA BUZZER ===
  if (motionTriggered || soundTriggered || tempTriggered) {
    digitalWrite(BUZZER_PIN, LOW);  // karena buzzer negatif ke D7
  } else {
    digitalWrite(BUZZER_PIN, HIGH);
  }

  // Send sensor data to Blynk virtual pins
  Blynk.virtualWrite(V0, soundValue);
  Blynk.virtualWrite(V1, motionTriggered);
  Blynk.virtualWrite(V2, temp);

  // Periodically fetch XAMPP dashboard
  if (millis() - lastXamppFetch > xamppFetchInterval) {
    lastXamppFetch = millis();
    fetchXAMPPDashboard();
  }

  delay(100); // loop stabil
}
