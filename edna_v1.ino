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
constexpr uint32_t FREQUENCY_DISPLAY_UPDATE_MS = 500U;

constexpr uint16_t MAX_PPO2_X1000 = 1600U;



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

  if(has_timer_elapsed(now, local_timers.display_update_ms, FREQUENCY_DISPLAY_UPDATE_MS)){
    if(task_update_display() != TASK_OK){
      return TASK_FAILED;
    }
    if(system_set_display_update_time(now) != STATE_OK){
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

task_state_t task_update_display(void){
  system_internal_state_t local_state = {};
  uint16_t current_fo2_x1000 = 0U;
  uint16_t current_mv = 0U;
  display_data_t display_vals = {};

  if(system_get_internal_state(&local_state) != STATE_OK){
    return TASK_FAILED_FUNCTION_CALL;
  }

  current_fo2_x1000 = 209U; // Temp value, will read live FO2 from ADC
  current_mv = 12U; // Temp value, read live from ADC
  if(current_fo2_x1000 == local_state.previous_fo2_displayed){
    return TASK_OK; // No change, do not update display
  }

  display_vals.fo2_x1000 = current_fo2_x1000;
  if(system_set_previous_fo2_displayed(current_fo2_x1000) != STATE_OK){
    return TASK_FAILED_FUNCTION_CALL;
  }
  display_vals.mod = calculate_mod(current_fo2_x1000);
  display_vals.mv = current_mv;
  if(display_update(display_vals) != DISPLAY_STATUS_OK){
    return TASK_FAILED_FUNCTION_CALL;
  }
  d_println("Display updated");
  return TASK_OK;
}

uint16_t calculate_mod(const uint16_t fo2_x1000){
  uint32_t fo2_checked = (fo2_x1000 == 0U) ? 1U : fo2_x1000;
  uint32_t mod_x100 = (uint32_t)(MAX_PPO2_X1000 * 100U) / fo2_checked;
  uint32_t mod_x100_rounded = ((mod_x100 + 5U) / 10U) * 10U;

  if (mod_x100_rounded < 100U){
    return 0U;
  }

  uint32_t mod_msw = (mod_x100_rounded - 100U) / 10U;

  return (uint16_t)mod_msw;
}


