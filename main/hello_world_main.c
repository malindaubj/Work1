#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"

static const char *TAG = "ADC_READ";

/*
ESP32-S3 ADC1 mapping:
ADC1_CHANNEL_0 = GPIO1
ADC1_CHANNEL_1 = GPIO2
ADC1_CHANNEL_2 = GPIO3
ADC1_CHANNEL_3 = GPIO4
ADC1_CHANNEL_4 = GPIO5
ADC1_CHANNEL_5 = GPIO6
ADC1_CHANNEL_6 = GPIO7
ADC1_CHANNEL_7 = GPIO8
ADC1_CHANNEL_8 = GPIO9
ADC1_CHANNEL_9 = GPIO10
*/

#define ADC_CHANNEL ADC_CHANNEL_0   // GPIO1

void app_main(void)
{
    adc_oneshot_unit_handle_t adc1_handle;

    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = ADC_UNIT_1,
    };

    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc1_handle));

    adc_oneshot_chan_cfg_t channel_config = {
        .bitwidth = ADC_BITWIDTH_12,
        .atten = ADC_ATTEN_DB_12,
    };

    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL, &channel_config));

    while (1) {
        int adc_raw = 0;

        ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, ADC_CHANNEL, &adc_raw));

        ESP_LOGI(TAG, "ADC Raw Value: %d", adc_raw);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}