/**
 *	@author: AMOUSSOU Z. Kenneth
 *	@date: 23-12-2018
 *	@version: 1.0
 *
 *	@external-library:
 *		Wire: I2C communication library
 **/
#include "APDS9930.h"

/**
 *  @constructor: APDS
 */
APDS9930::APDS9930(){
    Wire.begin();   // init I2C communication

}

/**
 *  @constructor: APDS
 */
void APDS9930::begin(){
    off();
    setAlsTime(0);
    setProxTime(0);
    setWaitTime(0);
    setProxPulse(1);
    _write(CONTROL, 0x20);// Gain 1x, proximity use CH1 diode, 100mA led drive
    on();
}

/**	
 *	@function: _read
 *	@summary: read a single byte from Two Wire Interface (TWI)
 *	@parameters:
 *		addr: sensor's I2C address
 *	@return:
 *		uint8_t: byte read from the sensor
 */
uint8_t APDS9930::_read(uint8_t addr){
	Wire.beginTransmission(ADDR);		// use the 7-bits address
	Wire.write(addr);
	Wire.endTransmission(false);
	Wire.requestFrom(ADDR, 1, true);
	return Wire.read();
}

/**	
 *	@function: _readWord
 *	@summary: read a single word from Two Wire Interface (TWI)
 *	@parameters:
 *		addr: sensor's I2C address
 *	@return:
 *		uint16_t: word read from the sensor
 */
uint16_t APDS9930::_readWord(uint8_t addr){
	Wire.beginTransmission(ADDR);		// use the 7-bits address
	Wire.write(addr);
	Wire.endTransmission(false);
	Wire.requestFrom(ADDR, 2, true);
    uint16_t _buffer = Wire.read();
    _buffer |= (Wire.read() << 8);
	return _buffer;
}


/**	
 *	@function: _write
 *	@summary: write a single byte on the Two Wire Interface (TWI)
 *	@parameters:
 *		addr: sensor's I2C address
 *		data: data (byte) to write
 *	@return: none
 */
void APDS9930::_write(uint8_t addr, uint8_t data){
	Wire.beginTransmission(ADDR);
	Wire.write(addr);
	Wire.write(data);
	Wire.endTransmission(true);
}

/**	
 *	@function: whoami
 *	@summary: read the sensor ID
 *	@parameters: none
 *	@return: 
 *	    uint8_t: ID
 */
uint8_t APDS9930::whoami(){
    return _read(ID);
}

/**	
 *	@function: isConnected
 *	@summary: check if the sensor is wired properly
 *	@parameters: none
 *	@return: 
 *	    bool: true if well wired
 */
bool APDS9930::isConnected(){
    if(_read(ID) == ADDR) return true;
    return false;
}

/**	
 *	@function: enable
 *	@summary: configure the sensor by enable or disabling some feature
 *	@parameters:
 *	    value: uint8_t byte
 *	        [0]: PON (power on)
 *	        [1]: AEN (ALS ADC)
 *	        [2]: PEN (proximity function )
 *	        [3]: WEN (Wait enable)
 *	        [4]: AIEN (ALS interrupt)
 *	        [5]: PIEN (Proximity interrupt)
 *	        [6]: SAI (sleep after interrupt)
 *	@return: 
 *	    bool: true if success
 *	@example:
 *	    enable(PON | EAN | PEN | WEN)
 */
bool APDS9930::enable(uint8_t value){
    _write(ENABLE, value);
    return true;
}

/**	
 *	@function: config
 *	@summary: configure the sensor by enable
 *	@parameters:
 *	    value: uint8_t byte
 *	        [0]: PDL (Proximity drive level)
 *	        [1]: WLONG (Wait long
 *	        [2]: AGL (Gain level)
 *	@return: 
 *	    bool: true if success
 *	@example:
 *	    config(0x00)
 */
bool APDS9930::config(uint8_t value){
    // TODO: checkout that AGAIN <= 8x before setting AGL
    _write(CONFIG, value);
    return true;
}

/**	
 *	@function: setAlsTime
 *	@summary: set ALS (Ambient Light Sensing) integration time
 *	@parameters:
 *	    value: uint8_t byte
 *	        0: 0xFF (2.73 ms)
 *	        1: 0xF6 (27.3 ms)
 *	        2: DB   (101 ms)
 *	        3: 0xC0 (175 ms)
 *	        4: 0x00 (699 ms)
 *	@return: 
 *	    bool: true if success
 */
