#include "LoRa.h"

// Variables estáticas
bool LoRa::lora_idle = true;
char LoRa::txpacket[BUFFER_SIZE];

static RadioEvents_t RadioEvents; // Eventos LoRa

LoRa::LoRa() {
  // Constructor vacío
}

bool LoRa::begin() {
  Mcu.begin(HELTEC_BOARD, SLOW_CLK_TPYE);

  RadioEvents.TxDone = onTxDone;
  RadioEvents.TxTimeout = onTxTimeout;

  Radio.Init(&RadioEvents);
  Radio.SetChannel(RF_FREQUENCY);
  Radio.SetTxConfig(MODEM_LORA, TX_OUTPUT_POWER, 0, LORA_BANDWIDTH,
                    LORA_SPREADING_FACTOR, LORA_CODINGRATE,
                    LORA_PREAMBLE_LENGTH, LORA_FIX_LENGTH_PAYLOAD_ON,
                    true, 0, 0, LORA_IQ_INVERSION_ON, 3000);

  return true;
}

bool LoRa::send(String data) {
  if (!lora_idle) {
    return false;
  }

  data.toCharArray(txpacket, BUFFER_SIZE);

  Radio.Send((uint8_t *)txpacket, strlen(txpacket));
  lora_idle = false;
  return true;
}

void LoRa::process() {
  Radio.IrqProcess(); // Necesario en loop()
}

void LoRa::onTxDone() {
  lora_idle = true;
}

void LoRa::onTxTimeout() {
  Radio.Sleep();
  lora_idle = true;
}
