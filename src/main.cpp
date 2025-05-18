#define BLYNK_TEMPLATE_ID "TMPL6BSW58z-_"
#define BLYNK_TEMPLATE_NAME "iot smart guard"
#define BLYNK_AUTH_TOKEN "QsH6DJVwHIDJli_j7bwHGFhbkmEib4Wx"

#include <Arduino.h>
#include <DHT.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Blynk/BlynkTimer.h>
#include <ESP8266HTTPClient.h>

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

const char* xamppServerUrl = "http://192.168.1.6/iot-dashboard/receive_data.php";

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

void sendDataToXampp() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    WiFiClient client;
    http.begin(client, xamppServerUrl);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    int soundValue = analogRead(SOUND_PIN);
    bool motionNow = digitalRead(PIR_PIN);
    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    String postData = "sound=" + String(soundValue) +
                      "&motion=" + String(motionNow) +
                      "&temp=" + String(temp) +
                      "&hum=" + String(hum);

    int httpResponseCode = http.POST(postData);

    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("XAMPP Response: " + response);
    } else {
      Serial.println("Error sending data to XAMPP: " + String(httpResponseCode));
    }
    http.end();
  } else {
    Serial.println("WiFi not connected");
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
  digitalWrite(BUZZER_PIN, HIGH); // Buzzer off (logika terbalik)

  WiFi.begin(ssid, pass);
  Serial.print("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  Blynk.begin(auth, ssid, pass);

  timer.setInterval(3000L, sendDataToBlynk);  // Kirim setiap 3 detik
  timer.setInterval(1000L, sendDataToXampp);  // Kirim ke XAMPP setiap 1 detik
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
    digitalWrite(BUZZER_PIN, HIGH); 
    motionTriggered = false;
    soundTriggered = false;
    tempTriggered = false;
    return;
  }

  // Moving average filter untuk sensor suara
  int rawValue = analogRead(SOUND_PIN);       // Baca nilai analog (0 - 1023)
  int soundValue = map(rawValue, 0, 1023, 0, 100);    // Konversi ke 0-100 (opsional)

  Serial.print("Sound Level: ");
  Serial.println(soundValue);

  if (soundValue > 40) {
    Serial.println("Terdeteksi suara keras!");
    digitalWrite(SOUND_LED, HIGH);   // Nyalakan LED jika suara keras
    soundTriggered = true;
    delay(500);                    // Tahan LED nyala 0.5 detik
  } else {
    digitalWrite(SOUND_LED, LOW);    // Matikan LED jika tidak ada suara keras
    soundTriggered = false;
  }

  delay(100); // Delay untuk stabilitas pembacaan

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