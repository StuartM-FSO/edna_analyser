#include "debug_print.h"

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

void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
