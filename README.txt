MYTREE V4 — DEPLOYMENT NOTES

Files: index.html, manifest.json, sw.js. Upload the extracted files to the ROOT of the existing GitHub repository (replace same-named files). Do not upload only the ZIP.

Implemented in this version:
- Existing Firebase anonymous-auth tree profile sync path preserved: users/{uid}/trees. Existing local key mytree_v2 retained to preserve profiles.
- Tree registration, profiles, photos, device ID, JSON export.
- Marathi/English UI toggle for key headings.
- Live weather lookup using Open-Meteo geocoding and forecast endpoints (internet required; no API key).
- Basic forecast-threshold informational signals; not official emergency alerts. Follow IMD/local authorities.
- Expanded starter tree knowledge and symptom reference.
- Rule-based farmer-help chatbot demo (NOT a generative AI service).
- Environmental dashboard, registered tree counts and clearly labelled illustrative map placeholders.

Not yet implemented / not real data:
- ESP32 sensor ingestion and live device readings.
- Official disaster-warning feed. Open-Meteo forecasts are supplementary, not IMD alerts.
- Live pollution/deforestation/global warming map layers. Map is a labelled demo placeholder.
- Validated CO2 sequestration, oxygen production or pollution-removal calculations. Sensors do not measure these values.
- Disease image dataset / automated diagnosis.
- Connected generative AI chatbot.

IMPORTANT SECURITY:
The current Firebase rules described during setup (auth != null) allow every authenticated user broad read/write access. This is not suitable for a public deployment. Before public launch, replace them with per-user rules and a separate secure device-write design. Do not put Firebase service-account keys in this website.

DEPLOY: GitHub repo -> Add file -> Upload files -> select extracted files -> Commit. Confirm index.html timestamp changes. GitHub Pages should deploy from main/root. Clear the site data or unregister the old service worker if an old cached version remains.
