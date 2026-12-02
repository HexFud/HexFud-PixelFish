#pragma once

// Confirmed from the KiCad schematic (MCU sheet).
#define PIN_HALL_OUT    0
#define PIN_OLED_RES    1
#define PIN_OLED_CS     2
#define PIN_OLED_DC     3
#define PIN_OLED_SCK    6
#define PIN_OLED_MOSI   7
#define PIN_LED_STATUS  22
// IO9 = BOOT button, IO12/IO13 = USB D-/D+, TXD0/RXD0 = UART header.

// TODO: copy these from the final schematic. -1 means not assigned yet.
#define PIN_I2C_SDA    -1
#define PIN_I2C_SCL    -1
#define PIN_ACC_INT    -1
#define PIN_I2S_BCLK   -1
#define PIN_I2S_LRCLK  -1
#define PIN_I2S_DOUT   -1
#define PIN_AMP_EN     -1
#define PIN_LED_DATA   -1

// 1 if the Hall sensor output goes low when the magnet is near.
// Check the datasheet of the exact sensor variant you assembled.
#define HALL_ACTIVE_LOW 1
