#ifndef BMP280_H
#define BMP280_H

#include <Wire.h>

extern float bmp_temp;
extern float bmp_pressure;

void bmp_init();
void bmp_read();
float bmp_getAltitude();
void bmp_print();

#endif
