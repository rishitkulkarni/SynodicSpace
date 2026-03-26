#include <Arduino.h>
#include "config.h"
#include "mpu6050.h"
#include "bmp280.h"
#include "sd_logger.h"

float altitude = 0.0f;

void setup() {
  Serial.begin(115200);
  delay(3000); // give Serial monitor time to connect

  Serial.println("=== BOOT ===");

  Serial.println("Initializing MPU...");
  mpu_init();
  Serial.println("MPU OK");

  Serial.println("Initializing BMP...");
  bmp_init();
  Serial.println("BMP OK");

  Serial.println("Initializing SD...");
  sd_init();
  Serial.println("SD OK");

  Serial.println("=== System Ready ===");
}

void loop() {
  mpu_read();
  bmp_read();

  altitude = bmp_getAltitude();

  sd_log();

#ifdef TESTING
  mpu_print();
  bmp_print();
  Serial.printf("Altitude: %.2f m\n\n", altitude);
#endif

  delay(LOOP_DELAY_MS);
}
