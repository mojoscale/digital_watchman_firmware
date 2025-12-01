#include "WatchmanOrchestrator.h"
#include "Logger.h"

extern "C" {
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
}

extern "C" void app_main(void)
{
    Logger::init();
    Logger::info("Booting Watchman Firmware...");

    static WatchmanOrchestrator orchestrator;

    if (!orchestrator.init()) {
        Logger::error("Failed to initialize system. Halting.");
        while (true) {
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }

    Logger::info("Initialization complete. Starting main loop.");

    orchestrator.run();

    Logger::error("orchestrator.run() returned unexpectedly.");
    while (true) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
