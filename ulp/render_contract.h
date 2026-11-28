#ifndef RENDER_CONTRACT_H
#define RENDER_CONTRACT_H
#include <stdint.h>
#define CUBE_VERTEX_COUNT 8
#define CUBE_EDGE_COUNT 12
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
/* x/y son coordenadas ENTERAS de pantalla, NO Q16.16. */
typedef struct { int32_t x, y; uint32_t valid; } Point2D_Result;
typedef struct { Point2D_Result points[CUBE_VERTEX_COUNT]; } RenderResult;
typedef struct { int32_t x,y,z; } Vertex3D_Fixed; /* Q16.16 */
#endif
