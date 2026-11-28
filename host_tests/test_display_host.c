#include "renderer_display.h"
#include "test_display.h"
#include <stdio.h>
int main(void){
 mostrar_cubo(&STATIC_CUBE);
 FILE *f=fopen("cubo_prueba.pbm","wb");if(!f)return 2;
 /* PBM P4, bits MSB first, filas consecutivas */
 fprintf(f,"P4\n128 64\n");
 int n=0;
 for(int y=0;y<64;y++)for(int byte=0;byte<16;byte++){
  unsigned char v=0;
  for(int j=0;j<8;j++){
   int x=byte*8+j;
   if(oled_buffer[x+(y/8)*128]&(1u<<(y%8)))v|=(1u<<(7-j));
  }
  fputc(v,f);n+=(v!=0);
 }
 fclose(f);
 printf("cubo_prueba.pbm creado; bytes no vacios=%d\n",n);
 if(n<10)return 1;
 puts("PRUEBA HOST SUPERADA");return 0;
}
