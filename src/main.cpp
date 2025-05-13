#define BLYNK_TEMPLATE_ID "TMPL6BSW58z-_"
#define BLYNK_TEMPLATE_NAME "iot smart guard"
#define BLYNK_AUTH_TOKEN "QsH6DJVwHIDJli_j7bwHGFhbkmEib4Wx"

#include <Arduino.h>
#include <DHT.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// === WiFi & Blynk Auth Token ===
char auth[] = "QsH6DJVwHIDJli_j7bwHGFhbkmEib4Wx";
char ssid[] = "Jezina light 1";
char pass[] = "12345678";

// === Blynk Virtual Pins ===
#define V0 0  // Virtual Pin untuk sensor suara
#define V1 1  // Virtual Pin untuk sensor PIR
#define V2 2  // Virtual Pin untuk sensor suhu
#define V3 3  // Virtual Pin untuk sensor kelembaban

// === PIN SETUP ===
#define SOUND_PIN A0
#define DHT_PIN D1
#define PIR_PIN D2
#define DHT_LED D3
#define PIR_LED D4
#define SOUND_LED D5
#define BUZZER_PIN D6
#define BUTTON_PIN D7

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

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(PIR_PIN, INPUT);
  pinMode(SOUND_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(SOUND_LED, OUTPUT);
  pinMode(PIR_LED, OUTPUT);
  pinMode(DHT_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(SOUND_LED, LOW);
  digitalWrite(PIR_LED, LOW);
  digitalWrite(DHT_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // Enable watchdog timer
  ESP.wdtEnable(WDTO_8S);

  // Connect to WiFi and Blynk
  WiFi.begin(ssid, pass);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    ESP.wdtFeed();
  }
  Serial.println("\nconnected");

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
    digitalWrite(DHT_LED, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    motionTriggered = false;
    soundTriggered = false;
    tempTriggered = false;
    return;
  }

// === SENSOR SUARA ===
  // Moving average filter for sound sensor
  const int soundBufferSize = 5;
  static int soundBuffer[soundBufferSize] = {0};
  static int soundIndex = 0;
  static bool soundBufferFilled = false;

  int rawSoundValue = analogRead(SOUND_PIN);  // 0–1023
  soundBuffer[soundIndex] = map(rawSoundValue, 0, 1023, 0, 100);  // Normalisasi ke 0-100
  soundIndex = (soundIndex + 1) % soundBufferSize;
  if (soundIndex == 0) soundBufferFilled = true;

  int soundSum = 0;
  int count = soundBufferFilled ? soundBufferSize : soundIndex;
  for (int i = 0; i < count; i++) {
    soundSum += soundBuffer[i];
  }
  int soundValue = soundSum / count;

  if (soundValue > 70) {
    digitalWrite(SOUND_LED, HIGH);
    soundTriggered = true;
  } else {
    digitalWrite(SOUND_LED, LOW);
    soundTriggered = false;
  }

  // === SENSOR PIR ===
  motionTriggered = digitalRead(PIR_PIN);
  Serial.println("Motion:" + String(motionTriggered));
  digitalWrite(PIR_LED, motionTriggered ? HIGH : LOW);

  // === SENSOR SUHU/KELEMBABAN ===
  int temp = dht.readTemperature();
  int hum = dht.readHumidity();
  if (!isnan(temp) && !isnan(hum) && (temp > 30 || hum > 70)) {
    digitalWrite(DHT_LED, HIGH);
    tempTriggered = true;
  } else {
    digitalWrite(DHT_LED, LOW);
    tempTriggered = false;
  }

  // === LOGIKA BUZZER ===
  if (motionTriggered || soundTriggered) {
    digitalWrite(BUZZER_PIN, LOW);  // karena buzzer negatif ke D7
  } else {
    digitalWrite(BUZZER_PIN, HIGH);
  }

  // Send sensor data to Blynk virtual pins
  Blynk.virtualWrite(V0, soundValue);
  Blynk.virtualWrite(V1, motionTriggered);
  Blynk.virtualWrite(V2, temp);
  Blynk.virtualWrite(V3, hum);

  delay(100); // loop stabil
}
