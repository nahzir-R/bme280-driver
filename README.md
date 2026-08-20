# BOSCH BME280 I2C DRIVER

Portable I2C driver for the Bosch BME280 Temperature and Humidity sensor written in C.

## Features
- Function Pointer I/O abstraction which allows for portability across platforms
- Register-level sensor configuration from Bosch datasheet
- Factory calibration parsing
- Bosch compensation formulas for both Temperature and Humidity

## Architecture
- `BME280_IO` struct with function pointers
- Sensor logic separate from hardware communication
- User must provide platform specific read/write glue function 

## BME280_IO Struct

### Return
  - Return 8-bit value
    - 0 for successful read/write
    - Non-Zero for failure
    
### Parameters:
  - `uint8_t dev_addr`: device address to read/write from
  - `uint8_t reg_addr`: register address to read/write from
  - `uint8_t *data`: pointer to the data user wishes to send or receive
  - `uint16_t len`: holds the length of data user wishes to read/write
    - relevant for implementing burst reads from sensor
  
## Usage Example
### STM32 Implementation example
```c
  int8_t STM_I2C_Write(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len);
  int8_t STM_I2C_Read(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len);
```

### ESP32 Implementation example
```cpp
  int8_t ESP32_I2C_Write(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len) {
    Wire.beginTransmission(dev_addr >> 1);
    Wire.write(reg_addr);
    for (int i = 0; i < len; i++) Wire.write(data[i]);
    return Wire.endTransmission();
  }
  
  int8_t ESP32_I2C_Read(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len) {
    Wire.beginTransmission(dev_addr >> 1);
    Wire.write(reg_addr);
    Wire.endTransmission(false);
    Wire.requestFrom((uint8_t)(dev_addr >> 1), (uint8_t)len);
    for (int i = 0; i < len; i++) data[i] = Wire.read();
    return 0;
  }
```
