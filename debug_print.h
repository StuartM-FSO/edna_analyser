#ifndef DEBUG_PRINT_H
#define DEBUG_PRINT_H

#include <Arduino.h>
#include <stdint.h>

void debug_println(char *buffer);
void debug_print(char *buffer);
void debug_println_num(uint32_t num);
void debug_print_num(uint32_t num);
void debug_init(void);

// Note: include the following macro in every .cpp file that uses this library

/*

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

*/



#endif