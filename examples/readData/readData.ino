#include <APDS9930.h>

APDS9930 eye;

// #define PLOT

void setup(){
    Serial.begin(9600);
    memory_dump();
    Serial.print("ID: 0x");
    Serial.println(eye.whoami(), HEX);
    while(!eye.isConnected()){
        Serial.println("Sensor not found!");
    }
    eye.begin();
    delay(20);
    Serial.print("Setup finished!");
    memory_dump();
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
    
    delay(1000);
}

void memory_dump(){
    uint8_t i = 0;
    Serial.println("Memory Dump: ");
    for(i = 0x00; i <= 0x19; i++){
        if((i == 0x10) || (i == 0x11)) continue;
        Serial.print("0x");
        if(i <= 0xF) Serial.print("0");
        Serial.print(i, HEX);
        Serial.print(": 0x");
        Serial.println(eye._read(i), HEX);
    }
    Serial.print("0x");
    Serial.print(0x1E, HEX);
    Serial.print(": 0x");
    Serial.println(eye._read(0x1E), HEX);
}
