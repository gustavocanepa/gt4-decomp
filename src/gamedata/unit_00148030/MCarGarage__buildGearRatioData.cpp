/* compiler: ee-gcc2.96-no-strict-aliasing */
struct VEntry { short delta, index; int (*fn)(void *); };
struct Obj { int word; char *vt; };
struct Stack {
 int n; short pad4; unsigned short a[10]; unsigned short b[10]; char pad2e[2];
 float c[10]; float d[10]; void *h[4]; char data[0x600];
};
struct Out { int n; float v[512]; };
extern "C" void mCarGarageHandle__destroy(void *, int);
extern "C" void mCarGarage__initHandleFromCast(void *, void *);
extern "C" void *gamedata__readWordAt0x14_00147D80(void *);
extern "C" void mBlobHandle__destroy(void *, int);
extern "C" void mBlob__allocateHandle(void *, void *, int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void func_0034B8E8(void *, void *, int);
extern "C" void *race__passWordAt0x490AsSecondArg_00441248(void *);
extern "C" void func_004413C8(void *, void *);
extern "C" int func_004456C8(void *);
extern "C" void *func_00575DC8(int) throw();
extern "C" void MCarGarage__buildGearRatioData(void **dst, void *arg1, int count, Obj **arg3) {
 Stack sp;
 void **h=sp.h;
 mCarGarage__initHandleFromCast(h, arg1);
 void *obj=gamedata__readWordAt0x14_00147D80(h[0]);
 mCarGarageHandle__destroy(h,2);
 obj=race__passWordAt0x490AsSecondArg_00441248(obj);
 if (func_004456C8(obj)) {
  func_004413C8(obj, sp.data);
  if(count>0) { Obj *o=*arg3; VEntry *e=(VEntry *)(o->vt+0x58); sp.data[0x156]=e->fn((char *)o+e->delta); }
  func_0034B8E8(sp.data,&sp,0);
  Out *out=(Out *)func_00575DC8(0x804);
  float scale=100.0f; float max=1.0f;
 int initial=sp.n;
  if(initial>0) { unsigned short *p=sp.b; int n=initial; do {float x=*p++; if(max<x) max=x;} while(--n); }
  out->n=initial*2;
  if(initial>0) {
   int n=sp.n; unsigned short *b=sp.b; float *d=sp.d; unsigned short *a=sp.a; float *c=sp.c; char *v=(char *)out;
   do { float x=*a++; float y=*b++; float g=*c/scale; float f=*d; --n; ++d; ++c;
    *(float *)(v+4)=g; *(float *)(v+8)=x/max; *(float *)(v+12)=f/scale; *(float *)(v+16)=y/max; v+=16;
   } while(n);
  }
  mBlob__allocateHandle(h,out,1);
  if(dst!=h) { void *p=h[0]; if(p)RefCounter__retain(p); if(*dst)RefCounter__release(*dst); *dst=p; }
  mBlobHandle__destroy(h,2);
 }
}
