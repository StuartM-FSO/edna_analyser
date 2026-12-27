#include "gpio.h"

typedef struct{
  bool initialised;
} internal_state_t;

static internal_state_t state = {};

gpio_state_t gpio_init(void){
  if(state.initialised){
    return GPIO_OK;
  }
  pinMode(LED_BUILTIN, OUTPUT);
  state.initialised = true;
}

gpio_state_t gpio_led_builtin(const bool led_state){
  if(!state.initialised){
    return GPIO_UNINITIALISED;
  }

  digitalWrite(LED_BUILTIN, led_state);
  return GPIO_OK;
}