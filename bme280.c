#include "bme280.h"

void BME280_Init(BME280_IO *io){
	uint8_t data;

	//sets humidity oversampling to x1 (Adjust to desired oversampling)
	data = 0x01;
	io->write(BME280_ADDR, BME280_REG_CTRL_HUM, &data, 1);

	//sets temperature oversampling to x1, pressure oversampling to x1, and sets component in normal mode (Adjust for desired oversampling and mode)
	data = 0x27;
	io->write(BME280_ADDR, BME280_REG_CTRL_MEAS, &data, 1);

	//sets standby time to 500ms, IIR filter to x4 (Adjust for desired standby and filter values)
	data = 0x8C;
	io->write(BME280_ADDR, BME280_REG_CONFIG, &data, 1);
}

void BME280_ReadCalib(BME280_IO *io, BME280_Calibrate_Data *calib){
	uint8_t buf[6];

	//Temperature Calibration Block
	io->read(BME280_ADDR, BME280_REG_CALIB_TEMP, buf, 6);
	calib->dig_T1 = (uint16_t)(buf[1] << 8) | buf[0];
	calib->dig_T2 = (int16_t)(buf[3] << 8) | buf[2];
	calib->dig_T3 = (int16_t)(buf[5] << 8) | buf[4];

	//Humidity Calibration Block
	io->read(BME280_ADDR, BME280_REG_CALIB_H, buf, 6);
	calib->dig_H2 = (int16_t)(buf[1] << 8) | buf[0];
	calib->dig_H3 = buf[2];
	calib->dig_H4 = (int16_t)(buf[3] << 4) | (buf[4] & 0x0F);
	calib->dig_H5 = (int16_t)(buf[5] << 4) | (buf[4] >> 4);

	io->read(BME280_ADDR, BME280_REG_CALIB_H1, (uint8_t*)&calib->dig_H1, 1);

	io->read(BME280_ADDR, BME280_REG_CALIB_H6, (uint8_t*)&calib->dig_H6, 1);
}

void BME280_ReadRawData(BME280_IO *io, uint8_t *buf){
	io->read(BME280_ADDR, BME280_START_REG_DATA, buf, 8);
}

//Converts raw ADC Temp reading into calibrated value
//MUST BE CALLED BEFORE BME280_CompensateHumidity
int32_t BME280_CompensateTemp(int32_t adc_T, BME280_Calibrate_Data *calib){
	int32_t var1, var2, T;

    var1 = ((((adc_T >> 3) - ((int32_t)calib->dig_T1 << 1))) * ((int32_t)calib->dig_T2)) >> 11;
    var2 = (((((adc_T >> 4) - ((int32_t)calib->dig_T1)) * ((adc_T >> 4) - ((int32_t)calib->dig_T1))) >> 12) * ((int32_t)calib->dig_T3)) >> 14;
    calib->t_fine = var1 + var2;
    T = (calib->t_fine * 5 + 128) >> 8;
    return T; // in hundredths of degrees C, divide by 100 for real value

}
//Converts raw ADC Humidity reading into calibrated value
//MUST BE CALLED AFTER BME280_CompensateTemp
uint32_t BME280_CompensateHumidity(int32_t adc_H, BME280_Calibrate_Data *calib){
    int32_t v_x1_u32r;
    v_x1_u32r = (calib->t_fine - ((int32_t)76800));
    v_x1_u32r = (((((adc_H << 14) - (((int32_t)calib->dig_H4) << 20) - (((int32_t)calib->dig_H5) * v_x1_u32r)) +
                ((int32_t)16384)) >> 15) *
                (((((((v_x1_u32r * ((int32_t)calib->dig_H6)) >> 10) *
                (((v_x1_u32r * ((int32_t)calib->dig_H3)) >> 11) + ((int32_t)32768))) >> 10) +
                ((int32_t)2097152)) * ((int32_t)calib->dig_H2) + 8192) >> 14));
    v_x1_u32r = (v_x1_u32r - (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7) *
                ((int32_t)calib->dig_H1)) >> 4));
    v_x1_u32r = (v_x1_u32r < 0 ? 0 : v_x1_u32r);
    v_x1_u32r = (v_x1_u32r > 419430400 ? 419430400 : v_x1_u32r);
    return (uint32_t)(v_x1_u32r >> 12); // divide by 1024 for %RH
}
