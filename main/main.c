#include "esp_partition.h"
#include "esp_log.h"
#include <string.h>

#define TAG "FLASH_DEMO"

void write_hello_flash() {
    const esp_partition_t *part = 
        esp_partition_find_first(ESP_PARTITION_TYPE_DATA, 
                                 ESP_PARTITION_SUBTYPE_ANY, 
                                 "hello");

    if (!part) {
        ESP_LOGE(TAG, "Partition not found!");
        return;
    }

    const char *msg = "Hello World";
    size_t len = strlen(msg) + 1;  // include null terminator

    // Flash erase (erase in 4096-byte sectors)
    esp_partition_erase_range(part, 0, 4096);

    // Write string to flash
    esp_partition_write(part, 0, msg, len);

    ESP_LOGI(TAG, "Hello World written to flash!");
}

void read_hello_flash() {
    const esp_partition_t *part = 
        esp_partition_find_first(ESP_PARTITION_TYPE_DATA, 
                                 ESP_PARTITION_SUBTYPE_ANY, 
                                 "hello");
    if (!part) {
        ESP_LOGE(TAG, "Partition not found!");
        return;
    }

    char buffer[64];
    esp_partition_read(part, 0, buffer, sizeof(buffer));

    ESP_LOGI(TAG, "Read from flash: %s", buffer);
}

// ENTRY POINT
void app_main(void) {
    write_hello_flash();
    read_hello_flash();
}
