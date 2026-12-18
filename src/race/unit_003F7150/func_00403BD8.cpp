/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" {
void race__writeWordAt0x0_00385470(int *,int);
float race__readFloatAt0x1C(void *);
float race__readFloatAt0x48(void *);
float race__readFloatAt0x40_003857D8(void *);
float race__readFloatAt0x4C(void *);
float race__readFloatAt0x44(void *);
float race__readFloatAt0x50(void *);
float race__readFloatAt0x54(void *);
float race__readFloatAt0xE0(void *);
float *race__readWordAt0x0Plus0x1C_00385B48(int *);
float *race__readWordAt0x0Plus0x48_00385BD8(int *);
float *race__readWordAt0x0Plus0x40_00385BF8(int *);
float *race__readWordAt0x0Plus0x4C_00385BE8(int *);
float *race__readWordAt0x0Plus0x44_00385C08(int *);
float *race__readWordAt0x0Plus0x50_00385C18(int *);
float *race__readWordAt0x0Plus0x54_00385C28(int *);
float *race__readWordAt0x0Plus0xE0_00385E58(int *);
int func_00422A20(float);
}
static inline float maxf(float x,float y) { float r; asm("max.s %0,%1,%2":"=f"(r):"f"(x),"f"(y)); return r; }
static inline float minf(float x,float y) { float r; asm("min.s %0,%1,%2":"=f"(r):"f"(x),"f"(y)); return r; }
static inline float clamp(float x) {return minf(maxf(x,0.0f),1.0f);}
static inline float clampref(float v) { float r; asm("max.s %0,%1,%2":"=f"(r):"f"(v),"f"(0.0f):"memory"); asm("min.s %0,%1,%2":"=f"(r):"f"(r),"f"(1.0f)); return r; }
extern "C" void func_00403BD8(char *self,int arg,float t) {
 struct { int h; float x; } sp;
 char *a=self+0x160;
 race__writeWordAt0x0_00385470(&sp.h,arg);
 char *b=self+0x260;
 float x=clamp(race__readFloatAt0x1C(a));
 float y=clamp(race__readFloatAt0x1C(b));
 if(y-x>0.8f) {
  y=y*t+(x+1.0f)*(1.0f-t);
  y=y-(float)func_00422A20(y);
  *race__readWordAt0x0Plus0x1C_00385B48(&sp.h)=y;
 }
 float v=race__readFloatAt0x48(a);
 if(v==race__readFloatAt0x40_003857D8(a)) {
  v=race__readFloatAt0x48(b);
  if(v!=race__readFloatAt0x40_003857D8(b)) {
   float *p=race__readWordAt0x0Plus0x48_00385BD8(&sp.h); *p=race__readFloatAt0x48(b);
   p=race__readWordAt0x0Plus0x40_00385BF8(&sp.h); *p=race__readFloatAt0x40_003857D8(a);
   clamp(race__readFloatAt0x50(a));
   sp.x=clamp(race__readFloatAt0x50(b))*t+(1.0f-t);
   sp.x=clampref(sp.x);
   *race__readWordAt0x0Plus0x50_00385C18(&sp.h)=sp.x;
  }
 }
 v=race__readFloatAt0x4C(a);
 if(v==race__readFloatAt0x44(a)) {
  v=race__readFloatAt0x4C(b);
  if(v!=race__readFloatAt0x44(b)) {
   float *p=race__readWordAt0x0Plus0x4C_00385BE8(&sp.h); *p=race__readFloatAt0x4C(b);
   p=race__readWordAt0x0Plus0x44_00385C08(&sp.h); *p=race__readFloatAt0x44(a);
   clamp(race__readFloatAt0x54(a));
   sp.x=clamp(race__readFloatAt0x54(b))*t+(1.0f-t);
   sp.x=clampref(sp.x);
   *race__readWordAt0x0Plus0x54_00385C28(&sp.h)=sp.x;
  }
 }
 float z=race__readFloatAt0xE0(b);
 float w=race__readFloatAt0xE0(a);
 int iz=(int)z;
 if(z-w>0.5f || w-z>0.5f) {
  float iw=(float)(int)w;
  z=z*t+((float)iz+(w-iw))*(1.0f-t);
  int n=(int)z;
  if(n==iz) *race__readWordAt0x0Plus0xE0_00385E58(&sp.h)=z;
  else *race__readWordAt0x0Plus0xE0_00385E58(&sp.h)=iw+(z-(float)n);
 }
}
