#include "debug_print.h"
//#include "shared.h"


void debug_println(char *buffer){
  Serial.println(buffer);
}

void debug_print(char *buffer){
  Serial.print(buffer);
}

void debug_println_num(uint32_t num){
  Serial.println(num);
}

void debug_print_num(uint32_t num){
  Serial.print(num);
}

void debug_init(void){
  Serial.begin(115200);
  while(!Serial){
    delay(1);
  }
  Serial.println("Serial initialised");
}