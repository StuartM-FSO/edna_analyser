#include <sys/_stdint.h>
#include "format_for_print.h"

static constexpr uint16_t MAX_FO2_FOR_PRINT = 2000U;

// Public

void format_ppo2_to_text(const uint16_t value, char output[FORMATTING_PPO2_STR_LEN]){
    uint16_t integer_part;
    uint16_t fractional_part;
    bool within_bounds = (value <= 9999U);

    if(within_bounds){
      integer_part = value / 1000u;
      fractional_part = value % 1000u;
      output[0] = (char)('0' + integer_part);
      output[1] = '.';
      output[2] = (char)('0' + (fractional_part / 100u));
      output[3] = (char)('0' + ((fractional_part / 10u) % 10u));
      output[4] = '\0';
    } else {
      output[0] = '-';
      output[1] = '.';
      output[2] = '-';
      output[3] = '-';
      output[4] = '\0';
    }
}

void format_fo2_to_text(const uint16_t value, char output[FORMATTING_FO2_STR_LEN]){
    if (value < MAX_FO2_FOR_PRINT) {
        uint16_t integer_part = value / 10U;
        uint16_t fractional_part = value % 10U;

        if (integer_part < 10U) {
            output[0] = (char)('0' + integer_part);
            output[1] = '.';
            output[2] = (char)('0' + fractional_part);
            output[3] = '\0';
        } else if (integer_part < 100U) {
            output[0] = (char)('0' + (integer_part / 10U));
            output[1] = (char)('0' + (integer_part % 10U));
            output[2] = '.';
            output[3] = (char)('0' + fractional_part);
            output[4] = '\0';
        } else {
            output[0] = (char)('0' + (integer_part / 100U));
            output[1] = (char)('0' + ((integer_part / 10U) % 10U));
            output[2] = (char)('0' + (integer_part % 10U));
            output[3] = '.';
            output[4] = (char)('0' + fractional_part);
            output[5] = '\0';
        }
    } else {
        output[0] = '-';
        output[1] = '-';
        output[2] = '-';
        output[3] = '.';
        output[4] = '-';
        output[5] = '\0';
    }
}

void format_integer_for_display(uint16_t value, char buffer[FORMATTING_INTEGER_STR_LEN]){
  uint16_t temp;
  uint8_t pos = 0U;

  /*if(value > 999U){
    value = 999U;
  }*/
  if(value >= 100U){
    buffer[pos] = (char)('0' + (uint8_t)(value / 100U));
    pos++;
    value %= 100U;
  }
  if((value >= 10U) || (pos > 0U)){
    buffer[pos] = (char)('0' + (uint8_t)(value / 10U));
    pos++;
    value %= 10U;
  }
  temp = value;
  buffer[pos] = (char)('0' + (uint8_t)temp);
  pos++;
  buffer[pos] = '\0';
}

void format_mV_to_V(const uint16_t value, char output[FORMATTING_PPO2_STR_LEN]){
    uint16_t integer_part;
    uint16_t fractional_part;
    bool within_bounds = (value <= 9999U);

    if(within_bounds){
      integer_part = value / 1000u;
      fractional_part = value % 1000u;
      output[0] = (char)('0' + integer_part);
      output[1] = '.';
      output[2] = (char)('0' + (fractional_part / 100u));
      output[3] = 'V';
      output[4] = '\0';
    } else {
      output[0] = '-';
      output[1] = '.';
      output[2] = '-';
      output[3] = 'V';
      output[4] = '\0';
    }
}

uint16_t round_integer_to_closest_ten(const uint16_t original){
  uint16_t rounded_down = (original / 10) * 10;
  uint16_t units = original - rounded_down;
  
  if(units < 5){
    return rounded_down;
  } else {
    return rounded_down + 10U;
  }
}

// Private