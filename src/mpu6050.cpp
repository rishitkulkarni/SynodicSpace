#include "mpu6050.h"
#include "config.h"
#include <Arduino.h>
TwoWire I2C_MPU = Wire;

// Outputs
float ax, ay, az;
float gx, gy, gz;
float mpu_temp;

// ---------- I2C HELPERS ----------
static void writeReg(uint8_t reg, uint8_t data) {
  I2C_MPU.beginTransmission(MPU_ADDR);
  I2C_MPU.write(reg);
  I2C_MPU.write(data);
  I2C_MPU.endTransmission();
}

// ---------- INIT ----------
void mpu_init() {
  I2C_MPU.begin(MPU_SDA, MPU_SCL);

  writeReg(0x6B, 0x00); // wake
  writeReg(0x1C, 0x10); // ±8g
  writeReg(0x1B, 0x08); // 500 dps
  writeReg(0x1A, 0x04); // 21 Hz
}

// ---------- READ ----------
void mpu_read() {
  I2C_MPU.beginTransmission(MPU_ADDR);
  I2C_MPU.write(0x3B);
  I2C_MPU.endTransmission(false);
  I2C_MPU.requestFrom(MPU_ADDR, 14);

  int16_t raw_ax = (I2C_MPU.read() << 8) | I2C_MPU.read();
  int16_t raw_ay = (I2C_MPU.read() << 8) | I2C_MPU.read();
  int16_t raw_az = (I2C_MPU.read() << 8) | I2C_MPU.read();

  int16_t raw_temp = (I2C_MPU.read() << 8) | I2C_MPU.read();

  int16_t raw_gx = (I2C_MPU.read() << 8) | I2C_MPU.read();
  int16_t raw_gy = (I2C_MPU.read() << 8) | I2C_MPU.read();
  int16_t raw_gz = (I2C_MPU.read() << 8) | I2C_MPU.read();

  // Convert
  ax = (raw_ax / MPU_ACCEL_LSB_PER_G) * GRAVITY;
  ay = (raw_ay / MPU_ACCEL_LSB_PER_G) * GRAVITY;
  az = (raw_az / MPU_ACCEL_LSB_PER_G) * GRAVITY;

  gx = (raw_gx / MPU_GYRO_LSB_PER_DPS) * (PI / 180.0);
  gy = (raw_gy / MPU_GYRO_LSB_PER_DPS) * (PI / 180.0);
  gz = (raw_gz / MPU_GYRO_LSB_PER_DPS) * (PI / 180.0);

  mpu_temp = (raw_temp / MPU_TEMP_SCALE) + MPU_TEMP_OFFSET;
}

// ---------- PRINT ----------
void mpu_print() {
  Serial.printf("Accel: %.2f %.2f %.2f m/s^2\n", ax, ay, az);
  Serial.printf("Gyro: %.2f %.2f %.2f rad/s\n", gx, gy, gz);
  Serial.printf("Temp MPU: %.2f C\n", mpu_temp);
}
