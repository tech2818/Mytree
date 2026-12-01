MyTree V2 Firebase-connected update

Firebase anonymous authentication and Realtime Database cloud profile sync are enabled in the web app.
Tree profiles are stored locally for offline convenience and synced under users/<anonymous UID>/trees.

IMPORTANT: The current starter Firebase rules previously set to auth != null allow any signed-in user to read/write broadly. Before public use, restrict rules to each UID and add device-specific authentication for ESP32. Do not place private service-account keys in this app.

Sensor readings are still simulated in the demo dashboard. ESP32 live readings, weather forecasts, push alerts, and validated environmental impact estimates are not yet integrated.