bool APDS9930::setAlsTime(uint8_t value){
    switch(value){
        case 0:{
            _write(ATIME, 0xFF);
            return true;    
        }
        case 1:{
            _write(ATIME, 0xF6);
            return true;    
        }
        case 2:{
            _write(ATIME, 0xDB);
            return true;    
        }
        case 3:{
            _write(ATIME, 0xC0);
            return true;    
        }
        case 4:{
            _write(ATIME, 0x00);
            return true;    
        }

    }
    return false;
}

/**	
 *	@function: setProxTime
 *	@summary: set proximity function integration time
 *	@parameters:
 *	    value: uint8_t byte
 *	        0: 0xFF (2.73 ms) recommanded value
 *	@return: 
 *	    bool: true if success
 */
bool APDS9930::setProxTime(uint8_t value){
   if(value == 0){ 
        _write(PTIME, 0xFF);
        return true;  
    }  
    return false;
}

/**	
 *	@function: setWaitTime
 *	@summary: set wait time
 *	@parameters:
 *	    value: uint8_t byte
 *	        0: 0xFF (2.73 ms)
 *	        1: 0xB6 (202 ms)
 *	        2: 0x00 (699 ms)
 *	@return: 
 *	    bool: true if success
 */
bool APDS9930::setWaitTime(uint8_t value){
    switch(value){
        case 0:{
            _write(WTIME, 0xFF);
            return true;    
        }
        case 1:{
            _write(WTIME, 0xB6);
            return true;    
        }
        case 2:{
            _write(WTIME, 0x00);
            return true;    
        }
    }
    return false;
}

/**	
 *	@function: setAlsThreshold
 *	@summary: set the threshold for interrupt triggering on ALS
 *	@parameters:
 *	    min: lower threshold (uint16_t)
 *	    max: upper threshold (uint16_t)
 *	@return: 
 *	    bool: true if success
 */
bool APDS9930::setAlsThreshold(uint16_t min, uint16_t max){
    uint8_t _buffer = 0x00;
    _buffer = (min && 0x00FF);
    _write(AILTL, _buffer);
    min >>= 8;
    _write(AILTH, min);

    _buffer = (max && 0x00FF);
    _write(AIHTL, _buffer);
    max >>= 8;
    _write(AIHTH, max);
    return true;
}

/**	
 *	@function: setProxThreshold
 *	@summary: set priximity function's interrupt triggering
 *	@parameters:
 *	    min: lower threshold (uint16_t)
 *	    max: upper threshold (uint16_t)
 *	@return: 
 *	    bool: true if success
 */
bool APDS9930::setProxThreshold(uint16_t min, uint16_t max){
    uint8_t _buffer = 0x00;
    _buffer = (min && 0x00FF);
    _write(PILTL, _buffer);
    min >>= 8;
    _write(PILTH, min);

    _buffer = (max && 0x00FF);
    _write(PIHTL, _buffer);
    max >>= 8;
    _write(PIHTH, max);
    return true;
}

/**	
 *	@function: setAlsPersistence
 *	@summary: control the filtering capabilities of the sensor for ALS
 *	@parameters:
 *	    value: 0x00 - 0xFF
 *	@return: 
 *	    bool: true if success
 */
bool APDS9930::setAlsPersistence(uint8_t value){
    if(value > 0x0F) return false;
    uint8_t _buffer = _read(PERS);
    _buffer &= 0xF0;
    _buffer |= value;
    _write(PERS, _buffer);
    return true;
}

/**	
 *	@function: setProxPersistence
 *	@summary: control the filtering capabilities of the sensor for Prox.
 *	@parameters:
 *	    value: 0x00 - 0xFF
 *	@return: 
 *	    bool: true if success
 */
bool APDS9930::setProxPersistence(uint8_t value){
    if(value > 0x0F) return false;
    uint8_t _buffer = _read(PERS);
    _buffer &= 0x0F;
    _buffer |= (value << 4);
    _write(PERS, _buffer);
    return true;
}

/**	
 *	@function: setProxPulse
 *	@summary: Specifies the number of proximity pulses to be generated.
 *	@parameters:
 *	    count: 0x00 - 0xFF
 *	    (0x08: recommanded value)
 *	@return: 
 *	    bool: true if success
 */
bool APDS9930::setProxPulse(uint8_t count){
    _write(PPULSE, count);
    return true;
}

/**	
 *	@function: setGain
 *	@summary: configure proximity and ALS gain
 *	@parameters:
 *	    prox_gain:
 *	        0: 1x gain
 *	        1: 2x gain
 *	        2: 4x gain
 *	        3: 8x gain
 *
 *	    als_gain:
 *	        0: 1x gain
 *	        1: 8x gain
 *	        2: 16x gain
 *	        3: 120x gain
 *	    (0x08: recommanded value)
 *	@return: 
 *	    bool: true if success
 */
