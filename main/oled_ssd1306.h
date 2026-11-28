#ifndef OLED_SSD1306_H
#define OLED_SSD1306_H
#include <stdint.h>
#include "esp_err.h"
esp_err_t oled_init(void);
esp_err_t oled_show(const uint8_t framebuffer[1024]);
#endif
