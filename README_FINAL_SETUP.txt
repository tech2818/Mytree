MYTREE - FINAL DEMO PACKAGE (V7 BASE)

CONTENTS
- index.html: V7 web app with email/password sign-in, tree-device selection,
  monitor lock unless a registered tree has a device ID, and Firebase graphs.
- ESP32_MyTree_Final_Demo.ino: matching ESP32 demo firmware for your existing
  sensor wiring. It writes latest data and timestamped history to:
  devices/{DEVICE_ID}/latest and devices/{DEVICE_ID}/history
- firebase-rules-demo.json: the current starter rules format, for demo only.

BEFORE USE
1. In Firebase Console > Authentication > Sign-in method, enable Email/Password.
2. Open the website and create/sign in to your account. Use the same email you
   own, but do not place passwords in HTML, GitHub, sketches or this README.
3. In Firebase Realtime Database, apply the demo rules only for a supervised
   school demonstration. These rules allow any authenticated user to read/write
   all data. They are NOT production-secure and do not enforce per-tree ownership.
4. In ArduinoDroid, open the .ino file and install/select:
   DHT sensor library, Adafruit GFX, Adafruit SSD1306, ArduinoJson.
5. Fill WIFI_SSID, WIFI_PASSWORD, FIREBASE_API_KEY and DEVICE_ID in the sketch.
   Use the Firebase Web API key from the existing project's web config.
6. Register a tree in MyTree and enter exactly the same DEVICE_ID, e.g. esp32_01.
   Then open Monitor and select that tree.
7. Upload firmware. Latest values update every 30 seconds and history graphs
   collect one sample every 30 seconds. The first graph needs multiple samples.

IMPORTANT LIMITATIONS
- The firmware's timestamp currently uses device uptime (seconds since boot),
  not calendar time. Graphs still order readings, but labels are not real dates.
- Soil moisture % remains provisional until calibrated in representative soil.
- The Monitor lock is a user-interface gate. The current broad Firebase rules
  do not provide secure server-side authorization. Do not use for public launch.
- Email/password login must be enabled in Firebase before sign-in works.
- This package has not been tested on your physical board or deployed to your
  GitHub Pages site from this environment. Test the sketch and website before
  presenting it as fully operational.
- The dummy password previously shared is intentionally not embedded or reused.
