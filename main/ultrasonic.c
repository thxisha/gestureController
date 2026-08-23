<<<<<<< HEAD
#include "gpio.h"
#include "ultrasonic.h"
#include "esp_rom_sys.h"
#include "gptimer_types.h"
#include "gptimer.h"
#include "esp_err.h"
#include "esp_log.h"

#define ECHOPIN GPIO_NUM_1
#define TRIGPIN GPIO_NUM_2

long distance = 0;

static const char *tag = "TAG";

gpio_config_t echo_config = {
    .pin_bit_mask = 1ULL << ECHOPIN,
    .mode = GPIO_MODE_INPUT,
    .pull_up_en = GPIO_PULLUP_DISABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_DISABLE
};

gpio_config_t trig_config = {
    .pin_bit_mask = 1ULL << TRIGPIN,
    .mode = GPIO_MODE_OUTPUT,
    .pull_up_en = GPIO_PULLUP_DISABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_DISABLE
};

void trig_pulse(void) {
    long distance = 0;
    gpio_set_level(TRIGPIN, 1);
    esp_rom_delay_us(20);
    gpio_set_level(TRIGPIN, 0);
    distance = get_distance();
}

gptimer_handle_t gptimer = NULL;
gptimer_config_t timer_config = {
=======
#include "driver/gpio.h"
#include <stdio.h>
#include "ultrasonic.h"
#include "esp_rom_sys.h"
#include "driver/gptimer_types.h"
#include "driver/gptimer.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define ECHOPIN GPIO_NUM_10
#define TRIGPIN GPIO_NUM_11
#define TIMEOUT 30000 // 30 microseconds 

static const char *tag = "TAG";
double high_time = 0.0;
double low_time = 0.0;
uint64_t count = 0;

gptimer_handle_t gptimer = NULL;
gptimer_config_t gptimer_config = {
>>>>>>> 23ea1a84 (Initial commit, sensor working)
    .clk_src = GPTIMER_CLK_SRC_DEFAULT, // Select the default clock source
    .direction = GPTIMER_COUNT_UP,      // Counting direction is up
    .resolution_hz = 1 * 1000 * 1000,   // Resolution is 1 MHz, i.e., 1 tick equals 1 microsecond
};

<<<<<<< HEAD
void start_timer(void) {
    // Create a timer instance
    ESP_ERROR_CHECK(gptimer_new_timer(&timer_config, &gptimer));
    // Enable the timer
    ESP_ERROR_CHECK(gptimer_enable(gptimer));
    // Start the timer
    ESP_ERROR_CHECK(gptimer_start(gptimer));
}

double get_timer_count(void) {
    // Check the timer's resolution
    uint32_t resolution_hz;
    ESP_ERROR_CHECK(gptimer_get_resolution(gptimer, &resolution_hz));
    // Read the current count value
    uint64_t count;
    ESP_ERROR_CHECK(gptimer_get_raw_count(gptimer, &count));
    // (Optional) Convert the count value to time units (seconds)
    double time = (double)count / resolution_hz;

    return time;
}

long get_distance(void) {
    double time = get_timer_count();

    long distance = (334*time)/2;

    return distance;

    ESP_LOGI(tag, "distance: %f", distance);
}

=======
void trig_echo_config(void) {
    gpio_config_t echo_config = {
        .pin_bit_mask = 1ULL << ECHOPIN,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config_t trig_config = {
        .pin_bit_mask = 1ULL << TRIGPIN,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    ESP_ERROR_CHECK(gpio_config(&echo_config));
    ESP_ERROR_CHECK(gpio_config(&trig_config));
    ESP_ERROR_CHECK(gpio_set_level(TRIGPIN, 0));

    ESP_LOGI(tag, "GPIO configuration complete");
}

void timer_config(void) {
    // Create a timer instance
    ESP_ERROR_CHECK(gptimer_new_timer(&gptimer_config, &gptimer));
    // Enable the timer
    ESP_ERROR_CHECK(gptimer_enable(gptimer));

    ESP_LOGI(tag, "GPTimer configured");
    ESP_LOGI(tag, "Timer resolution: 1 tick = 1 microsecond");
}

double get_distance(uint64_t time_us) {
    double time_s = (double)time_us/1000000.0;

    double distance = (334*time_s)/2;

    ESP_LOGI(tag, "distance: %lf m", distance);

    return distance;
}

void trig_pulse(void) {
    ESP_LOGI(tag, "Sending trigger...");

    ESP_ERROR_CHECK(gpio_set_level(TRIGPIN, 1));
    esp_rom_delay_us(20); //20 us trigger pulse 
    ESP_ERROR_CHECK(gpio_set_level(TRIGPIN, 0));

    int64_t start = esp_timer_get_time();

    while (gpio_get_level(ECHOPIN) == 0) {
        if(esp_timer_get_time() - start >= TIMEOUT) {
            ESP_LOGI(tag, "Timeout reached");
            return;
        }
    }

    ESP_LOGI(tag, "ECHO went HIGH");

    ESP_ERROR_CHECK(gptimer_set_raw_count(gptimer, 0));
    ESP_ERROR_CHECK(gptimer_start(gptimer));

    start = esp_timer_get_time();

    while(gpio_get_level(ECHOPIN) == 1) {
        int64_t current_time = esp_timer_get_time();
        if(current_time - start >= TIMEOUT) {
            ESP_LOGI(tag, "Timeout reached");
            return;
        }
    }

    ESP_ERROR_CHECK(gptimer_stop(gptimer));

    uint64_t echo_time_us = 0;

    ESP_ERROR_CHECK(gptimer_get_raw_count(gptimer, &echo_time_us));

    get_distance(echo_time_us);
}





>>>>>>> 23ea1a84 (Initial commit, sensor working)
