#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "sdkconfig.h"
#include "ultrasonic.h"

static const char *TAG = "main";
void app_main(void)
{
    ESP_LOGI(TAG, "Starting sensor...");

    timer_config();
    trig_echo_config();

    ESP_LOGI(TAG, "Sensor ready!");

    while(1) {
        trig_pulse();
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
