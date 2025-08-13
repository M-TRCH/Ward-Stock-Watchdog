
#include "system.h"

int reset_counter = 0;
unsigned long last_reset_time = millis();

void system_init(void) 
{
    // serial communication setup
    #ifdef RUN_MODE
        Serial.setRx(RX1_RUN_PIN);
        Serial.setTx(TX1_RUN_PIN);
    #endif

    #ifdef DEBUG_MODE
        Serial.setRx(RX1_DEBUG_PIN);
        Serial.setTx(TX1_DEBUG_PIN);
    #endif

    Serial.begin(SERIAL1_BAUD);
    Serial.setTimeout(SERIAL1_TIMEOUT); 

    // pin configuration
    pinMode(RESET_TRIG_PIN, OUTPUT);
    digitalWrite(RESET_TRIG_PIN, RESET_FLOAT);
}

void reset(int reset_delay) 
{
    reset_delay = abs(reset_delay);
    digitalWrite(RESET_TRIG_PIN, RESET_TRIG);
    delay(reset_delay);
    digitalWrite(RESET_TRIG_PIN, RESET_FLOAT);
}

void watchdog_trigger(void) 
{
    unsigned long current_time = millis();
    if (current_time - last_reset_time >= RESET_INTERVAL_MS) 
    {
        last_reset_time = current_time;
        reset_counter++;

        // Ask master unit status
        Serial.write(PACK_HEADER);
        int ret = Serial.parseInt();

        switch (ret)
        {
            case PACK_RETURN_NO_RESPONSE:
                // take reset action because no response was received
                reset();
                break;
            
            case PACK_RETURN_BLOCKED:
                // Skipping reset
                break;

            case PACK_RETURN_NO_BLOCKED:
                // take reset action because no blocked response was received
                reset();
                break;

            default:
                break;
        }

        #ifdef DEBUG_MODE
            Serial.println("Reset Count: " + String(reset_counter));
        #endif
    }
}
