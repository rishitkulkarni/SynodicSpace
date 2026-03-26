#ifndef CONFIG_H
#define CONFIG_H

#define TESTING 1
#define SD_CS   5
#define SD_SCK  18
#define SD_MISO 19
#define SD_MOSI 23

// =============================
// NTC CONFIG
// =============================
#define NTC_PIN 34
// =============================
// I2C CONFIG
// =============================
#define MPU_SDA 21
#define MPU_SCL 22

#define BMP_SDA 25
#define BMP_SCL 26

#define MPU_ADDR 0x68
#define BMP_ADDR 0x76   // change to 0x77 if needed


// =============================
// MPU6050 CONFIG
// =============================

// Accel range options:
// 2G  → 16384
// 4G  → 8192
// 8G  → 4096
// 16G → 2048
#define MPU_ACCEL_LSB_PER_G 4096.0   // currently ±8g

// Gyro range options:
// 250  → 131
// 500  → 65.5
// 1000 → 32.8
// 2000 → 16.4
#define MPU_GYRO_LSB_PER_DPS 65.5    // currently 500 dps

// Gravity constant
#define GRAVITY 9.80665


// =============================
// MPU TEMP CONFIG
// =============================
#define MPU_TEMP_SCALE 340.0
#define MPU_TEMP_OFFSET 36.53


// =============================
// BMP280 CONFIG
// =============================

// Sea level pressure (Pa)
//Override at runtime for best accuracy
#define SEA_LEVEL_PRESSURE 101325.0

// Enable dynamic ground calibration
#define USE_DYNAMIC_P0 1


// =============================
// ALTITUDE CONFIG
// =============================

// Barometric formula exponent
#define ALT_EXPONENT 0.1903

// Max altitude sanity check (meters)
#define MAX_VALID_ALTITUDE 30000


// =============================
// TIMING CONFIG
// =============================
#define LOOP_DELAY_MS 10


// =============================
// DEBUG CONFIG
// =============================
#define ENABLE_SERIAL_OUTPUT 1


#endif
