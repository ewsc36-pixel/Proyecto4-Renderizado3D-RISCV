#include "oled_ssd1306.h"
#include "driver/i2c_master.h"
#include "esp_check.h"
#include "esp_log.h"
#include "sdkconfig.h"
#define PIN_SDA 8
#define PIN_SCL 9
#define OLED_ADDR 0x3C
static const char *TAG="OLED";
static i2c_master_bus_handle_t bus;
static i2c_master_dev_handle_t dev;
static esp_err_t command(uint8_t c){
 uint8_t data[2]={0x00,c};
 return i2c_master_transmit(dev,data,sizeof(data),1000);
}
esp_err_t oled_init(void){
 i2c_master_bus_config_t cfg={
   .clk_source=I2C_CLK_SRC_DEFAULT,.i2c_port=I2C_NUM_0,
   .sda_io_num=PIN_SDA,.scl_io_num=PIN_SCL,
   .glitch_ignore_cnt=7,.flags.enable_internal_pullup=true
 };
 ESP_RETURN_ON_ERROR(i2c_new_master_bus(&cfg,&bus),TAG,"bus i2c");
 esp_err_t probe=i2c_master_probe(bus,OLED_ADDR,1000);
 if(probe!=ESP_OK){ESP_LOGE(TAG,"OLED no responde en 0x3C; probar 0x3D/cables/pullups");return probe;}
 i2c_device_config_t dcfg={.dev_addr_length=I2C_ADDR_BIT_LEN_7,
      .device_address=OLED_ADDR,.scl_speed_hz=100000};
 ESP_RETURN_ON_ERROR(i2c_master_bus_add_device(bus,&dcfg,&dev),TAG,"device");
 const uint8_t init[]={
 0xAE,0xD5,0x80,0xA8,0x3F,0xD3,0x00,0x40,
 0x8D,0x14,0x20,0x00,0xA1,0xC8,0xDA,0x12,
 0x81,0x7F,0xD9,0xF1,0xDB,0x40,0xA4,0xA6,0xAF
 };
 for(unsigned i=0;i<sizeof(init);i++)ESP_RETURN_ON_ERROR(command(init[i]),TAG,"init");
 return ESP_OK;
}
esp_err_t oled_show(const uint8_t fb[1024]){
 /* Modo horizontal: establecer columnas 0-127 y paginas 0-7. */
 const uint8_t set[]={0x21,0,127,0x22,0,7};
 for(unsigned i=0;i<sizeof(set);i++)ESP_RETURN_ON_ERROR(command(set[i]),TAG,"direccion");
 /* 16 bytes por transaccion para no crear buffer enorme en pila. */
 for(unsigned off=0;off<1024;off+=16){
   uint8_t payload[17];payload[0]=0x40;
   for(unsigned j=0;j<16;j++)payload[j+1]=fb[off+j];
   ESP_RETURN_ON_ERROR(i2c_master_transmit(dev,payload,sizeof(payload),1000),TAG,"datos");
 }
 return ESP_OK;
}
