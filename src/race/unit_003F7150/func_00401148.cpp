/* compiler: ee-gcc2.96-stl */
static inline float absf(float x) { float r; __asm__("abs.s %0, %1" : "=f"(r) : "f"(x)); return r; }
struct A { char p[0x364]; int n; };
struct B { char p[0x6c8]; float speed; };
struct Pair { float a,b; };
extern "C" float race__readFloatAt0x590(B *);
extern "C" float func_0035A540(B *,int);
extern "C" float func_00401048(B *) throw();
extern "C" void func_00406E28(void **,B *);
extern "C" float *func_00407208(void *,void *);
extern "C" void race__writeWordAt0x0_0040CD18(void **,void *);
extern "C" float func_0040D068(void **,B *);
extern "C" void race__writeFloatAt0x0Via0x0(void **,float);
extern "C" void race__writeFloatAt0x4Via0x0(void **,float);
extern "C" void race__writeFloatAt0x8Via0x0(void **,float);
extern "C" void race__writeFloatAt0xCVia0x0(void **,float);
extern "C" void race__writeFloatAt0x10Via0x0(void **,float);
extern "C" void race__writeFloatAt0x14Via0x0(void **,float);
extern "C" void race__writeFloatAt0x18Via0x0(void **,float);
extern "C" void race__writeFloatAt0x1CVia0x0(void **,float);
extern "C" void race__writeFloatAt0x20Via0x0(void **,float);
extern "C" void race__writeFloatAt0x24Via0x0(void **,float);
extern "C" void race__writeFloatAt0x28Via0x0(void **,float);
extern "C" void race__writeFloatAt0x2CVia0x0(void **,float);
extern "C" void race__writeFloatAt0x30Via0x0(void **,float);
extern "C" void race__writeFloatAt0x34Via0x0(void **,float);
extern "C" void race__writeFloatAt0x38Via0x0(void **,float);
extern "C" void race__writeFloatAt0x54Via0x0(void **,float);
extern "C" void race__writeFloatAt0x58Via0x0(void **,float);
extern "C" void race__writeFloatAt0x5CVia0x0(void **,float);
extern "C" void race__writeFloatAt0x60Via0x0(void **,float);
extern "C" void race__writeFloatAt0x64Via0x0(void **,float);
static inline float mx(float a,float b) { float r; __asm__("max.s %0,%2,%1" : "=f"(r), "+f"(b) : "f"(a)); return r; }
static inline float mn(float a,float b) { float r; __asm__("min.s %0,%2,%1" : "=f"(r), "+f"(b) : "f"(a)); return r; }
static inline void init(Pair *p,float x0,float y0,float x1,float y1) { p->a=(y1-y0)/(x1-x0); p->b=0x1.79435cp-1f; }
static inline float eval(Pair *p,float x) { return p->a*x+p->b; }
static inline float clamp(float *lo,float *hi,float x) { x=mx(x,*lo); return mn(x,*hi); }
extern "C" void func_00401148(A *self,B *obj,int arg) {
 Pair coeff;
 float lo,hi;
 void *handle;
 void *src=(char *)self+0x160;
 void *dst=(char *)self+0x260;
 self->n=arg;
 init(&coeff,1.0f,0.75f,20.0f,1.0f);
 float speed=obj->speed*60.0f*60.0f*0x1.0624dcp-10f;
 float a=func_0035A540(obj,2);
 float b=func_0035A540(obj,3);
 float c=race__readFloatAt0x590(obj);
 float d=func_00401048(obj);
 lo=0.75f;
 hi=1.0f;
 float f=clamp(&lo,&hi,eval(&coeff,speed))*d;
 float g=f*0x1.999998p-3f;
 void **h=&handle;
 race__writeWordAt0x0_0040CD18(h,src);
 race__writeFloatAt0xCVia0x0(h,b);
 race__writeFloatAt0x10Via0x0(h,c);
 race__writeFloatAt0x14Via0x0(h,0.0f);
 race__writeFloatAt0x20Via0x0(h,a);
 race__writeFloatAt0x18Via0x0(h,0.0f);
 race__writeFloatAt0x1CVia0x0(h,0.0f);
 if((absf(speed))<1.0f) race__writeFloatAt0x24Via0x0(h,1.0f);
 else race__writeFloatAt0x24Via0x0(h,0.0f);
 race__writeFloatAt0x0Via0x0(h,g);
 race__writeFloatAt0x4Via0x0(h,0.0f);
 race__writeFloatAt0x8Via0x0(h,f);
 race__writeFloatAt0x28Via0x0(h,0.0f);
 race__writeFloatAt0x2CVia0x0(h,0.0f);
 race__writeFloatAt0x30Via0x0(h,0.0f);
 func_00406E28(h,obj);
 race__writeFloatAt0x34Via0x0(h,0.0f);
 race__writeFloatAt0x38Via0x0(h,0.0f);
 race__writeFloatAt0x54Via0x0(h,__builtin_fabsf(func_0040D068(h,obj)));
 race__writeFloatAt0x58Via0x0(h,0.0f);
 race__writeFloatAt0x5CVia0x0(h,-4.0f);
 race__writeFloatAt0x60Via0x0(h,0.0f);
 race__writeFloatAt0x64Via0x0(h,0.0f);
 func_00407208(dst,src);
}
