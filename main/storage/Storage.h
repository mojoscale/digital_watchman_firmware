#pragma once
#include <string>
#include <vector>
#include <esp_err.h>
#include <nvs.h>
#include <nvs_flash.h>

class Storage {
public:
    Storage();
    bool begin();

    // String operations
    bool saveString(const std::string& key, const std::string& value);
    std::string loadString(const std::string& key, const std::string& defaultValue = "");

    // Numeric operations
    bool saveUInt32(const std::string& key, uint32_t value);
    uint32_t loadUInt32(const std::string& key, uint32_t defaultValue = 0);

    // Binary operations (for model file)
    bool saveBlob(const std::string& key, const std::vector<uint8_t>& data);
    bool loadBlob(const std::string& key, std::vector<uint8_t>& out);

    // Chunked model support
    bool saveBlobChunked(const std::string& key, const uint8_t* data, size_t size, size_t chunkSize = 1500);
    bool loadBlobChunked(const std::string& key, std::vector<uint8_t>& out);

private:
    nvs_handle_t handle;
    const char* NAMESPACE = "watchman";
};
