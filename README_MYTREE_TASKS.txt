MyTree V8 - MyTree Tasks update

New feature: MyTree Tasks
- Create a watering, fertilizer, or other tree-care task.
- Select one registered tree.
- Set the first reminder date and time.
- Choose once, daily, weekly, monthly, or every N days.
- Mark a repeating task Done to schedule its next occurrence; mark a one-time task Done to remove it.
- Delete tasks when no longer needed.
- Tasks sync to Firebase at users/{signed-in-uid}/tasks and are also cached in this browser.

Notifications limitation:
- Browser notification permission can be enabled with the Enable reminders button.
- Reminders are checked while the MyTree page is open. Browser notifications may appear if the page is in the background and permission is granted.
- This package does not include Firebase Cloud Messaging, a push server, or scheduled backend functions. Therefore it cannot guarantee notifications when the browser/app is fully closed or the phone is offline.

Install:
1. Keep a backup of the current GitHub Pages website files.
2. Replace the repository's index.html with this package's index.html.
3. Keep the existing manifest.json, ESP32 sketch, Firebase demo rules and service worker unless you intentionally update them.
4. Commit/push to GitHub Pages and reload the website. If an old page remains cached, close/reopen the site or clear its browser cache.
5. Sign in, open Overview > MyTree Tasks, add a task, and enable notifications.

Firebase data:
- Task data is stored per signed-in user under users/{uid}/tasks.
- Existing tree profiles remain under users/{uid}/trees.
- Do not make the database publicly writable. Use owner-scoped Firebase rules before public launch.

Care note:
- Watering and fertilizer intervals are user-scheduled reminders, not automatic agronomic recommendations. Set schedules according to tree species, age, soil, rainfall, season and local horticulture guidance. Check soil before watering and avoid applying fertilizer just because a reminder is due.
