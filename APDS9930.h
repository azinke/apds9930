/**
 *
 */

#ifndef H_APDS9930
#define H_APDS9930

#if ARDUINO < 100
#include <WProgram.h>
#else
#include <Arduino.h>
#endif

#include <Wire.h>

#define ADDR        0x39
#define APDS9930_ID    0x12          

// 
// Registers
//

#define ENABLE      0x00    // Enable of states and interrupts
#define ATIME       0x01    // ALS ADC time
#define PTIME       0x02    // Proximity ADC time
#define WTIME       0x03    // Wait time
#define AILTL       0x04    // ALS interrupt low threshold low byte
#define AILTH       0x05    // ALS interrupt low threshold hi byte
#define AIHTL       0x06    // ALS interrupt hi threshold low byte
#define AIHTH       0x07    // ALS interrupt hi threshold hi byte
#define PILTL       0x08    // Proximity interrupt low threshold low byte
#define PILTH       0x09    // Proximity interrupt low threshold hi byte 
#define PIHTL       0x0A    // Proximity interrupt hi threshold low byte
#define PIHTH       0x0B    // Proximity interrupt hi threshold hi byte
#define PERS        0x0C    // Interrupt persistence filters
#define CONFIG      0x0D    // Configuration
#define PPULSE      0x0E    // Proximity pulse count
#define CONTROL     0x0F    // Gain control register
#define ID          0x12    // Device ID
#define STATUS      0x13    // Device status
#define CH0_DATAL   0x14    // Ch0 ADC low data register
#define CH0_DATAH   0x15    // Ch0 ADC high data register
#define CH1_DATAL   0x16    // Ch1 ADC low data register
#define CH1_DATAH   0x17    // Ch1 ADC high data register
#define PDATAL      0x18    // Proximity ADC low data register
#define PDATAH      0x19    // Proximity ADC high data register
#define POFFSET     0x1E    // Proximity offset register

//
// @register: ENABLE
//
#define PON     (1 << 0)    // Power on
#define AEN     (1 << 1)    // Enable ADC on both channel
#define PEN     (1 << 2)    // Enable proximity function
#define WEN     (1 << 3)    // Enable wait
#define AIEN    (1 << 4)    // Enable interrupt on Ambient Light Sensing
#define PIEN    (1 << 5)    // Enable interrupt on proximity sensing
#define SAI     (1 << 6)    // Enable sleep after interrupt


//
// @register: CONFIG
//
#define PDL     (1 << 0)    // Power on
#define WLONG     (1 << 1)    // Enable ADC on both channel
#define AGL     (1 << 2)    // Enable proximity function

//
// @command
//
#define REPEATED    0x80
#define AUTO_INC    0xA0
#define SPECIAL     0xE0

//
// @ data type for read
//
#define LUX     0
#define CH0     1
#define CH1     2
#define PROX    3

//
// @ Coefficient in open air
//
#define GA      0.49
#define B       1.862
#define C       0.746
#define D       1.291
#define DF      52      // Device Factor

class APDS9930{
    public:
        APDS9930();
        uint8_t whoami();
        bool isConnected();         // check if the sensor is well wired
        void begin();               // initialize the sensor for use
        bool on();  // enable the sensor
        bool off(); // disable the sensor
        bool enable(uint8_t value); // setup the sensor
        bool config(uint8_t value); // config
        bool setAlsTime(uint8_t value);    // set ALS timing
        bool setProxTime(uint8_t value);    // set proximity timing
        bool setWaitTime(uint8_t value);    // set wait time

        bool setAlsThreshold(uint16_t min, uint16_t max);
        bool setProxThreshold(uint16_t min, uint16_t max);

        bool setAlsPersistence(uint8_t value);
        bool setProxPersistence(uint8_t value);

        // @count: 8 (default value)
        bool setProxPulse(uint8_t count);
        bool setGain(uint8_t prox_gain, uint8_t als_gain);

        bool setLedDrive(uint8_t value);

        bool isAlsValid();
        bool isProxValid();
        bool isAlsInt();
        bool isProxInt();
        bool isProxSaturated();
        
        uint16_t readCH0();     // read channel 0
        uint16_t readCH1();     // read channel 1
        uint16_t readProx();    // read proximity data
        void setProxOffset(bool sign, uint8_t value);
        
        // TODO: compute light intensity in lux
        float read(uint8_t data_type);       // read a specific data type
    
        bool enableAls(bool state);
        bool enableProx(bool state);
        bool enableProxInterrupt(bool state);
        bool enableAlsInterrupt(bool state);
        bool enableSleepAfterInterrupt(bool state);

        bool clearInterrupt();
        bool clearProxInterrupt();
        bool clearAlsInterrupt();
        
        uint8_t getProxOffset();
        uint8_t getProxPulse();
        uint8_t getAlsPersistence();
        uint8_t getProxPersistence();
        uint16_t getProxMinThreshold();
        uint16_t getProxMaxThreshold();
        uint16_t getAlsMinThreshold();
        uint16_t getAlsMaxThreshold();

        float getAlsTime();     // in ms
        float getProxTime();    // in ms
        float getWaitTime();    // in ms
        uint8_t getAlsGain();
        uint8_t getProxGain();

//    private:
        uint8_t _read(uint8_t addr);
        uint16_t _readWord(uint8_t addr);
        void _write(uint8_t addr, uint8_t data);
        void _writeBlank(uint8_t data); // write on I2C bus (no register)
};

#endif
