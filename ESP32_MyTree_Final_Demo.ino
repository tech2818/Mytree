/*
  MyTree ESP32 demo firmware
  Board: ESP32 Dev Module
  Libraries: DHT sensor library, Adafruit GFX, Adafruit SSD1306, ArduinoJson
  Wiring: DHT11 GPIO4, soil analog GPIO32, LDR analog GPIO35,
          OLED SDA GPIO21 / SCL GPIO22 (0x3C)
  Set Wi-Fi credentials and DEVICE_ID before uploading.
  This demo uses Firebase anonymous auth and the project's web API key.
  For a public/production deployment, replace broad database rules and
  implement per-device authorization before relying on access control.
*/
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* FIREBASE_API_KEY = "YOUR_FIREBASE_WEB_API_KEY";
const char* DATABASE_URL = "https://mytree-2818-default-rtdb.firebaseio.com";
const char* DEVICE_ID = "esp32_01"; // Must exactly match the ID entered in MyTree tree registration.

#define DHTPIN 4
#define DHTTYPE DHT11
#define SOIL_PIN 32
#define LDR_PIN 35
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define DRY_VALUE 3000
#define WET_VALUE 1500

DHT dht(DHTPIN, DHTTYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
String idToken = "";
unsigned long tokenAt = 0, lastUpload = 0, lastNtpAttempt = 0;
bool clockSynced = false;
const time_t VALID_EPOCH_MIN = 1700000000; // Rejects unset clocks (e.g. 1970).
const unsigned long UPLOAD_INTERVAL = 30000; // One history point every 30 seconds.

bool getAnonymousToken() {
  HTTPClient http;
  String url = String("https://identitytoolkit.googleapis.com/v1/accounts:signUp?key=") + FIREBASE_API_KEY;
  if (!http.begin(url)) return false;
  http.addHeader("Content-Type", "application/json");
  int code = http.POST("{\"returnSecureToken\":true}");
  String body = http.getString();
  http.end();
  if (code != 200) { Serial.printf("Auth failed: %d %s\n", code, body.c_str()); return false; }
  JsonDocument doc;
  if (deserializeJson(doc, body)) return false;
  idToken = doc["idToken"].as<String>();
  tokenAt = millis();
  Serial.println("Firebase anonymous auth OK");
  return idToken.length() > 0;
}

bool uploadReading(float t, float h, int soilRaw, float soilPct, int light, unsigned long epochSeconds) {
  if (WiFi.status() != WL_CONNECTED) return false;
  if (idToken.length() == 0 || millis() - tokenAt > 3000000UL) {
    if (!getAnonymousToken()) return false;
  }

  JsonDocument doc;
  if (isnan(t)) doc["temperature"] = nullptr; else doc["temperature"] = t;
  if (isnan(h)) doc["humidity"] = nullptr; else doc["humidity"] = h;
  doc["soilRaw"] = soilRaw;
  doc["soilMoisture"] = soilPct;
  doc["light"] = light;
  doc["timestamp"] = epochSeconds;
  String payload;
  serializeJson(doc, payload);

  String base = String(DATABASE_URL) + "/devices/" + DEVICE_ID;
  HTTPClient http;
  String auth = "?auth=" + idToken;
  if (!http.begin(base + "/latest.json" + auth)) return false;
  http.addHeader("Content-Type", "application/json");
  int latestCode = http.PUT(payload);
  http.end();

  HTTPClient hist;
  if (!hist.begin(base + "/history.json" + auth)) return latestCode == 200;
  hist.addHeader("Content-Type", "application/json");
  int historyCode = hist.POST(payload); // POST creates a unique timestamped Firebase child.
  hist.end();

  Serial.printf("Firebase latest=%d history=%d\n", latestCode, historyCode);
  return latestCode == 200 && historyCode == 200;
}

bool syncClockWithNTP() {
  // NTP sets the ESP32 system clock. Store UTC epoch seconds in Firebase;
  // the website/browser converts this to the viewer's local timezone.
  configTime(0, 0, "pool.ntp.org", "time.google.com", "time.cloudflare.com");
  Serial.println("Requesting network time (NTP)...");

  const unsigned long started = millis();
  time_t now = time(nullptr);
  while (now < VALID_EPOCH_MIN && millis() - started < 25000UL) {
    delay(500);
    now = time(nullptr);
    Serial.print(".");
  }
  Serial.println();

  clockSynced = (now >= VALID_EPOCH_MIN);
  if (clockSynced) {
    Serial.print("NTP synchronized. Unix timestamp: ");
    Serial.println((unsigned long)now);
  } else {
    Serial.println("NTP not available yet. Timestamp will remain 0; retrying in 5 minutes.");
  }
  return clockSynced;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  analogReadResolution(12);
  dht.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) Serial.println("OLED not detected");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting Wi-Fi");
  for (int i = 0; i < 30 && WiFi.status() != WL_CONNECTED; i++) {
    delay(500); Serial.print(".");
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Wi-Fi connected: "); Serial.println(WiFi.localIP());
    getAnonymousToken();
    lastNtpAttempt = millis();
    syncClockWithNTP();
  } else Serial.println("Wi-Fi not connected; sensor display continues.");
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int soilRaw = analogRead(SOIL_PIN);
  float soilPct = ((float)(DRY_VALUE - soilRaw) / (DRY_VALUE - WET_VALUE)) * 100.0;
  soilPct = constrain(soilPct, 0.0, 100.0);
  int lightRaw = analogRead(LDR_PIN);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0,0); display.println("MYTREE ESP32");
  display.print("Temp: "); if (isnan(temperature)) display.println("--"); else {display.print(temperature,1);display.println(" C");}
  display.print("Humidity: "); if (isnan(humidity)) display.println("--"); else {display.print(humidity,0);display.println(" %");}
  display.print("Soil: "); display.print(soilPct,0); display.println(" %");
  display.print("Light raw: "); display.println(lightRaw);
  display.print("WiFi: "); display.println(WiFi.status()==WL_CONNECTED?"Connected":"Offline");
  display.display();

  if (WiFi.status() == WL_CONNECTED && !clockSynced && millis() - lastNtpAttempt >= 300000UL) {
    lastNtpAttempt = millis();
    syncClockWithNTP();
  }

  if (millis() - lastUpload >= UPLOAD_INTERVAL) {
    lastUpload = millis();
    time_t now = time(nullptr);
    unsigned long stamp = (now >= VALID_EPOCH_MIN) ? (unsigned long)now : 0UL;
    if (stamp == 0) clockSynced = false;
    if (WiFi.status() == WL_CONNECTED) uploadReading(temperature, humidity, soilRaw, soilPct, lightRaw, stamp);
  }
  delay(2000);
}
