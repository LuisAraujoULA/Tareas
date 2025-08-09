#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED_VERDE GPIO_NUM_48
#define LED_ROJO  GPIO_NUM_45

void tarea_led_rojo(void *arg);
void tarea_led_verde(void *arg);

void app_main(void)
{
    xTaskCreatePinnedToCore(tarea_led_rojo, "tarea_led_rojo", 4096, NULL, 5, NULL, 0);
    xTaskCreatePinnedToCore(tarea_led_verde, "tarea_led_verde", 4096, NULL, 5, NULL, 1);
}

void tarea_led_verde(void *arg)
{
    gpio_reset_pin(LED_VERDE);
    gpio_set_direction(LED_VERDE, GPIO_MODE_OUTPUT);
    while (1)
    {
        gpio_set_level(LED_VERDE, 1);
        vTaskDelay(pdMS_TO_TICKS(1000));
        gpio_set_level(LED_VERDE, 0);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void tarea_led_rojo(void *arg)
{
    gpio_reset_pin(LED_ROJO);
    gpio_set_direction(LED_ROJO, GPIO_MODE_OUTPUT);
    while (1)
    {
        gpio_set_level(LED_ROJO, 1);
        vTaskDelay(pdMS_TO_TICKS(500));
        gpio_set_level(LED_ROJO, 0);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}