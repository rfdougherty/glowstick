// Web page + JSON API on port 80. See docs/API.md.
#pragma once

namespace web {
void begin();
void loop();  // performs a reboot requested by the API (after its reply has gone out)
}
