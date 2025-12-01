#include "WatchmanOrchestrator.h"
#include "Logger.h"
#include "storage/Storage.h"

// Storage instance
static Storage storage;

bool WatchmanOrchestrator::init()
{
    Logger::info("Initializing Watchman Orchestrator...");

    // ---------------------------------------------------
    // 1. INIT STORAGE (NVS + SPIFFS)
    // ---------------------------------------------------
    if (!storage.begin()) {
        Logger::error("Storage initialization failed!");
        return false;
    }
    Logger::info("Storage initialized.");

    // ---------------------------------------------------
    // 2. CHECK WI-FI CREDENTIALS
    // ---------------------------------------------------
    std::string ssid = storage.loadString("wifi_ssid", "");
    std::string pass = storage.loadString("wifi_password", "");

    if (ssid.empty()) {
        Logger::warn("No WiFi SSID found in storage.");
    } else {
        Logger::info(std::string("Stored WiFi SSID: ") + ssid);
    }

    if (pass.empty()) {
        Logger::warn("No WiFi Password found in storage.");
    } else {
        Logger::info("Stored WiFi Password: [hidden]");
    }

    // ---------------------------------------------------
    // At this point you only asked to *check* credentials
    // No WiFi connect logic is executed here.
    // ---------------------------------------------------

    Logger::info("Init complete (storage-only path).");
    return true;
}

void WatchmanOrchestrator::run()\
{

}
