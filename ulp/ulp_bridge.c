#include <stdint.h>
#include "geometry_fixed.h"

volatile uint32_t rtc_req_seq = 0;
volatile uint32_t rtc_resp_seq = 0;
volatile uint32_t rtc_debug_step = 99;

volatile int32_t rtc_angle_x = 0;
volatile int32_t rtc_angle_y = 0;
volatile int32_t rtc_angle_z = 0;

volatile int32_t rtc_pts_x[CUBE_VERTEX_COUNT];
volatile int32_t rtc_pts_y[CUBE_VERTEX_COUNT];
volatile uint32_t rtc_pts_valid[CUBE_VERTEX_COUNT];

int main(void) {
    uint32_t last_seen = 0;
    RenderResult res;

    rtc_debug_step = 1; /* Entró a main() */

    while (1) {
        uint32_t req = rtc_req_seq;
        if (req != last_seen) {
            last_seen = req;
            rtc_debug_step = 2; /* Detectó la petición, va a entrar a calcular_cubo */

            calcular_cubo(CUBE_VERTICES, rtc_angle_x, rtc_angle_y, rtc_angle_z, &res);
        

            rtc_debug_step = 3; /* Salió de calcular_cubo */

            for (int i = 0; i < CUBE_VERTEX_COUNT; i++) {
                rtc_pts_x[i] = res.points[i].x;
                rtc_pts_y[i] = res.points[i].y;
                rtc_pts_valid[i] = res.points[i].valid;
            }

            rtc_resp_seq = req;
            rtc_debug_step = 4; /* Terminó todo */
        }
    }
}
