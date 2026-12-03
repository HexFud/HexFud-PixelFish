# HexFud PixelFish

**HexFud PixelFish** is an interactive virtual aquarium deskbuddy. Its goal is to pair a small animated aquarium display with physical inputs, sound, motion sensing, and ambient lighting.

The design is built around an **ESP32-C6-MINI-1** and uses together a USB-C connection or a single-cell LiPo battery system (when the USB is inserted it automatically charges the batteries and powers the hardware. As soon as you unplug it it switches its power to the batteries), an SPI display connector an I2S audio amplifier an I2C accelerometer and fuel gauge a Hall-effect sensor and addressable RGB LEDs (mind that the LEDs won't power on without a USB connection. Mind that this is an intentional hardware limitation).

## What the project is for

I was tired of the simple and repetitive deskbuddys available on the internet so i designed a personal one! 
I tried to make hte project responsive and funny to use. A display provides the visual a motion sensor and Hall-effect input provide physical interaction an audio amplifier and RGB LEDs provide feedback.

## Main hardware

| Subsystem | Design elements | Intended role |
|---|---|---|
| Controller | ESP32-C6-MINI-1 | Runs the aquarium application and connects the peripherals |
| USB | USB-C receptacle, USBLC6-2SC6 ESD protection, CC resistors | USB connection, native USB data, and power input |
| Battery and power | MCP73831 charger, AO3401A P-channel MOSFET, SS14 Schottky diode, AP2112K-3.3 LDO | LiPo charging and generation of the 3.3 V rail |
| Battery monitoring | MAX17048 fuel gauge | Reports LiPo state of charge over I²C |
| Display | Seven-pin FPC connector for an SPI OLED | Connects the display panel to the ESP32 |
| Audio | MAX98357A I²S amplifier and two-wire speaker connection | Plays sound through a small speaker |
| Motion | LIS2DW12 accelerometer | Supplies motion data over I²C and an interrupt signal |
| User input | DRV5032 Hall-effect digital sensor | Detects a magnetic input, intended as a “feed” interaction |
| Lighting | Eight SK6812MINI-E addressable RGB LEDs | Adds animated light effects; **intended to be powered only while USB is present** |

## Pin assignments

The following assignments are taken from the current schematic and are provided as a quick reference. Check the latest KiCad schematic before wiring or writing firmware.

| ESP32-C6 signal | Connected function |
|---|---|
| GPIO0 | `HALL_OUT` — Hall sensor output |
| GPIO1 | `OLED_RES` — OLED reset |
| GPIO2 | `OLED_CS` — OLED chip select |
| GPIO3 | `OLED_DC` — OLED data/command |
| GPIO4 | `ACCEL_INT` — accelerometer interrupt |
| GPIO5 | `AUDIO_DIN` — I²S audio data |
| GPIO6 | `OLED_SCK` — SPI clock |
| GPIO7 | `OLED_MOSI` — SPI data |
| GPIO8 | Not connected |
| GPIO9 | `BOOT` button / boot strap |
| GPIO12 | USB D− |
| GPIO13 | USB D+ |
| GPIO15 | Not connected |
| GPIO18 | `I2C_SDA` |
| GPIO19 | `I2C_SCL` |
| GPIO20 | `AUDIO_BCLK` — I²S bit clock |
| GPIO21 | `AUDIO_LRC` — I²S word-select/left-right clock |
| GPIO22 | `LED_STATUS` — onboard status LED |
| GPIO23 | `LED_DATA` — addressable LED data |
| RXD0 / TXD0 | UART0 signals brought to the four-pin header |

The I2C bus is shared by the MAX17048 and LIS2DW12. The schematic includes 4.7 kΩ pull-ups to 3.3 V. The OLED is a single SPI connector in the current design; additional panels would need their own chip-select handling and verified connector pinouts.

## Project images

The following images are KiCad renders and schematic captures, not photographs of a manufactured product.

### 3D assembly

The top case part has 3 hole 2 for the BOOT and RESET buttons and the smaller one for the status LED

<p align="center">
  <img src="Media/Case1.png" alt="Top view of the PCB installed in its enclosure" width="48%">
  <img src="Media/Case2.png" alt="Side view of the PCB and enclosure" width="48%">
</p>

![Top-down enclosure view showing the control openings](Media/Case3.png)

### PCB render

![KiCad 3D render of the PCB without the enclosure](Media/Pcb1.png)

### Schematic sheets

#### USB-C input and 3.3 V regulation

![USB power and LDO schematic](Media/Schematic1.png)

#### ESP32-C6, reset, boot, and UART

![ESP32-C6 schematic](Media/Schematic2.png)

#### SPI OLED connector

![SPI OLED connector schematic](Media/Schematic3.png)

#### Hall-effect input

![Hall sensor schematic](Media/Schematic4.png)

#### LiPo charger and fuel gauge

![Battery and charger schematic](Media/Schematic5.png)

#### Audio, accelerometer, and RGB LED chain

![Audio, accelerometer, and addressable LED schematic](Media/Schematic6.png)
