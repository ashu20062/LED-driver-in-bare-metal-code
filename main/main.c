#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define GPIO_OUT_W1TS    (*(volatile uint32_t *)0x60000304)
#define GPIO_OUT_W1TC    (*(volatile uint32_t *)0x60000308)
#define GPIO_ENABLE_W1TS (*(volatile uint32_t *)0x60000310)
#define IOMUX_GPIO2      (*(volatile uint32_t *)0x60000838)

void app_main(void)
{
    /* 1. Select plain-GPIO function for pin 2 (function 0) */
    IOMUX_GPIO2 &= ~((3U << 4) | (1U << 8));

    /* 2. Make pin 2 an output */
    GPIO_ENABLE_W1TS = (1U << 2);

    while (1) {
        GPIO_OUT_W1TC = (1U << 2); /* pin LOW -> LED ON */
        for (volatile uint32_t i = 0; i < 2000000; i++);

        GPIO_OUT_W1TS = (1U << 2); /* pin HIGH -> LED OFF */
        for (volatile uint32_t i = 0; i < 2000000; i++);

        vTaskDelay(1); /* let the idle task run */
    }
}
