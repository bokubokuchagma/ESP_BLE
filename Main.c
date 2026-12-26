#include "esp_bt.h"
#include "esp_bluedroid.h"
#include "esp_bluetooth.h"
#include "esp_gap_ble_api.h"
#include "esp_gatt_api.h"

// UUIDs for service and characteristic
#define SERVICE_UUID "00001101-0000-1000-8000-00805F9B34FB"
#define CHARACTERISTIC_UUID "00001102-0000-1000-8000-00805F9B34FB"

// Service data (can be any value)
static uint8_t characteristic_data[] = {0x01, 0x02, 0x03, 0x04};

void app_init() {
    // Initialize Bluetooth
    esp_bluedroid_init();
    esp_bluedroid_start();

    // Initialize BLE
    esp_bt_controller_init();
    esp_bt_dev_set_name("BLE_JAMMER");

    // Set transmit power to maximum (10 dBm)
    int tx_power = 10;
    esp_ble_gap_set_tx_power(tx_power);

    // Create service and characteristic
    esp_gatt_create_service(SERVICE_UUID, 0, 0);
    esp_gatt_create_char(CHARACTERISTIC_UUID, ESP_GATT_CHAR_PROPERTIES_READ, 0, 0, 0);

    // Set characteristic value
    esp_gatt_set_char_value(CHARACTERISTIC_UUID, characteristic_data, 4);

    // Configure and start advertising
    esp_ble_advertise_config_t config = {
        .adv_data = {
            .data = {
                0x02, 0x11, 0x00, 0x00, 0x11, 0x01, 0x00, 0x00, 0x10, 0x00, 0x80, 0x00, 0x5F, 0x9B, 0x34, 0xFB
            },
            .len = 16
        },
        .scan_response = {
            .data = {
                0x02, 0x01, 0x02, 0x01, 0x03, 0x03, 0x04, 0x05
            },
            .len = 8
        },
        .max_adv_interval = 160,
        .min_adv_interval = 160,
        .adv_type = ADV_TYPE_GAP_ADV_NONCONN_ADV
    };

    esp_ble_gap_start_advertising(&config);
}

void app_main() {
    app_init();
}
