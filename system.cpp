#include <cstddef>
#include <sys/_stdint.h>
#include "system.h"





static system_internal_state_t state = {};
static system_timers_t systimers = {};


system_state_t system_init(void){
  if(state.initialised){
    return STATE_OK;
  }

  state.led_on = false;
  state.previous_fo2_displayed = 0U;

  systimers.led_flash_ms = 0U;
  systimers.display_update_ms = 0U;

  state.initialised = true;
  return STATE_OK;
}

system_state_t system_get_timers(system_timers_t * const local_timers){
  if(!state.initialised){
    return STATE_UNINITIALISED;
  }

  if(local_timers == NULL){
    return STATE_INVALID_PARAMETER;
  }

  local_timers->led_flash_ms = systimers.led_flash_ms;
  local_timers->display_update_ms = systimers.display_update_ms;

  return STATE_OK;
}

system_state_t system_set_led_flash_time(const uint32_t flash_time){
  if(!state.initialised){
    return STATE_UNINITIALISED;
  }

  systimers.led_flash_ms = flash_time;
  return STATE_OK;
}

system_state_t system_set_display_update_time(const uint32_t now){
  if(!state.initialised){
    return STATE_UNINITIALISED;
  }

  systimers.display_update_ms = now;
  return STATE_OK;
}



system_state_t system_get_internal_state(system_internal_state_t * const local_state){
  if(!state.initialised){
    return STATE_UNINITIALISED;
  }
  if(local_state == NULL){
    return STATE_INVALID_PARAMETER;
  }

  local_state->led_on = state.led_on;
  local_state->previous_fo2_displayed = state.previous_fo2_displayed;

  return STATE_OK;
}

system_state_t system_set_led_on(const bool led_on){
  if(!state.initialised){
    return STATE_UNINITIALISED;
  }

  state.led_on = led_on;
  return STATE_OK;
}

system_state_t system_set_previous_fo2_displayed(const uint16_t previous_fo2_x1000){
  if(!state.initialised){
    return STATE_UNINITIALISED;
  }

  state.previous_fo2_displayed = previous_fo2_x1000;
  return STATE_OK;
}