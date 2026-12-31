#include "debug_print.h"
#include "system.h"
#include "time_helpers.h"
#include "gpio.h"
#include "display_hal.h"
#include "format_for_print.h"
#include <Wire.h>

#define DEBUG_ENABLED 1

#if DEBUG_ENABLED
  #define d_print_num(...) debug_print_num(__VA_ARGS__)
  #define d_println_num(...) debug_println_num(__VA_ARGS__)
  #define d_print(...) debug_print(__VA_ARGS__)
  #define d_println(...) debug_println(__VA_ARGS__)
  #define d_init(...) debug_init(__VA_ARGS__)
#else
  #define d_print_num(...)
  #define d_println_num(...)
  #define d_print(...)
  #define d_println(...)
  #define d_init(...)
#endif



typedef enum{
  TASK_OK = 0,
  TASK_FAILED_FUNCTION_CALL,
  TASK_FAILED
} task_state_t;

constexpr uint32_t FREQUENCY_LED_FLASH_MS = 1000U;


void setup() {
  bool init_success = false;

  d_init();

  Wire.begin();

  if(system_init() != STATE_OK){
    d_println("Failed system init");
  } else if(gpio_init() != GPIO_OK){
    d_println("Failed gpio init");
  } else if(display_init() != DISPLAY_STATUS_OK){
    d_println("Failed display init");
  } else {
    d_println("Starting...");
    init_success = true;
  }

  if(!init_success){
    d_println("FAILED");
    for(;;);
  }

  display_data_t disp;
  disp.fo2_x1000 = 25;
  disp.mod = calculate_mod(disp.fo2_x1000);
  display_update(disp);
}

void loop() {
  if(task_scheduler() != TASK_OK){
    // Failure
  }
}


task_state_t task_scheduler(void){
  system_timers_t local_timers = {};
  uint32_t now = millis();

  if(system_get_timers(&local_timers) != STATE_OK){
    return TASK_FAILED_FUNCTION_CALL;
  }

  if(has_timer_elapsed(now, local_timers.led_flash_ms, FREQUENCY_LED_FLASH_MS)){
    if(task_flash_led() != TASK_OK){
      return TASK_FAILED;
    }
    if(system_set_led_flash_time(now) != STATE_OK){
      return TASK_FAILED_FUNCTION_CALL;
    }
  }

  return TASK_OK;
}

task_state_t task_flash_led(void){
  system_internal_state_t local_state = {};
  bool led_next_state;

  if(system_get_internal_state(&local_state) != STATE_OK){
    return TASK_FAILED_FUNCTION_CALL;
  }
  led_next_state = !local_state.led_on;
  if(gpio_led_builtin(led_next_state) != GPIO_OK){
    return TASK_FAILED_FUNCTION_CALL;
  }
  if(system_set_led_on(led_next_state) != STATE_OK){
    return TASK_FAILED_FUNCTION_CALL;
  }
  return TASK_OK;
}




uint16_t x_calculate_mod(const uint16_t fo2_x1000){
  const uint16_t MAX_PPO2_X1000 = 1600;
  uint16_t mod_x100 = 0U;
  uint16_t mod_rounded_x100 = 0U;

  mod_x100 = (1600 * 100 / fo2_x1000) - 100U;
  round_integer_to_closest_ten(mod_x100, &mod_rounded_x100);
  return mod_rounded_x100 / 10U;
}

uint16_t calculate_mod(const uint16_t fo2_x1000){
  const uint16_t MAX_PPO2_X1000 = 1600U;
  uint16_t mod_ata = 0U;
  uint16_t mod_rounded_ata = 0U;
  uint16_t mod_msw = 0U;

  mod_ata = (MAX_PPO2_X1000 * 100) / fo2_x1000;
  round_integer_to_closest_ten(mod_ata, &mod_rounded_ata);
  mod_msw = (mod_rounded_ata / 10U) - 10U;
  Serial.println(mod_msw);
  return mod_msw;
}


