# ESP32-S3 LoRa Wireless Communication

A wireless communication system using the ESP32-S3 microcontroller and SX1276 LoRa transceiver module. This project demonstrates long-range wireless communication with packet reception and RSSI (Received Signal Strength Indicator) monitoring.

## Hardware Requirements

- **Microcontroller**: ESP32-S3
- **LoRa Module**: SX1276 (or compatible: SX1277, SX1278, SX1279)
- **Frequency Band**: 915 MHz (configurable)
- **Interface**: SPI
- **Antenna**: Appropriate for frequency band (915 MHz or 868 MHz/433 MHz)

## Features

- 📡 **Long-Range Communication**
  - LoRa modulation for extended range (up to several kilometers)
  - 915 MHz frequency band (US/Australia standard)
  - Adjustable transmission power (up to 23 dBm)

- 📊 **Signal Quality Monitoring**
  - RSSI (Received Signal Strength Indicator) measurement
  - Real-time signal quality feedback
  - Helps optimize antenna placement and range testing

- ⚙️ **Configurable Parameters**
  - Spreading Factor (SF): 7 (adjustable 6-12)
  - Coding Rate (CR): 5 (4/5 rate)
  - Bandwidth: Default 125 kHz
  - TX Power: 23 dBm (maximum)

- 🔄 **Dual Mode Capability**
  - Receive mode (currently active)
  - Transmit mode (commented out, ready to enable)
  - Easy switching between modes

## Pin Configuration

### SPI Connections (SX1276 ↔ ESP32-S3)

| ESP32-S3 Pin | Function | SX1276 Pin | Description |
|--------------|----------|------------|-------------|
| GPIO 12      | SCK      | SCK        | SPI Clock |
| GPIO 13      | MISO     | MISO       | Master In Slave Out |
| GPIO 11      | MOSI     | MOSI       | Master Out Slave In |
| GPIO 14      | SS (CS)  | NSS        | Chip Select |
| GPIO 10      | RST      | RESET      | Reset Pin |
| GPIO 21      | DI0      | DIO0       | Interrupt Request |
| 3.3V         | Power    | VCC        | Power Supply |
| GND          | Ground   | GND        | Ground |

**Note**: Always connect an appropriate antenna to the SX1276 ANT pin before powering on!

## Required Libraries

Install the following library through the Arduino Library Manager:

- **LoRa** by Sandeep Mistry

## Installation

1. **Clone this repository:**
   ```bash
   git clone https://github.com/yourusername/esp32-s3-lora-test.git
   ```

2. **Open in Arduino IDE:**
   - Open `lora_test.ino`

3. **Install required library:**
   - Go to **Sketch** → **Include Library** → **Manage Libraries**
   - Search for "LoRa" by Sandeep Mistry
   - Click Install

4. **Select your board:**
   - **Tools** → **Board** → **ESP32 Arduino** → **ESP32S3 Dev Module**

5. **Select COM port:**
   - **Tools** → **Port** → Select your ESP32-S3 port

6. **Upload the sketch**

7. **Open Serial Monitor:**
   - Set baud rate to **115200**

## Current Configuration

### LoRa Parameters

| Parameter | Value | Description |
|-----------|-------|-------------|
| Frequency | 915 MHz | ISM band for US/Australia/South America |
| Spreading Factor | 7 | Balance between range and data rate |
| Coding Rate | 4/5 | Error correction ratio |
| TX Power | 23 dBm | Maximum transmission power (~200 mW) |
| Bandwidth | 125 kHz | Default (not explicitly set) |

### Operating Mode

- **Current Mode**: Receiver
- **Transmit Code**: Commented out (lines 37-43)
- **Receive Code**: Active (lines 49-62)

## How It Works

### Receiver Mode (Current)

1. Initializes SPI and LoRa module on startup
2. Configures LoRa parameters (SF, CR, TX Power)
3. Continuously listens for incoming packets
4. When packet received:
   - Reads message content
   - Measures signal strength (RSSI)
   - Displays on Serial Monitor

