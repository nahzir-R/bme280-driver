#ifndef INC_BME280_H_
#define INC_BME280_H_

#include <stdint.h>

#define BME280_ADDR (0x76 << 1)
#define BME280_REG_CTRL_HUM 0xF2
#define BME280_REG_CTRL_MEAS 0xF4
#define BME280_REG_CONFIG 0xF5
#define BME280_START_REG_DATA 0xF7
#define BME280_REG_CALIB_TEMP 0x88
#define BME280_REG_CALIB_H1 0xA1
#define BME280_REG_CALIB_H 0xE1
#define BME280_REG_CALIB_H6 0xE7

typedef struct {
	int8_t (*write)(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len);
	int8_t (*read)(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len);
} BME280_IO;
typedef struct {
	uint16_t dig_T1;
	int16_t  dig_T2;
	int16_t  dig_T3;
	uint8_t  dig_H1;
	int16_t  dig_H2;
	uint8_t  dig_H3;
	int16_t  dig_H4;
	int16_t  dig_H5;
	int8_t	dig_H6;
	int32_t t_fine;
} BME280_Calibrate_Data;

void BME280_Init(BME280_IO *io);

void BME280_ReadCalib(BME280_IO *io, BME280_Calibrate_Data *calib);

void BME280_ReadRawData(BME280_IO *io, uint8_t *buf);

int32_t BME280_CompensateTemp(int32_t adc_T, BME280_Calibrate_Data *calib);

uint32_t BME280_CompensateHumidity(int32_t adc_H, BME280_Calibrate_Data *calib);


#endif /* INC_BME280_H_ */
