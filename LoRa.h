#ifndef LORA_H
#define LORA_H

#include "Arduino.h"
#include "LoRaWan_APP.h"

// Configuración LoRa por defecto
#define RF_FREQUENCY        915000000 // Hz
#define TX_OUTPUT_POWER     5         // dBm
#define LORA_BANDWIDTH      0         // [0: 125 kHz, 1: 250 kHz, 2: 500 kHz]
#define LORA_SPREADING_FACTOR 7
#define LORA_CODINGRATE     1
#define LORA_PREAMBLE_LENGTH 8
#define LORA_SYMBOL_TIMEOUT 0
#define LORA_FIX_LENGTH_PAYLOAD_ON false
#define LORA_IQ_INVERSION_ON false
#define RX_TIMEOUT_VALUE    1000
#define BUFFER_SIZE         128       // Ajustá según el tamaño de tus paquetes

class LoRa {
  private:
    static void onTxDone();        // Callback TX completada
    static void onTxTimeout();     // Callback TX timeout

    static bool lora_idle;         // Estado de transmisión
    static char txpacket[BUFFER_SIZE];

  public:
    LoRa();                 // Constructor
    bool begin();                  // Inicializa LoRa
    bool send(String data);        // Envía un String
    void process();                // Atiende interrupciones de LoRa (Radio.IrqProcess)

};

#endif
