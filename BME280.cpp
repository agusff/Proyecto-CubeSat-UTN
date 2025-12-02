#include "BME280.h"

void BME280Sensor::setWire(TwoWire* wire) {
  _wire = wire;
}

bool BME280Sensor::begin() {
  if (!_wire) return false; 

  if (!bme.begin(0x77, _wire)) {  
    return false;
  }

  return true;
}

bool BME280Sensor::readData() {
  if (!isConnected()) return false; // Agregado para evitar bloqueo

  temp = bme.readTemperature(); 
  press = bme.readPressure();   
  hum = bme.readHumidity();
  return true;
}

bool BME280Sensor::isConnected() {
  _wire->beginTransmission(0x77);
  return (_wire->endTransmission() == 0);
}

float BME280Sensor::getTemp() { return temp; }
float BME280Sensor::getPress() { return press; }
float BME280Sensor::getHum() { return hum; }