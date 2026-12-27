/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "text_state.h"
extern int D_00624988;
extern "C" bool func_00490660(TextState *,float);
extern "C" void func_00490760(TextState *);
extern "C" void func_00491F98();
extern "C" void func_004923F8(WideImage *,float,float,float,float);
extern "C" int func_004924C0(int code, DrawWide draw, TextState *s) {
 float x,y,right,bottom;
 Font *g=s->font;
 int bold=s->previous!=0;
 float ox=(float)(g->wide_offset_x+bold);
 float oy=(float)g->wide_offset_y;
 float w=(float)g->wide_width;
 float sx=s->scale_x;
 float bx=s->x;
 float sy=s->scale_y;
 x=bx+ox*sx;
 y=s->y+oy*sy;
 right=x+w*sx;
 bottom=y+((float)g->wide_height)*sy;
 WideImage *image=s->image;
 if(draw && image && x+s->left<s->clip_width && right+s->left>0.0f && y+s->top<s->clip_height && bottom+s->top>0.0f) {
  float shadow=s->shadow;
  if(shadow>0.0f) {
   int old=D_00624988;
   D_00624988=s->shadow_color;
   func_00491F98();
   draw(image,code,x+shadow,y+shadow,right+shadow,bottom+shadow);
   D_00624988=old;
   func_00491F98();
   func_004923F8(image,x,y,right,bottom);
  } else draw(image,code,x,y,right,bottom);
 }
 if(!func_00490660(s,(float)g->size*sx) && s->wrap) {
  int c=s->next_code;
  if(code!=0xff63 && (unsigned)(c-0x3001)>=2 && c!=0x300c && c!=0x3083 && c!=0x3085 && c!=0x3087 && c!=0x3063 && c!=0xff0c && c!=0xff0d && c!=0x2e && c!=0x2c && c!=0x27) func_00490760(s);
 }
 s->previous=0;
 return 0;
}
