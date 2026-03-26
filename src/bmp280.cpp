#include "bmp280.h"
#include "config.h"
#include <Arduino.h>

TwoWire I2C_BMP = Wire1;

float bmp_temp;
float bmp_pressure;

static uint16_t dig_T1;
static int16_t dig_T2, dig_T3;
static uint16_t dig_P1;
static int16_t dig_P2, dig_P3, dig_P4, dig_P5, dig_P6, dig_P7, dig_P8, dig_P9;

static int32_t t_fine;
static float P0 = 0.0f;

static uint16_t read16(uint8_t reg) {
  I2C_BMP.beginTransmission(BMP_ADDR);
  I2C_BMP.write(reg);
  I2C_BMP.endTransmission(false);
  I2C_BMP.requestFrom(BMP_ADDR, 2);
  return (I2C_BMP.read() | (I2C_BMP.read() << 8));
}

static void writeReg(uint8_t reg, uint8_t val) {
  I2C_BMP.beginTransmission(BMP_ADDR);
  I2C_BMP.write(reg);
  I2C_BMP.write(val);
  I2C_BMP.endTransmission();
}

static void readCalib() {
  dig_T1 = read16(0x88);
  dig_T2 = (int16_t)read16(0x8A);
  dig_T3 = (int16_t)read16(0x8C);
  dig_P1 = read16(0x8E);
  dig_P2 = (int16_t)read16(0x90);
  dig_P3 = (int16_t)read16(0x92);
  dig_P4 = (int16_t)read16(0x94);
  dig_P5 = (int16_t)read16(0x96);
  dig_P6 = (int16_t)read16(0x98);
  dig_P7 = (int16_t)read16(0x9A);
  dig_P8 = (int16_t)read16(0x9C);
  dig_P9 = (int16_t)read16(0x9E);
}

void bmp_init() {
  I2C_BMP.begin(BMP_SDA, BMP_SCL);
  writeReg(0xF4, 0x27);
  writeReg(0xF5, 0xA0);
  readCalib();
}

void bmp_read() {
  I2C_BMP.beginTransmission(BMP_ADDR);
  I2C_BMP.write(0xF7);
  I2C_BMP.endTransmission(false);
  I2C_BMP.requestFrom(BMP_ADDR, 6);

  int32_t adc_P = (I2C_BMP.read() << 12) | (I2C_BMP.read() << 4) | (I2C_BMP.read() >> 4);
  int32_t adc_T = (I2C_BMP.read() << 12) | (I2C_BMP.read() << 4) | (I2C_BMP.read() >> 4);

  int32_t var1 = ((((adc_T >> 3) - ((int32_t)dig_T1 << 1))) * dig_T2) >> 11;
  int32_t var2 = (((((adc_T >> 4) - ((int32_t)dig_T1)) *
                   ((adc_T >> 4) - ((int32_t)dig_T1))) >> 12) *
                   dig_T3) >> 14;

  t_fine = var1 + var2;
  bmp_temp = (t_fine * 5 + 128) >> 8;
  bmp_temp /= 100;

  int64_t var1p = ((int64_t)t_fine) - 128000;
  int64_t var2p = var1p * var1p * dig_P6;
  var2p += (var1p * dig_P5) << 17;
  var2p += ((int64_t)dig_P4) << 35;

  var1p = ((var1p * var1p * dig_P3) >> 8) + ((var1p * dig_P2) << 12);
  var1p = (((((int64_t)1) << 47) + var1p) * dig_P1) >> 33;

  if (var1p == 0) {
#ifdef TESTING
    Serial.println("BMP read skipped: var1p == 0");
#endif
    return;
  }

  int64_t p = 1048576 - adc_P;
  p = (((p << 31) - var2p) * 3125) / var1p;

  var1p = (dig_P9 * (p >> 13) * (p >> 13)) >> 25;
  var2p = (dig_P8 * p) >> 19;

  p = ((p + var1p + var2p) >> 8) + ((int64_t)dig_P7 << 4);
  bmp_pressure = p / 256.0f;

#if USE_DYNAMIC_P0
  if (P0 == 0.0f && bmp_pressure > 50000.0f) {
    P0 = bmp_pressure;
  }
#endif
}

float bmp_getAltitude() {
#if USE_DYNAMIC_P0
  if (P0 == 0.0f) return 0.0f;  // not calibrated yet
  float ref = P0;
#else
  float ref = SEA_LEVEL_PRESSURE;
#endif
  return 44330.0f * (1.0f - powf(bmp_pressure / ref, ALT_EXPONENT));
}

void bmp_print() {
  Serial.printf("Temp BMP: %.2f C\n", bmp_temp);
  Serial.printf("Pressure: %.2f Pa (%.2f hPa)\n", bmp_pressure, bmp_pressure / 100.0f);
}
