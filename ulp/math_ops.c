#include "math_ops.h"
#include <limits.h>
/*
 * UNICA IMPLEMENTACION DE LAS OPERACIONES Q16.16: src/ulp_math.S
 * Este archivo NO define add/sub/mult/divide con aritmetica C.
 * C solo hace de puente a las funciones RISC-V.
 */
#if !defined(__riscv) || (__riscv_xlen != 32)
#error "Este proyecto SOLO se compila para RV32IM, no para x86/Ubuntu nativo"
#endif

extern int32_t rv_add(int32_t a, int32_t b);
extern int32_t rv_sub(int32_t a, int32_t b);
extern int32_t rv_mul(int32_t a, int32_t b);
extern int32_t rv_div(int32_t a, int32_t b);

num_t add(num_t a, num_t b)    { return rv_add(a, b); }
num_t sub(num_t a, num_t b)    { return rv_sub(a, b); }
num_t mult(num_t a, num_t b)   { return rv_mul(a, b); }
num_t divide(num_t a, num_t b) { return rv_div(a, b); }

/* PI aproximado Q16.16 = 205887, PI/2 = 102944 */
#define FX_PI ((num_t)205887)
#define FX_TWO_PI ((num_t)411775)
#define FX_HALF_PI ((num_t)102944)
num_t deg_to_rad(num_t deg){return divide(mult(deg,FX_PI),FX_INT(180));}
/* Serie de Taylor por recurrencia: evita factoriales > rango Q16.16.
 * Sólo usa add/sub/mult/divide definidos arriba. */
static num_t reduce(num_t x){
 while(x>FX_PI) x=sub(x,FX_TWO_PI);
 while(x< -FX_PI) x=add(x,FX_TWO_PI);
 return x;
}
num_t approx_sin(num_t x){
 x=reduce(x);
 if(x>FX_HALF_PI) x=sub(FX_PI,x);
 else if(x< -FX_HALF_PI) x=sub(-FX_PI,x);
 num_t x2=mult(x,x), term=x, res=x;
 for(int n=1;n<=5;n++){
   term=divide(mult(term,x2), FX_INT((2*n)*(2*n+1)));
   res=(n&1)?sub(res,term):add(res,term);
 }
 return res;
}
num_t approx_cos(num_t x){
 x=reduce(x);
 int sign=1;
 if(x>FX_HALF_PI){x=sub(FX_PI,x);sign=-1;}
 else if(x< -FX_HALF_PI){x=sub(-FX_PI,x);sign=-1;}
 num_t x2=mult(x,x),term=FIXED_ONE,res=FIXED_ONE;
 for(int n=1;n<=5;n++){
   term=divide(mult(term,x2), FX_INT((2*n-1)*(2*n)));
   res=(n&1)?sub(res,term):add(res,term);
 }
 return sign<0?sub(0,res):res;
}
num_t approx_sin_deg(num_t deg){return approx_sin(deg_to_rad(deg));}
num_t approx_cos_deg(num_t deg){return approx_cos(deg_to_rad(deg));}
