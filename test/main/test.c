#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include <string.h>

static const char *TAG = "SOFT AP";

static void AP_event(void *arg, esp_event_base_t event_base, int32_t event_id, void* event_data)
{
    if(event_id == WIFI_EVENT_AP_STACONNECTED){
        ESP_LOGI(TAG,"DEVICE JOINED");
    }
    else if(event_id == WIFI_EVENT_AP_STADISCONNECTED){
        ESP_LOGI(TAG,"DEVICE LEFT");
    }
}

void AP_init()
{
    wifi_config_t AP_config = {
        .ap = {
            .ssid = "wifi 100% gratuit",
            .ssid_len = strlen("wifi 100% gratuit"),
            .password = "12345678",
            .channel = 6,
            .max_connection = 4,
            .authmode = WIFI_AUTH_WPA2_PSK
        },
    };

    esp_wifi_set_mode(WIFI_MODE_AP);
    esp_wifi_set_config(WIFI_IF_AP, &AP_config);
    esp_wifi_start();

    ESP_LOGI(TAG,"AP INIT MODE FINISHED");
}

void app_main(void)
{
    nvs_flash_init();

    esp_netif_init();
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_ap();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &AP_event, NULL);

    AP_init();
}
