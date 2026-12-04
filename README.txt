MYTREE V5 — BOTTOM NAVIGATION UPDATE

Files: index.html, manifest.json, sw.js, README.txt.

This update is based on the supplied MyTree_V4.zip.
- Moves the existing navigation bar to a fixed bottom position.
- Keeps all nine existing sections accessible in a horizontally swipeable bottom bar.
- Highlights the currently selected section.
- Adds bottom safe-area spacing for phones with gesture navigation.
- Preserves the existing tree profiles, Firebase tree-profile sync code, weather lookup,
  tree library, tree-health reference, farmer-help demo and impact section.
- Updates the app title and service-worker cache name to V5 so the new shell can replace V4.

IMPORTANT — CURRENT LIMITATIONS:
- ESP32 live sensor ingestion is not implemented in this source yet. The Monitor section
  remains clearly labelled as demo until hardware integration is added and tested.
- The farmer assistant is rule-based, not a connected generative AI model.
- Environmental map layers are illustrative placeholders, not live map data.
- Firebase configuration is client-side. The broad auth != null rules previously used
  are not safe for a public launch. Configure per-user access rules and a secure device
  write pathway before public deployment.
- This is a navigation/layout update, not a claim that every planned feature is complete.

DEPLOY:
1. Extract this ZIP.
2. Upload all four files to the ROOT of the existing GitHub repository, replacing files
   with the same names.
3. Commit the changes and wait for GitHub Pages to deploy.
4. Reload the site. If an old version remains cached, close the installed PWA and
   clear the site's cached data, then reopen it.

Bottom navigation note: On narrow screens, swipe the bottom bar horizontally to reach
all nine sections. The navigation remains fixed while page content scrolls.
