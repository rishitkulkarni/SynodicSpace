#ifndef MPU6050_H
#define MPU6050_H

#include <Wire.h>

// Public variables (clean + simple)
extern float ax, ay, az;
extern float gx, gy, gz;
extern float mpu_temp;

void mpu_init();
void mpu_read();
void mpu_print();

#endif
