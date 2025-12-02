#ifndef BME280_H
#define BME280_H

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

class BME280Sensor {
  private:
    uint8_t sda, scl;
    Adafruit_BME280 bme;
    TwoWire* _wire;

    float temp, press, hum;

  public:
    void setWire(TwoWire* wire);
    bool begin();
    bool readData();
    bool isConnected();

    float getTemp();
    float getPress();
    float getHum();
};

#endif