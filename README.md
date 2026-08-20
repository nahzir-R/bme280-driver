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
- I2C address is 0x76 by default (SDO pin tied to GND), if SDO is tied to 3.3V change BME280_ADDR in bme280.h to 0x77

## BME280_IO Struct
```c
typedef struct {
	int8_t (*write)(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len);
	int8_t (*read)(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len);
} BME280_IO;
```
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

  ### Initialization:
  ```c
  BME280_IO io;
  BME280_Calibrate_Data calib;

  io.write = your_write_function; //make platform specific
  io.read = your_read_function;  //make platform specifc

  BME280_Init(&io);
  BME280_ReadCalib(&io, &calib);
```

  ### Reading Data:
  ```c
  uint8_t raw[8];
	BME280_ReadRawData(&io, raw);

	int32_t adc_T = ((int32_t)raw[3] << 12) | ((int32_t)raw[4] << 4) | (raw[5] >> 4);
	int32_t adc_H = ((int32_t)raw[6] << 8) | raw[7];

	int32_t temp = BME280_CompensateTemp(adc_T, &calib);
	uint32_t hum = BME280_CompensateHumidity(adc_H, &calib);
  ```

  ### Driver Validation:
  -Unit tested driver functionality using the Unity testing framework during implementation in      humidity control system.
  -Tests cover compensation math correctness, boundary condiditons, and proportional control logic

## Usage Example
### STM32 Implementation example
```c
int8_t STM_I2C_Write(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len){
	uint8_t buf[len + 1];

	//sets first byte to register address and 2nd to data
	buf[0] = reg_addr;
	memcpy(&buf[1], data, len);

	//transmit over i2c
	return HAL_I2C_Master_Transmit(&hi2c1, dev_addr, buf, len + 1, 100);
}

int8_t STM_I2C_Read(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len){
	HAL_I2C_Master_Transmit(&hi2c1, dev_addr, &reg_addr, 1, 100);
	return HAL_I2C_Master_Receive(&hi2c1, dev_addr, data, len, 100);
}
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
