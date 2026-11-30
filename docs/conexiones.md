# Esquema de conexiones con la pantalla

Esquema físico del montaje entre el ESP32-S3 y la pantalla OLED mediante bus I2C:

![Esquema de conexiones](esquema_conexiones.jpeg)

| Terminal de pantalla | Terminal ESP32-S3 verificado |
|---|---|
| Alimentación (VCC) | 3V3 (3.3 V) |
| GND | GND |
| SDA | GPIO8 |
| SCL | GPIO9 |

**Modelo y configuración validados:** Pantalla OLED SSD1306 (128×64) comunicada por I2C en la dirección `0x3C`, alimentada a 3.3 V con `GPIO8` (SDA) y `GPIO9` (SCL).
