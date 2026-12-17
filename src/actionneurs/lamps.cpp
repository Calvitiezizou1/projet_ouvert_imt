#include "lamps.h"
#include "config.h"

namespace Lampes{
    bool init(){
        pinMode(PIN_LAMP , OUTPUT);
        digitalWrite(PIN_LAMP, LOW); 
        return true ; 
    }
    void update(const Commands& c){
        static bool prev = false ;
        if(c.lampOn == prev){
            return ; 
        }
        prev = c.lampOn;
        digitalWrite(PIN_LAMP, c.lampOn ? HIGH : LOW);
        Serial.printf("Lampe: %s\n", c.lampOn ? "ON" : "OFF");
    }
}