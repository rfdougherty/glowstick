// Web page + JSON API on port 80. See docs/API.md.
// On the Pico the handlers run in the network interrupt (core 0): they must not block, and they
// leave flash writes to the main loop (settings.h).
#pragma once

namespace web {
void begin();
void beginSetup();  // Pico setup portal only: the Wi-Fi form instead of the lamp's page
void loop();        // performs a reboot requested by the API (after its reply has gone out)
bool uploading();   // a firmware upload is arriving
}
