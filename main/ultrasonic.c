#include "driver/gpio.h"
#include "ultrasonic.h"
#include "esp_rom_sys.h"
#include "driver/gptimer_types.h"
#include "driver/gptimer.h"
#include "esp_err.h"
#include "esp_log.h"

#define ECHOPIN GPIO_NUM_19
#define TRIGPIN GPIO_NUM_18

#define ECHOPIN_TIMEOUT_US 30000

static const char *tag = "ULTRASONIC";

volatile long distance = -1;

static gptimer_handle_t gptimer = NULL;
gptimer_config_t timer_config = {
    .clk_src = GPTIMER_CLK_SRC_DEFAULT, // Select the default clock source
    .direction = GPTIMER_COUNT_UP,      // Counting direction is up
    .resolution_hz = 1 * 1000 * 1000,   // Resolution is 1 MHz, i.e., 1 tick equals 1 microsecond
};

void clearTrig(void) {
    gpio_set_level(TRIGPIN, 0);
    esp_rom_delay_us(50);
}

void trig_pulse(void) {
    clearTrig();
    gpio_set_level(TRIGPIN, 1);
    esp_rom_delay_us(20);
    gpio_set_level(TRIGPIN, 0);
}



void start_timer(void) {
    // Create a timer instance
    ESP_ERROR_CHECK(gptimer_new_timer(&timer_config, &gptimer));
    // Enable the timer
    ESP_ERROR_CHECK(gptimer_enable(gptimer));
    ESP_ERROR_CHECK(gptimer_start(gptimer));
}

void ultrasonic_init(void) {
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

    gpio_set_level(TRIGPIN, 0);
    start_timer();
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
    uint64_t count;

    //wait until ECHO is LOW before triggering
    int64_t timeout = 0;

    while(gpio_get_level(ECHOPIN) == 1) {
        esp_rom_delay_us(1);

        if(timeout++ >= ECHOPIN_TIMEOUT_US) {
            distance = -1;
            return distance;
        }
    }

        trig_pulse();

        //wait for ECHO be to HIGH 
        timeout = 0;
        while(gpio_get_level(ECHOPIN) == 0) {
        esp_rom_delay_us(1);

        if(timeout++ >= ECHOPIN_TIMEOUT_US) {
            distance = -1;
            return distance;
        }
    }
    ESP_ERROR_CHECK(gptimer_set_raw_count(gptimer, 0));
    //wait until ECHO is LOW 
    timeout = 0;

    while(gpio_get_level(ECHOPIN) == 1) {
        esp_rom_delay_us(1);

        if(timeout++ >= ECHOPIN_TIMEOUT_US) {
            distance = -1;
            return distance;
        }
    }

    //read gptimer after ECHO becomes LOW
    ESP_ERROR_CHECK(gptimer_get_raw_count(gptimer, &count));
    distance = (long)((count*0.0343)/2);
    return distance;

    }