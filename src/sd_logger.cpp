#include "sd_logger.h"
#include "config.h"
#include "bmp280.h"
#include "mpu6050.h"

#include <SPI.h>
#include <SD.h>

static File logFile;
static int flush_counter = 0;
#define FLUSH_EVERY 10

extern float altitude;

static String getNextFileName() {
  int index = 1;
  String filename;

  while (true) {
    filename = "/data_" + String(index) + ".csv";

    if (!SD.exists(filename.c_str())) {
      break;
    }

    index++;
    if (index > 1000) {
      filename = "/data_overflow.csv";
      break;
    }
  }

  return filename;
}

void sd_init() {
  // Ensure CS is deasserted before starting SPI
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);

  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

  // Let SD card power rail stabilize
  delay(250);

  // Retry loop — gives the card a few chances before halting
  int attempts = 0;
  const int MAX_ATTEMPTS = 5;

  while (!SD.begin(SD_CS)) {
    attempts++;
    Serial.printf("SD init failed (attempt %d/%d)!\n", attempts, MAX_ATTEMPTS);

    if (attempts >= MAX_ATTEMPTS) {
      Serial.println("SD permanently failed. Check wiring, card format (FAT32), and power supply.");
      while (1) {
        delay(1000); // halt but yield to watchdog
      }
    }

    SD.end();               // release SPI before retrying
    delay(500);
    SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
    delay(100);
  }

  Serial.println("SD OK");

  String filename = getNextFileName();
  logFile = SD.open(filename.c_str(), FILE_WRITE);

  if (!logFile) {
    Serial.println("File open failed!");
    while (1) {
      delay(1000);
    }
  }

  Serial.print("Logging to: ");
  Serial.println(filename);
  Serial.print("File size after open: ");
  Serial.println(logFile.size());

  // Write CSV header
  // time(ms), pressure(Pa), altitude(m), ntc_raw(ADC), ax/ay/az(m/s2), gx/gy/gz(rad/s)
  logFile.println("time,pressure,altitude,temp_ntc,ax,ay,az,gx,gy,gz");
  logFile.flush();
}

void sd_log() {
  if (!logFile) return; // guard: skip silently if file isn't open

  unsigned long t = millis();
  int ntc_raw = analogRead(NTC_PIN);

  logFile.printf("%lu,%.2f,%.4f,%d,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f\n",
                 t,
                 bmp_pressure,
                 altitude,
                 ntc_raw,
                 ax, ay, az,
                 gx, gy, gz);

  if (++flush_counter >= FLUSH_EVERY) {
    logFile.flush();
    flush_counter = 0;
  }
}
