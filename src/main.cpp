
#include <Arduino.h>
#include "system.h"

void setup() 
{
  system_init();
}

void loop()
{
  watchdog_trigger();
}
