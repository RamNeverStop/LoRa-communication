#include <SPI.h>
#include <LoRa.h>

#define SCK     12   // GPIO5  -- SX1276's SCK
#define MISO    13   // GPIO19 -- SX1276's MISO
#define MOSI    11   // GPIO27 -- SX1276's MOSI
#define SS      14   // GPIO18 -- SX1276's CS
#define RST     10  // GPIO14 -- SX1276's RESET
#define DI0     21   // GPIO26 -- SX1276's IRQ(Interrupt Request)

#define BAND    915E6  // LoRa frequency
#define CR      5      // Coding Rate
#define SF      7      // Spreading Factor
#define TX_PWR  23     // Output power in dBm

void setup() {
  Serial.begin(115200);
  while (!Serial);

  SPI.begin(SCK, MISO, MOSI, SS);
  LoRa.setPins(SS, RST, DI0);

  if (!LoRa.begin(BAND)) {
    Serial.println("LoRa init failed. Check your connections.");
    while (true);
  } else {
    Serial.println("LoRa init done.");
  }

  LoRa.setSpreadingFactor(SF);
  LoRa.setCodingRate4(CR);
  LoRa.setTxPower(TX_PWR);
}

void loop() {
  // -----------------------------------------------------------Send a packet----------------------------------------------------------------
  String message = "hi smart soc S3 ";
  // LoRa.beginPacket();
  // LoRa.print(message);
  // LoRa.endPacket();

  // Serial.println("Message sent: " + message);
  // delay(2000);
  // -----------------------------------------------------------Send a packet----------------------------------------------------------------


  
  //---------------------------------------------------------- Receive a packet---------------------------------------------------------------
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String receivedMessage = "";

    while (LoRa.available()) {
      receivedMessage += (char)LoRa.read();
    }

    int rssi = LoRa.packetRssi();
    Serial.print("Received: ");
    Serial.print(receivedMessage);
    Serial.print(" with RSSI ");
    Serial.println(rssi);
  }
  //---------------------------------------------------------- Receive a packet---------------------------------------------------------------
}