bool APDS9930::setGain(uint8_t prox_gain, uint8_t als_gain){
    if((prox_gain > 3) & (als_gain > 3)) return false;
    uint8_t _buffer = _read(CONTROL);
    _buffer &= 0xF0;
    _buffer |= (prox_gain << 2) | als_gain;
    _write(CONTROL, _buffer);
    return true;
}

/**	
 *	@function: setLedDrive
 *	@summary: configure the current to send to the IR LED
 *	@parameters:
 *	    value:
 *	           PDL = 0      PDL = 1
 *	        0: 100mA        11.1mA
 *	        1: 50mA         5.6mA
 *	        2: 25mA         2.8mA
 *	        2: 12.5mA       1.4mA
 *	@return: 
 *	    bool: true if success
 */
bool APDS9930::setLedDrive(uint8_t value){
    if(value > 3) return false;
    uint8_t _buffer = _read(CONTROL);
    _buffer &= 0x3F;
    _buffer |= (value << 6);
    _write(CONTROL, _buffer);
    return true;
}

/**	
 *	@function: isAlsValid
 *	@summary: return ALS data validity status
 *	@parameters: none
 *	@return: 
 *	    bool: flag status
 */
bool APDS9930::isAlsValid(){
    uint8_t _buffer = _read(STATUS);
    if(_buffer & 1) return true;
    return false;
}

/**	
 *	@function: isProxValid
 *	@summary: return Proximity data validity status
 *	@parameters: none
 *	@return: 
 *	    bool: flag status
 */
bool APDS9930::isProxValid(){
    uint8_t _buffer = _read(STATUS);
    if(_buffer & (1 << 1)) return true;
    return false;
}

/**	
 *	@function: isAlsInt
 *	@summary: return ALS interrupt status
 *	@parameters: none
 *	@return: 
 *	    bool: flag status
 */
bool APDS9930::isAlsInt(){
    uint8_t _buffer = _read(STATUS);
    if(_buffer & (1 << 4)) return true;
    return false;
}

/**	
 *	@function: isProxInt
 *	@summary: return Proximity interrupt status
 *	@parameters: none
 *	@return: 
 *	    bool: flag status
 */
bool APDS9930::isProxInt(){
    uint8_t _buffer = _read(STATUS);
    if(_buffer & (1 << 5)) return true;
    return false;
}

/**	
 *	@function: isProxSaturated
 *	@summary: return Proximity saturation status
 *	@parameters: none
 *	@return: 
 *	    bool: flag status
 */
bool APDS9930::isProxSaturated(){
    uint8_t _buffer = _read(STATUS);
    if(_buffer & (1 << 6)) return true;
    return false;
}

/**	
 *	@function: readCH0
 *	@summary: read channel 0 data
 *	@parameters: none
 *	@return: 
 *	    uint16_t: channel 0 data
 */
uint16_t APDS9930::readCH0(){
    if(isAlsValid())
        return _readWord(CHO_DATAL);
}

/**	
 *	@function: readCH1
 *	@summary: read channel 1 data
 *	@parameters: none
 *	@return: 
 *	    uint16_t: channel 1 data
 */
uint16_t APDS9930::readCH1(){
    if(isProxValid())
        return _readWord(CH1_DATAL);
}

/**	
 *	@function: readProx
 *	@summary: read proximity data
 *	@parameters: none
 *	@return: 
 *	    uint16_t: proximity data
 */
uint16_t APDS9930::readProx(){
    if(isProxValid())
        return _readWord(PDATAL);
}

/**	
 *	@function: setProxOffset
 *	@summary: set the proximity function's offset for calibratioon purpose
 *	@parameters:
 *	    sign: 
 *	        0: negative
 *	        1: positive
 *	    value: the magnitude of the offset
 *	@return: none
 */
void APDS9930::setProxOffset(bool sign, uint8_t value){
    if(sign){
        value |= (1 << 7);
    }else{
        value &= ~(1 << 7);
    }
    _write(POFFSET, value);
}

/**	
 *	@function: off
 *	@summary: powerdown the sensor
 *	@parameters: none
 *	@return: 
 *	    bool: true if success
 */
bool APDS9930::off(){
    _write(ENABLE, 0x00);
    return true;
}

/**	
 *	@function: on
 *	@summary: power on the sensor configure it
 *	@parameters: none
 *	@return: 
 *	    bool: true if success
 */
bool APDS9930::on(){
    _write(ENABLE, WEN | PEN | AEN | PON);
    return true;
}


