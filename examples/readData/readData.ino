#include <APDS9930.h>

APDS9930 eye;

// #define PLOT

void setup(){
    Serial.begin(9600);
    while(!eye.isConnected()){
        Serial.println("Sensor not found!");
    }
    eye.begin();
    delay(20);
    Serial.print("Setup finished!");
}

void loop(){
    #ifndef PLOT
    Serial.print("CH 0: ");
    #endif
    Serial.print(eye.readCH0());
    Serial.print(", ");
    #ifndef PLOT
    Serial.print("CH 1: ");
    #endif
    Serial.print(eye.readCH1());
    Serial.print(", ");
    #ifndef PLOT
    Serial.print("Proximity: ");
    #endif
    Serial.println(eye.readProx());
    
    delay(300);
}
