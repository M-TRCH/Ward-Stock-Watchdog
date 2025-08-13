
#ifndef SYSTEM_H
#define SYSTEM_H

// includes
#include <Arduino.h>

// pin definitions
#define RX1_RUN_PIN         PB7
#define TX1_RUN_PIN         PB6
#define RX1_DEBUG_PIN       PA10
#define TX1_DEBUG_PIN       PA9
#define RESET_TRIG_PIN      PC13

// constants configuration
#define SERIAL1_BAUD                9600
#define SERIAL1_TIMEOUT             500
#define RESET_INTERVAL_MIN          8U                                  // set reset interval in minutes
#define RESET_INTERVAL_MS           (RESET_INTERVAL_MIN * 60 * 1000)    // in milliseconds
#define RESET_TRIG                  HIGH
#define RESET_FLOAT                 LOW
#define PACK_HEADER                 '?'
#define PACK_RETURN_NO_RESPONSE     0
#define PACK_RETURN_BLOCKED         1
#define PACK_RETURN_NO_BLOCKED      2

// mode configuration
#define RUN_MODE             
// #define DEBUG_MODE           

extern int reset_counter;
extern unsigned long last_reset_time;

void system_init(void);
void reset(int reset_delay=200);
void watchdog_trigger(void);

#endif // SYSTEM_H