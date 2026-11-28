#include "geometry_fixed.h"
/* Se mantienen las ocho coordenadas y doce aristas del model.c original. */
const Vertex3D_Fixed CUBE_VERTICES[8]={
 {-65536,-65536, 65536},{65536,-65536,65536},
 {65536,65536,65536},{-65536,65536,65536},
 {-65536,-65536,-65536},{65536,-65536,-65536},
 {65536,65536,-65536},{-65536,65536,-65536}
};
const uint8_t CUBE_EDGES[12][2]={
 {0,1},{1,2},{2,3},{3,0},{4,5},{5,6},{6,7},{7,4},{0,4},{1,5},{2,6},{3,7}
};
static Vertex3D_Fixed rotate_x(Vertex3D_Fixed v,num_t c,num_t s){
 return (Vertex3D_Fixed){v.x,sub(mult(v.y,c),mult(v.z,s)),add(mult(v.y,s),mult(v.z,c))};
}
static Vertex3D_Fixed rotate_y(Vertex3D_Fixed v,num_t c,num_t s){
 return (Vertex3D_Fixed){add(mult(v.x,c),mult(v.z,s)),v.y,sub(mult(v.z,c),mult(v.x,s))};
}
static Vertex3D_Fixed rotate_z(Vertex3D_Fixed v,num_t c,num_t s){
 return (Vertex3D_Fixed){sub(mult(v.x,c),mult(v.y,s)),add(mult(v.x,s),mult(v.y,c)),v.z};
}
void calcular_cubo(const Vertex3D_Fixed vertices[8],num_t ax,num_t ay,num_t az,RenderResult *out){
 num_t sx=approx_sin_deg(ax),cx=approx_cos_deg(ax);
 num_t sy=approx_sin_deg(ay),cy=approx_cos_deg(ay);
 num_t sz=approx_sin_deg(az),cz=approx_cos_deg(az);
 for(int i=0;i<8;i++){
   Vertex3D_Fixed v=rotate_x(vertices[i],cx,sx);
   v=rotate_y(v,cy,sy); v=rotate_z(v,cz,sz);
   num_t depth=add(v.z,FX_INT(5));
   if(depth<=FIXED_ONE/10){out->points[i]=(Point2D_Result){0,0,0};continue;}
   num_t xn=divide(v.x,depth),yn=divide(v.y,depth);
   num_t px=add(FX_INT(64),mult(xn,FX_INT(54)));
   num_t py=sub(FX_INT(32),mult(yn,FX_INT(54)));
   out->points[i]=(Point2D_Result){px/FIXED_ONE,py/FIXED_ONE,1};
 }
}
