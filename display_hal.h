#include <sys/_stdint.h>
#ifndef DISPLAY_HAL_H
#define DISPLAY_HAL_H

#include <Arduino.h>
#include <stdint.h>

typedef enum{
    DISPLAY_STATUS_OK = 0,
    DISPLAY_STATUS_NOT_INITIALIZED,
    DISPLAY_STATUS_INIT_FAILED,
    DISPLAY_STATUS_INVALID_PARAM,
    DISPLAY_STATUS_HW_ERROR,
    DISPLAY_STATUS_UNKNOWN_ERROR
} display_status_t;

typedef struct{
  uint16_t fo2_x1000;
  uint16_t mv;
  uint16_t mod;
} display_data_t;

typedef enum{
  DISPLAY_MSG_ZERO = 0U,
  DISPLAY_MSG_END
} display_msg_t;

const uint8_t DISPLAY_WHITE = 1U;
const uint8_t DISPLAY_BLACK = 0U;
const uint8_t DISPLAY_X_OFFSET_SHOWPPO2 = 40U;
const uint8_t DISPLAY_Y_OFFSET_SHOWPPO2 = 8U;
const uint8_t DISPLAY_NEWLINE_PX = 16U;

/* Public interface */
display_status_t display_init(void);
display_status_t display_clear(void);
display_status_t display_set_contrast(const uint8_t level);
display_status_t display_off(void);
display_status_t display_on(void);
display_status_t display_preset_message(const display_msg_t message_code);
display_status_t display_update(const display_data_t display_data);

#endif /* DISPLAY_HAL_H */
