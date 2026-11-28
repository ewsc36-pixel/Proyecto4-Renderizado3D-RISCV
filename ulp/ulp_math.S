/* RV32IM (ESP32-S3 ULP RISC-V). a0,a1 entrada; a0 salida.
 * Q16.16. add/sub modulo 32 bits; mul = piso(producto/2^16).
 * div = trunc((a*2^16)/b), saturacion; div por cero -> 0.
 */
.section .text
.align 2
.globl rv_add
rv_add:
    add a0,a0,a1
    ret
.globl rv_sub
rv_sub:
    sub a0,a0,a1
    ret
.globl rv_mul
rv_mul:
    mul t0,a0,a1
    mulh t1,a0,a1
    srli t0,t0,16
    slli t1,t1,16
    or a0,t0,t1
    ret
.globl rv_div
rv_div:
    beqz a1,.Lzero
    /* signo de cociente */
    xor t6,a0,a1
    srli t6,t6,31
    /* |a| y |b| como uint32, aun para INT_MIN */
    srai t0,a0,31
    xor a0,a0,t0
    sub a0,a0,t0
    srai t0,a1,31
    xor a1,a1,t0
    sub a1,a1,t0
    /* Cociente entero y resto positivo */
    divu t0,a0,a1
    remu t1,a0,a1
    /* Si cociente entero excede 32768 => saturar */
    li t2,32768
    bgtu t0,t2,.Lsat
    slli t0,t0,16
    /* Calcular 16 bits fraccionarios usando resto de 33 bits. */
    li t3,16
.Lfrac:
    srli t4,t1,31
    slli t1,t1,1
    addi t3,t3,-1
    bnez t4,.Ltake
    bltu t1,a1,.Lskip
.Ltake:
    sub t1,t1,a1
    li t5,1
    sll t5,t5,t3
    or t0,t0,t5
.Lskip:
    bnez t3,.Lfrac
    /* Sobrefujo: 0x80000000 solo valido para negativo */
    li t2,0x7fffffff
    bltu t2,t0,.Llarge
    j .Lsign
.Llarge:
    li t2,0x80000000
    bne t0,t2,.Lsat
    beqz t6,.Lsat
.Lsign:
    beqz t6,.Ldone
    neg t0,t0
.Ldone:
    mv a0,t0
    ret
.Lsat:
    li a0,0x7fffffff
    beqz t6,.Lreturn
    li a0,0x80000000
.Lreturn:
    ret
.Lzero:
    li a0,0
    ret
