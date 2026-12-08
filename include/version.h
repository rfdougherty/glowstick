#pragma once
// Firmware identity. Bump GLOW_FW_VERSION and rewrite GLOW_FW_NOTES with each release.

#define GLOW_FW_VERSION "0.2.0"
#define GLOW_FW_NOTES "PlatformIO rewrite: effect engine, Home Assistant over MQTT, web UI."

#ifndef GLOW_VARIANT
#define GLOW_VARIANT "dev"
#endif
#define GLOW_FW_BUILT __DATE__ " " __TIME__
