#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_http_server.h"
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

static esp_err_t root_get_handler(httpd_req_t *req)
{
    const char *html = "<html><body>hello world</body></html>";

    httpd_resp_set_type(req, "text/html");
    httpd_resp_send(req, html, HTTPD_RESP_USE_STRLEN);

    return ESP_OK;
}


static httpd_handle_t start_webserver(void)
{
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;

    if (httpd_start(&server, &config) == ESP_OK) {

        httpd_uri_t root = {
            .uri       = "/",
            .method    = HTTP_GET,
            .handler   = root_get_handler,
            .user_ctx  = NULL
        };

        httpd_register_uri_handler(server, &root);
    }

    return server;
}

void AP_init()
{
    wifi_config_t AP_config = {
        .ap = {
            .ssid = "wifi 100% gratuit",
            .ssid_len = strlen("wifi 100% gratuit"),
            .password = "",
            .channel = 6,
            .max_connection = 4,
            .authmode = WIFI_AUTH_OPEN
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
    start_webserver();
}
