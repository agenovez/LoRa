#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================= OLED =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDR     0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ================= LORA (ESP32) =================
#define LORA_SCK   18
#define LORA_MISO  19
#define LORA_MOSI  23
#define LORA_CS    5
#define LORA_RST   14
#define LORA_DIO0  26

void setup() {
  Serial.begin(115200);
  delay(1000);

  // ---- OLED ----
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("Error OLED");
    while (1);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("ESP32 LoRa RX");
  display.println("Inicializando...");
  display.display();

  // ---- LoRa ----
  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_CS);
  LoRa.setPins(LORA_CS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(433E6)) {
    display.println("Error LoRa");
    display.display();
    while (1);
  }

  // === PARAMETROS LORA (OBLIGATORIOS) ===
  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
  LoRa.setCodingRate4(5);
  LoRa.setSyncWord(0x12);

  display.println("LoRa RX listo");
  display.display();

  Serial.println("LoRa RX listo");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String mensaje = "";

    while (LoRa.available()) {
      mensaje += (char)LoRa.read();
    }

    int rssi = LoRa.packetRssi();

    // ---- Serial ----
    Serial.print("RX: ");
    Serial.print(mensaje);
    Serial.print(" | RSSI: ");
    Serial.println(rssi);

    // ---- OLED ----
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("Mensaje RX:");
    display.println(mensaje);
    display.println();
    display.print("RSSI: ");
    display.print(rssi);
    display.println(" dBm");
    display.display();
  }
}