### Transmitter Mode (To Enable)

To enable transmit mode, uncomment lines 37-43:

```cpp
void loop() {
  // Send a packet
  String message = "hi smart soc S3 ";
  LoRa.beginPacket();
  LoRa.print(message);
  LoRa.endPacket();

  Serial.println("Message sent: " + message);
  delay(2000);
}
```

## Serial Monitor Output

### Successful Initialization
```
LoRa init done.
```

### Failed Initialization
```
LoRa init failed. Check your connections.
```

### Receiving Messages
```
Received: hi smart soc S3  with RSSI -45
Received: Hello LoRa! with RSSI -52
Received: Test message with RSSI -38
```

**RSSI Values Interpretation:**
- **-30 to -50 dBm**: Excellent signal
- **-50 to -70 dBm**: Good signal
- **-70 to -90 dBm**: Fair signal
- **-90 to -120 dBm**: Poor signal
- **< -120 dBm**: Very weak or no signal

## Customization

### Change Frequency Band

For different regions:

```cpp
#define BAND    868E6  // Europe, India, Russia (868 MHz)
// OR
#define BAND    433E6  // Asia, Africa (433 MHz)
```

**Important**: Use only frequency bands legal in your region!

### Adjust Spreading Factor

Higher SF = longer range but slower data rate:

```cpp
#define SF      12     // Maximum range, slowest speed
// OR
#define SF      7      // Shorter range, faster speed
```

**SF Range**: 6-12
- **SF6**: Fastest, shortest range
- **SF12**: Slowest, longest range

### Change TX Power

Adjust transmission power (2-20 dBm):

```cpp
#define TX_PWR  20     // 100 mW output power
// OR
#define TX_PWR  14     // 25 mW output power
```

**Note**: Maximum power varies by region regulations!

### Set Bandwidth

Add in setup():

```cpp
LoRa.setSignalBandwidth(250E3);  // 250 kHz bandwidth
```

**Available**: 7.8E3, 10.4E3, 15.6E3, 20.8E3, 31.25E3, 41.7E3, 62.5E3, 125E3, 250E3, 500E3

### Enable Both TX and RX

For bidirectional communication:

```cpp
void loop() {
  // Send a packet
  LoRa.beginPacket();
  LoRa.print("Message from S3");
  LoRa.endPacket();
  
  delay(100); // Small delay between TX and RX
  
  // Check for incoming packets
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String msg = "";
    while (LoRa.available()) {
      msg += (char)LoRa.read();
    }
    Serial.println("Received: " + msg + " RSSI: " + String(LoRa.packetRssi()));
  }
  
  delay(2000); // Wait before next transmission
}
```

## Wiring Diagram

```
SX1276 Module         ESP32-S3
-------------         --------
   SCK       -------> GPIO 12
   MISO      -------> GPIO 13
   MOSI      -------> GPIO 11
   NSS (CS)  -------> GPIO 14
   RESET     -------> GPIO 10
   DIO0      -------> GPIO 21
   VCC       -------> 3.3V
   GND       -------> GND
   ANT       -------> Connect appropriate antenna!
```

**CRITICAL**: Always connect an antenna before powering on! Operating without antenna can damage the module.

## Troubleshooting

### LoRa Init Failed
- **Check wiring**: Verify all SPI connections are correct
- **Check power**: Ensure SX1276 has stable 3.3V supply
- **Check antenna**: Must be connected before power-on
- **Check module**: Try with known-working module
- **Check SPI pins**: Ensure GPIO assignments match your board

### No Messages Received
- **Verify transmitter**: Ensure another device is transmitting
- **Check frequency**: Both devices must use same frequency
- **Check parameters**: SF, CR, and bandwidth must match
- **Check antenna**: Proper antenna for frequency band
- **Check range**: Devices might be too far apart
- **Check orientation**: Antenna position affects range

