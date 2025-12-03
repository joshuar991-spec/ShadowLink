#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

// Board-specific configurations for the T-Pager. Include the core header for common types.
#include "ShadowLink.h"

// Authoritative GPIO assignments for LilyGo T-Pager (ESP32-S3)

// SPI shared bus (LoRa, NFC, Display)
#define TP_SPI_SCK   35
#define TP_SPI_MISO  33
#define TP_SPI_MOSI  34

// LoRa SX1262 pins
#define TP_LORA_CS    36
#define TP_LORA_RST   47
#define TP_LORA_DIO1  14
#define TP_LORA_BUSY  48

// NFC ST25R3916
#define TP_NFC_CS    39
#define TP_NFC_INT   5

// Display ST7796
#define TP_DISP_DC   37
#define TP_DISP_BL   42
#define TP_DISP_CS   38

// I2C bus
#define TP_I2C_SDA   3
#define TP_I2C_SCL   2

// Keyboard controller (TCA8418)
#define TP_KBD_INT   6

// Rotary encoder
#define TP_ENC_A     40
#define TP_ENC_B     41
#define TP_ENC_BTN   7

// GPS GNSS (MIA-M10Q)
#define TP_GPS_TX    12
#define TP_GPS_RX    4
#define TP_GPS_PPS   13

// I2S Audio (ES8311)
#define TP_I2S_WS    18
#define TP_I2S_BCLK  11
#define TP_I2S_MCLK  10
#define TP_I2S_DOUT  45
#define TP_I2S_DIN   17

#endif // BOARD_CONFIG_H