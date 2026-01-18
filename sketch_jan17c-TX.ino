#include <SPI.h>
#include <LoRa.h>

// ================= LORA (ESP8266) =================
// Pines GPIO reales (ESP8266)

#define LORA_CS    15   // GPIO15 (NSS)
#define LORA_RST   16   // GPIO16
#define LORA_DIO0   5   // GPIO5

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("ESP8266 LoRa TX iniciando...");

  // --- SPI en ESP8266 NO lleva parametros ---
  SPI.begin();

  LoRa.setPins(LORA_CS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(433E6)) {
    Serial.println("Error iniciando LoRa");
    while (1);
  }

  // === PARAMETROS LORA (IGUALES AL RX) ===
  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
  LoRa.setCodingRate4(5);
  LoRa.setSyncWord(0x12);

  Serial.println("LoRa TX listo");
}

void loop() {
  Serial.println("Enviando: Hola desde ESP8266 TX");

  LoRa.beginPacket();
  LoRa.print("Hola desde ESP8266 TX");
  LoRa.endPacket();

  delay(2000);
}