### Weak Signal (Low RSSI)
- **Improve antenna**: Use higher-gain antenna
- **Reduce obstacles**: Move to open area or higher elevation
- **Increase TX power**: Both transmitter and receiver
- **Optimize placement**: Orient antennas properly
- **Reduce interference**: Move away from metal objects

### Messages Corrupted
- **Check interference**: Other devices on same frequency
- **Increase coding rate**: Better error correction
  ```cpp
  #define CR 8  // 4/8 rate for more error correction
  ```
- **Reduce data rate**: Use higher spreading factor
- **Check power supply**: Ensure stable voltage

## Performance Tips

### Maximize Range
- Use SF12 (longest range but slowest)
- Use maximum TX power (check regulations!)
- Use low coding rate (CR 5 = 4/5)
- Use directional antenna
- Position antennas with clear line-of-sight
- Elevate antennas above obstacles

### Maximize Data Rate
- Use SF6 or SF7 (fastest)
- Use higher bandwidth (250 kHz or 500 kHz)
- Reduce coding rate overhead
- Keep devices closer together

### Optimize Battery Life
- Reduce TX power when possible
- Use sleep modes between transmissions
- Reduce transmission frequency
- Use higher SF to reduce retransmissions

## LoRa Technology Overview

**LoRa (Long Range)** is a spread spectrum modulation technique providing:
- Long range: 2-15 km (urban) / 15+ km (rural)
- Low power consumption
- Good penetration through buildings
- License-free ISM bands

**Typical Applications:**
- IoT sensor networks
- Smart agriculture
- Asset tracking
- Smart cities
- Environmental monitoring
- Remote control systems

## Frequency Regulations by Region

| Region | Frequency | Max Power | Max Duty Cycle |
|--------|-----------|-----------|----------------|
| North America | 915 MHz | 30 dBm | No limit |
| Europe | 868 MHz | 14 dBm | 1% |
| Asia (most) | 433 MHz | 10 dBm | Varies |
| Australia | 915 MHz | 30 dBm | No limit |

**Always check local regulations before transmission!**

## Technical Specifications

### SX1276 Module
- **Frequency Range**: 137-1020 MHz
- **TX Power**: +20 dBm (100 mW) max
- **RX Sensitivity**: -148 dBm (SF12, 125 kHz)
- **Link Budget**: 168 dB
- **Modulation**: LoRa, FSK, OOK
- **Supply Voltage**: 1.8-3.7V (typically 3.3V)
- **Current**: 120 mA (TX @+20dBm), 10 mA (RX)

### Communication Parameters
- **Data Rate**: 0.3 kbps - 50 kbps (depending on SF)
- **Range**: Up to 15+ km (line of sight)
- **Packet Size**: Up to 256 bytes
- **CRC**: Optional automatic CRC

## Safety & Legal Warnings

⚠️ **IMPORTANT**

- Never transmit without proper antenna connected
- Comply with local radio frequency regulations
- Use only approved frequency bands for your region
- Respect maximum power limits
- Operating radio transmitters may require license in some regions
- Do not interfere with emergency or licensed services

## License

This project is open source and available under the MIT License.

## Contributing

Pull requests are welcome! For major changes, please open an issue first.

## Author

Your Name

## Resources

- [LoRa Library Documentation](https://github.com/sandeepmistry/arduino-LoRa)
- [SX1276 Datasheet](https://www.semtech.com/products/wireless-rf/lora-transceivers/sx1276)
- [ESP32-S3 Datasheet](https://www.espressif.com/en/products/socs/esp32-s3)
- [LoRa Alliance](https://lora-alliance.org/)
- [LoRaWAN Specification](https://lora-alliance.org/resource_hub/lorawan-specification-v1-1/)

## Acknowledgments

- Sandeep Mistry for the excellent LoRa library
- Semtech for LoRa technology
- Espressif for ESP32-S3 platform
- Arduino community for development tools
