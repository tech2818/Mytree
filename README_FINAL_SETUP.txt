MYTREE V8 — CORRECTED DEMO PACKAGE

CONTENTS
- index.html: MyTree web app with email/password sign-in, tree-device selection,
  per-tree live monitor, history graphs and a provisional environmental estimate.
- ESP32_MyTree_Final_Demo.ino: ESP32 firmware for the current DHT11, soil, LDR
  and OLED wiring. It writes to devices/{DEVICE_ID}/latest and /history.
- firebase-rules-demo.json: demo-only rules.

SETUP
1. In Firebase Authentication, enable Email/Password sign-in.
2. In the website, create/sign in to your account. Never put passwords in source files.
3. In ArduinoDroid, install DHT sensor library, Adafruit GFX, Adafruit SSD1306
   and ArduinoJson (ArduinoJson 7 is expected by this sketch).
4. Set Wi-Fi name/password, Firebase Web API key and DEVICE_ID in the sketch.
5. Register a tree on the website and assign exactly the same device ID, e.g. esp32_01.
6. Before uploading, copy your existing working Wi-Fi credentials, Firebase Web API key, and your already-calibrated DRY_VALUE/WET_VALUE numbers into this sketch. Do not change soil calibration while fixing the clock. Keep the old sketch as a backup.
7. Upload the sketch. It requests NTP time sync after Wi-Fi connects (using three time servers). If time sync
   fails, timestamp is 0 and the website says time is not synchronized. It retries
   every five minutes while connected.
8. Check Serial Monitor at 115200 baud for Firebase latest/history HTTP status codes.
   Graphs need multiple successful history uploads before they show a useful line.
9. Deploy index.html and the existing web-app support files to the GitHub Pages root.

IMPORTANT
- This package has been corrected by source inspection, but has NOT been compiled
  with your exact ArduinoDroid board/core/library versions or tested on your ESP32.
  Keep your known-working sketch as a backup and test this one before relying on it.
- NTP uses UTC epoch time; the browser displays it in the viewer's local timezone.
- The tree score is a generic environmental indicator, not a biological diagnosis.
  It uses temperature, humidity and soil moisture only; thresholds are not species-specific.
- Soil percentage depends on calibration.
- The current Firebase demo rules allow broad authenticated access. They are NOT safe
  for public launch. Use per-user database rules and a secure device-write design.
- The monitor lock is a UI feature, not server-side authorization.
- Map layers are illustrative, farmer helper is rule-based, and CO2/O2 are not measured.
