#pragma once

/* S3 displays have PSRAM. Keep the model and pattern tiles there to leave
 * internal RAM for Wi-Fi and the TLS handshake while the UI is active. */
#ifdef ESP_PLATFORM
#include "esp_attr.h"
#endif
#if defined(ESP_PLATFORM) && defined(CONFIG_IDF_TARGET_ESP32S3)
#define PX_UI_BSS EXT_RAM_BSS_ATTR
#else
#define PX_UI_BSS
#endif
