#define BLYNK_TEMPLATE_ID "TMPL6BSW58z-_"
#define BLYNK_TEMPLATE_NAME "iot smart guard"
#define BLYNK_AUTH_TOKEN "QsH6DJVwHIDJli_j7bwHGFhbkmEib4Wx"

#include <Arduino.h>
#include <DHT.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <BlynkTimer.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Jezina light 1";
char pass[] = "12345678";

#define V0 0  // suara
#define V1 1  // PIR
#define V2 2  // suhu
#define V3 3  // kelembaban

#define SOUND_PIN A0
#define DHT_PIN D1
#define PIR_PIN D2
#define DHT_LED D3
#define PIR_LED D4
#define SOUND_LED D5
#define BUZZER_PIN D6
#define BUTTON_PIN D7

#define DHTTYPE DHT11
DHT dht(DHT_PIN, DHTTYPE);

bool systemOn = true;
unsigned long buttonPressTime = 0;
bool buttonHeld = false;

bool motionTriggered = false;
bool soundTriggered = false;
bool tempTriggered = false;

int lastSound = 0;
bool lastMotion = false;
float lastTemp = 0;
float lastHum = 0;

BlynkTimer timer;

void sendDataToBlynk() {
  int soundValue = analogRead(SOUND_PIN);
  bool motionNow = digitalRead(PIR_PIN);
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (abs(soundValue - lastSound) > 10) {
    Blynk.virtualWrite(V0, soundValue);
    lastSound = soundValue;
  }

  if (motionNow != lastMotion) {
    Blynk.virtualWrite(V1, motionNow);
    lastMotion = motionNow;
  }

  if (!isnan(temp) && abs(temp - lastTemp) > 1.0) {
    Blynk.virtualWrite(V2, temp);
    lastTemp = temp;
  }

  if (!isnan(hum) && abs(hum - lastHum) > 2.0) {
    Blynk.virtualWrite(V3, hum);
    lastHum = hum;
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
  pinMode(DHT_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  Blynk.begin(auth, ssid, pass);

  timer.setInterval(3000L, sendDataToBlynk);  
}

void loop() {
  Blynk.run();
  timer.run();

  static bool prevButtonState = HIGH;
  bool currButtonState = digitalRead(BUTTON_PIN);
  if (currButtonState == LOW && prevButtonState == HIGH) {
    buttonPressTime = millis();
    buttonHeld = true;
  } else if (currButtonState == LOW && buttonHeld && millis() - buttonPressTime >= 3000) {
    systemOn = !systemOn;
    Serial.println(systemOn ? "Sistem AKTIF" : "Sistem NONAKTIF");
    buttonHeld = false;
    delay(1000);  
  } else if (currButtonState == HIGH) {
    buttonHeld = false;
  }
  prevButtonState = currButtonState;

  if (!systemOn) {
    digitalWrite(SOUND_LED, LOW);
    digitalWrite(PIR_LED, LOW);
    digitalWrite(DHT_LED, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    motionTriggered = false;
    soundTriggered = false;
    tempTriggered = false;
    return;
  }

  const int soundBufferSize = 5;
  static int soundBuffer[soundBufferSize] = {0};
  static int soundIndex = 0;
  static bool soundBufferFilled = false;

  int rawSoundValue = analogRead(SOUND_PIN);
  soundBuffer[soundIndex] = map(rawSoundValue, 0, 1023, 0, 100);
  soundIndex = (soundIndex + 1) % soundBufferSize;
  if (soundIndex == 0) soundBufferFilled = true;

  int soundSum = 0;
  int count = soundBufferFilled ? soundBufferSize : soundIndex;
  for (int i = 0; i < count; i++) soundSum += soundBuffer[i];
  int soundValue = soundSum / count;

  if (soundValue > 50) {
    digitalWrite(SOUND_LED, HIGH);
    soundTriggered = true;
  } else {
    digitalWrite(SOUND_LED, LOW);
    soundTriggered = false;
  }

  motionTriggered = digitalRead(PIR_PIN);
  digitalWrite(PIR_LED, motionTriggered ? HIGH : LOW);

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  if (!isnan(temp) && !isnan(hum) && (temp > 30 || hum > 70)) {
    digitalWrite(DHT_LED, HIGH);
    tempTriggered = true;
  } else {
    digitalWrite(DHT_LED, LOW);
    tempTriggered = false;
  }

  if (motionTriggered || soundTriggered) {
    digitalWrite(BUZZER_PIN, LOW);  
  } else {
    digitalWrite(BUZZER_PIN, HIGH);
  }
}
#define BLYNK_TEMPLATE_NAME "iot smart guard"
#define BLYNK_AUTH_TOKEN "QsH6DJVwHIDJli_j7bwHGFhbkmEib4Wx"

#include <Arduino.h>
#include <DHT.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <BlynkTimer.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Jezina light 1";
char pass[] = "12345678";

#define V0 0  // suara
#define V1 1  // PIR
#define V2 2  // suhu
#define V3 3  // kelembaban

#define SOUND_PIN A0
#define DHT_PIN D1
#define PIR_PIN D2
#define DHT_LED D3
#define PIR_LED D4
#define SOUND_LED D5
#define BUZZER_PIN D6
#define BUTTON_PIN D7

#define DHTTYPE DHT11
DHT dht(DHT_PIN, DHTTYPE);

bool systemOn = true;
unsigned long buttonPressTime = 0;
bool buttonHeld = false;

bool motionTriggered = false;
bool soundTriggered = false;
bool tempTriggered = false;

int lastSound = 0;
bool lastMotion = false;
float lastTemp = 0;
float lastHum = 0;

BlynkTimer timer;

void sendDataToBlynk() {
  // Ambil data sensor sekali, simpan
  int soundValue = analogRead(SOUND_PIN);
  bool motionNow = digitalRead(PIR_PIN);
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // Kirim hanya jika berubah signifikan
  if (abs(soundValue - lastSound) > 10) {
    Blynk.virtualWrite(V0, soundValue);
    lastSound = soundValue;
  }

  if (motionNow != lastMotion) {
    Blynk.virtualWrite(V1, motionNow);
    lastMotion = motionNow;
  }

  if (!isnan(temp) && abs(temp - lastTemp) > 1.0) {
    Blynk.virtualWrite(V2, temp);
    lastTemp = temp;
  }

  if (!isnan(hum) && abs(hum - lastHum) > 2.0) {
    Blynk.virtualWrite(V3, hum);
    lastHum = hum;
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
  pinMode(DHT_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(SOUND_LED, LOW);
  digitalWrite(PIR_LED, LOW);
  digitalWrite(DHT_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  WiFi.begin(ssid, pass);
  Serial.print("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  Blynk.begin(auth, ssid, pass);

  timer.setInterval(3000L, sendDataToBlynk);  // Kirim setiap 3 detik
}

void loop() {
  Blynk.run();
  timer.run();

  // Tombol tahan 3 detik untuk ON/OFF sistem
  static bool prevButtonState = HIGH;
  bool currButtonState = digitalRead(BUTTON_PIN);
  if (currButtonState == LOW && prevButtonState == HIGH) {
    buttonPressTime = millis();
    buttonHeld = true;
  } else if (currButtonState == LOW && buttonHeld && millis() - buttonPressTime >= 3000) {
    systemOn = !systemOn;
    Serial.println(systemOn ? "Sistem AKTIF" : "Sistem NONAKTIF");
    buttonHeld = false;
    delay(1000);  // Debounce delay
  } else if (currButtonState == HIGH) {
    buttonHeld = false;
  }
  prevButtonState = currButtonState;

  if (!systemOn) {
    digitalWrite(SOUND_LED, LOW);
    digitalWrite(PIR_LED, LOW);
    digitalWrite(DHT_LED, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    motionTriggered = false;
    soundTriggered = false;
    tempTriggered = false;
    return;
  }

  // Moving average filter untuk sensor suara
  const int soundBufferSize = 5;
  static int soundBuffer[soundBufferSize] = {0};
  static int soundIndex = 0;
  static bool soundBufferFilled = false;

  int rawSoundValue = analogRead(SOUND_PIN);
  soundBuffer[soundIndex] = map(rawSoundValue, 0, 1023, 0, 100);
  soundIndex = (soundIndex + 1) % soundBufferSize;
  if (soundIndex == 0) soundBufferFilled = true;

  int soundSum = 0;
  int count = soundBufferFilled ? soundBufferSize : soundIndex;
  for (int i = 0; i < count; i++) soundSum += soundBuffer[i];
  int soundValue = soundSum / count;

  if (soundValue > 50) {
    digitalWrite(SOUND_LED, HIGH);
    soundTriggered = true;
  } else {
    digitalWrite(SOUND_LED, LOW);
    soundTriggered = false;
  }

  // Sensor gerak PIR
  motionTriggered = digitalRead(PIR_PIN);
  digitalWrite(PIR_LED, motionTriggered ? HIGH : LOW);

  // Sensor suhu & kelembaban
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  if (!isnan(temp) && !isnan(hum) && (temp > 30 || hum > 70)) {
    digitalWrite(DHT_LED, HIGH);
    tempTriggered = true;
  } else {
    digitalWrite(DHT_LED, LOW);
    tempTriggered = false;
  }

  // Logika buzzer
  if (motionTriggered || soundTriggered) {
    digitalWrite(BUZZER_PIN, LOW);  // aktif karena logika terbalik
  } else {
    digitalWrite(BUZZER_PIN, HIGH);
  }
}
