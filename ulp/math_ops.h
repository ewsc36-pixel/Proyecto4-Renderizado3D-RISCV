#ifndef MATH_OPS_H
#define MATH_OPS_H
#include <stdint.h>
typedef int32_t num_t;
#define FIXED_SHIFT 16
#define FIXED_ONE INT32_C(65536)
#define FX_INT(x) ((num_t)((x) * FIXED_ONE))
/* Se espera que los valores quepan en int32_t; no se aceptan desbordamientos. */
num_t add(num_t a,num_t b);
num_t sub(num_t a,num_t b);
num_t mult(num_t a,num_t b);
num_t divide(num_t a,num_t b);
num_t deg_to_rad(num_t deg);
num_t approx_sin(num_t rad);
num_t approx_cos(num_t rad);
num_t approx_sin_deg(num_t deg);
num_t approx_cos_deg(num_t deg);
#endif
