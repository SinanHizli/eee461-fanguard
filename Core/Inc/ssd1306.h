/* ssd1306.h - FanGuard icin kucuk SSD1306 (128x64, I2C) surucusu */
#ifndef FANGUARD_SSD1306_H
#define FANGUARD_SSD1306_H

#include "main.h"

#define SSD1306_W 128
#define SSD1306_H 64

/* Ekrani baslatir. Donus: HAL_OK ise ekran bulundu (0x3C veya 0x3D) */
HAL_StatusTypeDef ssd1306_init(void);

/* Sadece bellekteki tamponu temizler (ekrana gondermek icin update gerekir) */
void ssd1306_clear(void);

/* Tamponu ekrana gonderir (~25 ms, 400 kHz) */
HAL_StatusTypeDef ssd1306_update(void);

/* x: 0..127 piksel, y: 0..63 piksel, scale: 1 (6x8) veya 2 (12x16) */
void ssd1306_char(int x, int y, char c, int scale);
void ssd1306_string(int x, int y, const char *s, int scale);

/* Derece isareti icin string icinde '\x7F' kullanin, ornek: "25.0\x7F" "C" */
#define SSD1306_DEG "\x7F"

/* Ekrani ters cevir (alarm aninda yanip sonme icin) 0: normal, 1: ters */
void ssd1306_invert(int on);

/* Bulunan I2C adresi (7 bit), bulunamazsa 0 */
uint8_t ssd1306_addr(void);

#endif