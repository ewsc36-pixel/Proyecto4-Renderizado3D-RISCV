#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_check.h"
#include "esp_log.h"
#include "ulp_riscv.h"
#include "ulp_bridge.h"
#include "oled_ssd1306.h"
#include "renderer_display.h"

extern const uint8_t ulp_bridge_bin_start[] asm("_binary_ulp_bridge_bin_start");
extern const uint8_t ulp_bridge_bin_end[]   asm("_binary_ulp_bridge_bin_end");

static const char *TAG = "PROYECTO4";
static const char *BRIDGE_TAG = "RTC_BRIDGE";

static esp_err_t iniciar_ulp_bridge(void) {
    size_t bin_size = (size_t)(ulp_bridge_bin_end - ulp_bridge_bin_start);
    esp_err_t err = ulp_riscv_load_binary(ulp_bridge_bin_start, bin_size);
    if (err != ESP_OK) {
        ESP_LOGE(BRIDGE_TAG, "Error cargando binario ULP: %s", esp_err_to_name(err));
        return err;
    }

    ulp_set_wakeup_period(0, 20000);
    ulp_riscv_reset();

    err = ulp_riscv_run();
    if (err != ESP_OK) {
        ESP_LOGE(BRIDGE_TAG, "Error arrancando ULP RISC-V: %s", esp_err_to_name(err));
        return err;
    }

    ESP_LOGI(BRIDGE_TAG, "ULP RISC-V cargado (%u bytes) y en ejecucion", (unsigned)bin_size);
    return ESP_OK;
}

void app_main(void) {
    ESP_LOGI(TAG, "Arrancando pantalla OLED");
    ESP_ERROR_CHECK(oled_init());

    if (iniciar_ulp_bridge() != ESP_OK) {
        ESP_LOGE(TAG, "No se pudo iniciar el ULP");
        return;
    }

    vTaskDelay(pdMS_TO_TICKS(50));

    int32_t ax = 0, ay = 0, az = 0;
    const int32_t FULL_TURN = 360 * 65536;
    uint32_t seq = 0;

    int32_t *px = (int32_t *)&ulp_rtc_pts_x;
    int32_t *py = (int32_t *)&ulp_rtc_pts_y;
    uint32_t *pv = (uint32_t *)&ulp_rtc_pts_valid;

    RenderResult frame;

    while (1) {
        /* Avanza los ángulos en Q16.16 */
        ax = (ax + 2 * 65536) % FULL_TURN;
        ay = (ay + 3 * 65536) % FULL_TURN;
        az = (az + 1 * 65536) % FULL_TURN;

        ulp_rtc_angle_x = ax;
        ulp_rtc_angle_y = ay;
        ulp_rtc_angle_z = az;

        seq++;
        ulp_rtc_req_seq = seq;

        int timeout = 50;
        while (ulp_rtc_resp_seq != seq && timeout > 0) {
            vTaskDelay(1);
            timeout--;
        }

        if (ulp_rtc_resp_seq == seq) {
            for (int i = 0; i < 8; i++) {
                frame.points[i].x = px[i];
                frame.points[i].y = py[i];
                frame.points[i].valid = pv[i];
            }

            mostrar_cubo(&frame);
            ESP_ERROR_CHECK(oled_show(oled_buffer));
        } else {
            ESP_LOGW(BRIDGE_TAG, "Timeout en frame %lu", (unsigned long)seq);
        }

        vTaskDelay(pdMS_TO_TICKS(33));
    }
}
