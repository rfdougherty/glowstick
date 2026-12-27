#if defined(ESP32)
#include <esp_ota_ops.h>
#include <esp_random.h>

#include "board_pins.h"
#include "platform.h"

namespace plat {

uint32_t random32() { return esp_random(); }
void restart() {
  ESP.restart();
  for (;;) {
  }
}

String info() {
  return String(ESP.getChipModel()) + " rev " + ESP.getChipRevision() + ", " + ESP.getCpuFreqMHz() +
         " MHz, heap free " + ESP.getFreeHeap();
}

uint32_t boardTempMv() { return analogReadMilliVolts(pins::kTempSense); }
uint32_t freeHeap() { return ESP.getFreeHeap(); }
const char* firmwareSlot() { return esp_ota_get_running_partition()->label; }

static_assert(sizeof(SemaphoreHandle_t) <= 32, "Mutex storage");
void Mutex::init() { *reinterpret_cast<SemaphoreHandle_t*>(storage_) = xSemaphoreCreateMutex(); }
void Mutex::lock() { xSemaphoreTake(*reinterpret_cast<SemaphoreHandle_t*>(storage_), portMAX_DELAY); }
void Mutex::unlock() { xSemaphoreGive(*reinterpret_cast<SemaphoreHandle_t*>(storage_)); }

namespace {
void trampoline(void* fn) { reinterpret_cast<void (*)()>(fn)(); }
}  // namespace

void startRender(void (*fn)()) {
  xTaskCreatePinnedToCore(trampoline, "render", 6144, reinterpret_cast<void*>(fn), 3, nullptr, 1);
}

// One FreeRTOS tick is 1 ms on Arduino-ESP32, so the period is rounded to whole ticks.
Periodic::Periodic(uint32_t periodUs) : periodUs_(periodUs) { next_ = xTaskGetTickCount(); }
void Periodic::wait() {
  TickType_t wake = (TickType_t)next_;
  const TickType_t ticks = pdMS_TO_TICKS(periodUs_ / 1000) ? pdMS_TO_TICKS(periodUs_ / 1000) : 1;
  vTaskDelayUntil(&wake, ticks);
  next_ = wake;
}

}  // namespace plat
#endif
