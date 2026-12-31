#include <sys/_stdint.h>
#ifndef SYSTEM_H
#define SYSTEM_H

#include <Arduino.h>
#include <stdint.h>

typedef enum{
  STATE_OK = 0,
  STATE_INVALID_PARAMETER,
  STATE_UNINITIALISED
} system_state_t;

typedef struct{
  uint32_t led_flash_ms;
  uint32_t display_update_ms;
} system_timers_t;

typedef struct{
  bool initialised;
  bool led_on;
  uint16_t previous_fo2_displayed;
} system_internal_state_t;

system_state_t system_init(void);

system_state_t system_get_timers(system_timers_t * const local_timers);
system_state_t system_set_led_flash_time(const uint32_t flash_time);
system_state_t system_set_display_update_time(const uint32_t now);

system_state_t system_get_internal_state(system_internal_state_t * const local_state);
system_state_t system_set_led_on(const bool led_on);
system_state_t system_set_previous_fo2_displayed(const uint16_t previous_fo2_x1000);

#endif