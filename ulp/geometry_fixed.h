#ifndef GEOMETRY_FIXED_H
#define GEOMETRY_FIXED_H
#include "render_contract.h"
#include "math_ops.h"
extern const Vertex3D_Fixed CUBE_VERTICES[CUBE_VERTEX_COUNT];
extern const uint8_t CUBE_EDGES[CUBE_EDGE_COUNT][2];
/* Angulos en GRADOS Q16.16; devuelve posiciones en PIXELES enteros. */
void calcular_cubo(const Vertex3D_Fixed vertices[8],num_t angle_x,num_t angle_y,num_t angle_z, RenderResult *out);
#endif
