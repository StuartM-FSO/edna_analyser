#include <sys/_stdint.h>
// NOTES
// 1. display_clear() only clears the buffer. User must call display_update to flush and clear screen
// 2. Potential for cursor set to overflow if larger text size is used. But text size (1) is only ever used.
// 3. Wire.begin() MUST be called in main code

// MISRA Deviations:
// 1. Use of C++ class Adafruit_SSD1306 required for hardware driver.
//    Isolated within HAL layer to contain non-compliant constructs.
// 2. Use of Arduino.h also required and contained.
// 3. Adafruit_SSD1306.h does not provide return values on basic functions.
// 4. Non re-entrant state acceptable as single instance driver



#include <Arduino.h>
#include <stdint.h>
#include "display_hal.h"
#include "format_for_print.h"

// Third-party code isolated here
#include <Adafruit_SSD1306.h>
//#include <Wire.h>

static const uint8_t MAX_CONNECTION_CHECK_TRIES = 10U;

// Constants
static constexpr uint8_t TEXT_COLOUR_WHITE = 1U;
static constexpr uint8_t TEXT_COLOUR_BLACK = 0U;
static constexpr uint8_t DISPLAY_WIDTH = 128U;
static constexpr uint8_t DISPLAY_HEIGHT = 32U;
static constexpr uint8_t DISPLAY_I2C_ADDR = 0x3C;
static constexpr uint8_t TEXT_SIZE_SMALL = 1U;
static constexpr uint8_t TEXT_SIZE_LARGE = 2U;
static constexpr uint8_t LAYOUT_FO2_COLUMN = 0U;
static constexpr uint16_t MAX_FO2_FOR_PRINT = 2000U;
static constexpr uint16_t MAX_MOD_FOR_PRINT = 999U;
static constexpr uint16_t MAX_MV_FOR_PRINT = 999U;


typedef struct{
    bool initialised;
    Adafruit_SSD1306 device;
} state_t;

static state_t state = {
    .initialised = false,
    .device = Adafruit_SSD1306(DISPLAY_WIDTH, DISPLAY_HEIGHT, &Wire, -1)
};



// Private function declarations
static void state_reset(state_t * const state);
static bool connected_check_multiple(void);
static bool is_connected(void);

// Public functions

display_status_t display_init(void){
    bool ok = false;

    if(state.initialised){
        return DISPLAY_STATUS_OK;
    }
    if(!connected_check_multiple()){
        state.initialised = false;
        return DISPLAY_STATUS_HW_ERROR;
    }
    state_reset(&state);
    ok = state.device.begin(SSD1306_SWITCHCAPVCC, DISPLAY_I2C_ADDR);
    if(!ok){
        state.initialised = false;
        return DISPLAY_STATUS_INIT_FAILED;
    }
    state.device.setRotation(2);
    state.device.clearDisplay();
    state.device.setTextSize(TEXT_SIZE_SMALL);
    state.device.setTextColor(TEXT_COLOUR_WHITE);
    state.device.display();
    state.initialised = true;
    return DISPLAY_STATUS_OK;
}

display_status_t display_clear(void)
{
    if (!state.initialised)
    {
        return DISPLAY_STATUS_NOT_INITIALIZED;
    }
    state.device.clearDisplay();
    return DISPLAY_STATUS_OK;
}



display_status_t display_set_contrast(const uint8_t level){
    static const uint8_t contrast_values[] = { 0x10, 0x75, 0xFF };

    if(!state.initialised){
        return DISPLAY_STATUS_NOT_INITIALIZED;
    }
    if ((size_t)level >= (sizeof(contrast_values) / sizeof(contrast_values[0]))) {
        return DISPLAY_STATUS_INVALID_PARAM;
    }
    state.device.ssd1306_command(SSD1306_SETCONTRAST);
    state.device.ssd1306_command(contrast_values[level]);
    return DISPLAY_STATUS_OK;
}

display_status_t display_off(void){
  if(!state.initialised){
    return DISPLAY_STATUS_NOT_INITIALIZED;
  }
  state.device.ssd1306_command(SSD1306_DISPLAYOFF);
  return DISPLAY_STATUS_OK;
}

display_status_t display_on(void){
  if(!state.initialised){
    return DISPLAY_STATUS_NOT_INITIALIZED;
  }
  state.device.ssd1306_command(SSD1306_DISPLAYON);
  return DISPLAY_STATUS_OK;
}

display_status_t display_preset_message(const display_msg_t message_code){
  bool error_flag = false;

  if(!state.initialised){
    return DISPLAY_STATUS_NOT_INITIALIZED;
  }
  if((message_code == DISPLAY_MSG_ZERO) || (message_code >= DISPLAY_MSG_END)){
    return DISPLAY_STATUS_INVALID_PARAM;
  }

  state.device.clearDisplay();
  state.device.setCursor(0U, 0U);
  
  switch (message_code) {
    default:
      state.device.println("Unknow error");
      error_flag = true;
      break;
  }

  state.device.display();
  if(error_flag){
    return DISPLAY_STATUS_UNKNOWN_ERROR;
  }
  return DISPLAY_STATUS_OK;
}

display_status_t display_update(const display_data_t display_data){
  uint16_t working_fo2 = 0U;
  uint16_t working_mod = 0U;
  uint16_t working_mv = 0U;

  if(!state.initialised){
    return DISPLAY_STATUS_NOT_INITIALIZED;
  }

  working_fo2 = (display_data.fo2_x1000 > MAX_FO2_FOR_PRINT) ? MAX_FO2_FOR_PRINT : display_data.fo2_x1000;
  working_mod = (display_data.mod > MAX_MOD_FOR_PRINT) ? MAX_MOD_FOR_PRINT : display_data.mod;
  working_mv = (display_data.mv > MAX_MV_FOR_PRINT) ? MAX_MV_FOR_PRINT : display_data.mv;

  char buffer_fo2[FORMATTING_FO2_STR_LEN] = {};
  char buffer_mv[FORMATTING_INTEGER_STR_LEN];
  char buffer_mod[FORMATTING_INTEGER_STR_LEN];

  format_fo2_to_text(working_fo2, buffer_fo2);
  format_integer_for_display(working_mv, buffer_mv);
  format_integer_for_display(working_mod, buffer_mod);

  state.device.clearDisplay();
  state.device.setCursor(LAYOUT_FO2_COLUMN, 0U);
  state.device.setTextSize(TEXT_SIZE_LARGE);
  state.device.print("fO2:");
  state.device.print(buffer_fo2);
  state.device.println("%");

  state.device.setTextSize(1);
  state.device.print("MOD: ");
  state.device.print(buffer_mod);
  state.device.println("m @ 1.6");

  state.device.print("Raw: ");
  state.device.print(buffer_mv);
  state.device.println("mV");

  state.device.display();
  return DISPLAY_STATUS_OK;
}


// Private functions

static void state_reset(state_t *state){
    state->initialised = false;
}

static bool is_powered(void){
    // Pending HW design
    return true;
}

static bool is_connected(void){
    uint8_t result = 99U;

    Wire.beginTransmission(DISPLAY_I2C_ADDR);
    result = Wire.endTransmission();
    return (result == 0);
}

static bool connected_check_multiple(void){
    uint8_t counter = 0U;
    bool flag_connected = false;

    while((!flag_connected) && (counter < MAX_CONNECTION_CHECK_TRIES)){
        counter++;
        flag_connected = is_connected();
        if(!flag_connected){
            delay(1);
        }
    }
    return flag_connected;
}
