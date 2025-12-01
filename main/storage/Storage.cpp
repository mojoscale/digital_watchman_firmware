#include "Storage.h"
#include <esp_log.h>
#include <cstring>

static const char* TAG = "Storage";

Storage::Storage() : handle(0) {}

bool Storage::begin() {
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES ||
        err == ESP_ERR_NVS_NEW_VERSION_FOUND) 
    {
        ESP_LOGW(TAG, "NVS partition error — erasing...");
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }

    if (err != ESP_OK) {
        ESP_LOGE(TAG, "NVS init failed: %s", esp_err_to_name(err));
        return false;
    }

    err = nvs_open(NAMESPACE, NVS_READWRITE, &handle);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to open namespace '%s': %s", NAMESPACE, esp_err_to_name(err));
        return false;
    }

    ESP_LOGI(TAG, "NVS storage ready");
    return true;
}

// ------------------------
// STRING OPERATIONS
// ------------------------
bool Storage::saveString(const std::string& key, const std::string& value) {
    esp_err_t err = nvs_set_str(handle, key.c_str(), value.c_str());
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "saveString(%s) failed: %s", key.c_str(), esp_err_to_name(err));
        return false;
    }
    nvs_commit(handle);
    return true;
}

std::string Storage::loadString(const std::string& key, const std::string& defaultValue) {
    size_t size = 0;
    esp_err_t err = nvs_get_str(handle, key.c_str(), nullptr, &size);

    if (err != ESP_OK) {
        return defaultValue;
    }

    std::string value;
    value.resize(size);
    err = nvs_get_str(handle, key.c_str(), value.data(), &size);

    if (err != ESP_OK) {
        return defaultValue;
    }

    // Remove trailing null
    if (!value.empty() && value.back() == '\0') {
        value.pop_back();
    }

    return value;
}

// ------------------------
// UINT32 OPERATIONS
// ------------------------
bool Storage::saveUInt32(const std::string& key, uint32_t value) {
    esp_err_t err = nvs_set_u32(handle, key.c_str(), value);
    if (err != ESP_OK) return false;
    nvs_commit(handle);
    return true;
}

uint32_t Storage::loadUInt32(const std::string& key, uint32_t defaultValue) {
    uint32_t out = 0;
    esp_err_t err = nvs_get_u32(handle, key.c_str(), &out);
    return (err == ESP_OK) ? out : defaultValue;
}

// ------------------------
// BLOB OPERATIONS
// ------------------------
bool Storage::saveBlob(const std::string& key, const std::vector<uint8_t>& data) {
    esp_err_t err = nvs_set_blob(handle, key.c_str(), data.data(), data.size());
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "saveBlob(%s) failed: %s", key.c_str(), esp_err_to_name(err));
        return false;
    }
    nvs_commit(handle);
    return true;
}

bool Storage::loadBlob(const std::string& key, std::vector<uint8_t>& out) {
    size_t required = 0;
    esp_err_t err = nvs_get_blob(handle, key.c_str(), nullptr, &required);

    if (err != ESP_OK) return false;

    out.resize(required);
    err = nvs_get_blob(handle, key.c_str(), out.data(), &required);

    return (err == ESP_OK);
}

// ------------------------
// CHUNKED BLOB SUPPORT
// ------------------------
bool Storage::saveBlobChunked(const std::string& key, const uint8_t* data, size_t size, size_t chunkSize) {
    size_t chunkCount = (size + chunkSize - 1) / chunkSize;

    // Save chunk count
    saveUInt32(key + "_count", chunkCount);

    for (size_t i = 0; i < chunkCount; i++) {
        size_t offset = i * chunkSize;
        size_t len = std::min(chunkSize, size - offset);
        std::string ckey = key + "_c" + std::to_string(i);
        std::vector<uint8_t> slice(data + offset, data + offset + len);
        saveBlob(ckey, slice);
    }

    return true;
}

bool Storage::loadBlobChunked(const std::string& key, std::vector<uint8_t>& out) {
    uint32_t chunkCount = loadUInt32(key + "_count", 0);
    if (chunkCount == 0) return false;

    out.clear();

    for (uint32_t i = 0; i < chunkCount; i++) {
        std::string ckey = key + "_c" + std::to_string(i);
        std::vector<uint8_t> temp;
        if (!loadBlob(ckey, temp)) return false;
        out.insert(out.end(), temp.begin(), temp.end());
    }

    return true;
}
