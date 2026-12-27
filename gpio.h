#ifndef GPIO_H
#define GPIO_H

#include <Arduino.h>
#include <stdint.h>

typedef enum{
  GPIO_OK = 0,
  GPIO_INVALID_PARAMETER,
  GPIO_UNINITIALISED
} gpio_state_t;

gpio_state_t gpio_init(void);

gpio_state_t gpio_led_builtin(const bool led_state);


#endif