#pragma once

#include <string>
#include <sstream>
#include <esp_log.h>

class Logger {
public:
    static void init(const char* tag = "WATCHMAN") {
        Logger::TAG = tag;
    }

    // INFO
    template<typename... Args>
    static void info(const Args&... args) {
        ESP_LOGI(TAG, "%s", concat(args...).c_str());
    }

    // WARN
    template<typename... Args>
    static void warn(const Args&... args) {
        ESP_LOGW(TAG, "%s", concat(args...).c_str());
    }

    // ERROR
    template<typename... Args>
    static void error(const Args&... args) {
        ESP_LOGE(TAG, "%s", concat(args...).c_str());
    }

    // DEBUG
    template<typename... Args>
    static void debug(const Args&... args) {
        ESP_LOGD(TAG, "%s", concat(args...).c_str());
    }

private:
    inline static const char* TAG = "WATCHMAN";

    // Utility: concatenate all arguments into a single string
    template<typename... Args>
    static std::string concat(const Args&... args) {
        std::stringstream ss;
        (ss << ... << args);   // fold expression (C++17+)
        return ss.str();
    }
};
