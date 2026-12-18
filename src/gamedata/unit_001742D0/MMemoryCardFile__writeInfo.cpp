/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
struct Rep { s32 len, cap, ref, sel; };
struct Str { char *p; char pad[12]; };
struct Handle { s32 v; char pad[12]; };
struct Obj { void *p; char pad[12]; };
struct Vt { short delta,index; void *fn; };
struct Inner { char pad[0x4c]; Vt *tab; };
struct Outer { char pad[0x10]; Inner *in; };
struct Type { const char *name; };
struct Tex { u32 magic; Tex *self; u32 a,b; u16 c,w,d,e; void *gs,*img; u32 f,g,h,i; };
struct Image { u16 *data; u16 a; unsigned char b,c; u16 w,h; };
extern Rep D_00659FA8;
extern "C" void mMemoryCardFile__initHandleFromCast(void *,void *) throw();
extern "C" void mMemoryCardFileHandle__destroy(void *, int) throw();
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" s32 func_0057F260(const char *) throw();
extern "C" Type *typeInfo__Char();
extern "C" char *func_005C2560(Rep *);
extern "C" void *func_005C2630(Str *,u32,u32,const char *,u32);
static inline void init(Str *s) {
 Rep *r=&D_00659FA8; char *p;
 if(r->sel) p=func_005C2560(r); else { p=(char *)(r+1); r->ref=r->ref+1; }
 s->p=p;
}
static inline void release(Str *s) {
 Rep *q=(Rep *)(s->p-16);
 if(--q->ref==0) { s32 cap=q->cap+16; adhoc__deallocateAligned(q,cap,4,typeInfo__Char()->name); }
}
static inline void assign(s32 *dst,Handle *h) {
 if(dst!=&h->v) { s32 nv=h->v; if(nv) RefCounter__retain(nv); s32 ov=*dst; if(ov) RefCounter__release(ov); *dst=nv; }
}

struct Cb { void *vtbl; void *fn; char *p; int pad; };
extern char D_0065CDE0[],D_0065CE00[],D_00690D20[];
extern "C" void func_001742F0(void *);
extern "C" void mMemoryCardManager__initHandleFromCast(void *,void *);
extern "C" void mMemoryCardManagerHandle__destroy(void *,int);
extern "C" const char *GT4MC__getFileResultString(int);
extern "C" void MMemoryCardFile__writeInfo(s32 *arg0,void *arg1,int count,void *arg3) {
 Obj a; Obj b; Cb c; Handle r; Str s[2]; Str err;
 if(count>0) {
  mMemoryCardFile__initHandleFromCast(&a,arg1);
  Obj *pb=&b;
  mMemoryCardManager__initHandleFromCast(pb,arg3);
  Cb *pc=&c;
  void *fnp=(void *)func_001742F0;
  char *t=(char *)pb->p+0x10;
  pc->vtbl=D_0065CDE0; c.fn=fnp; c.p=t;
  Inner *in=((Outer *)a.p)->in;
  Vt *e=(Vt *)((char *)in->tab+0x30);
  int result=((int (*)(void *,void *,void *))e->fn)((char *)in+e->delta,*(void **)((char *)pb->p+0x1c),pc);
  Str *ps=s;
  const char *lit=GT4MC__getFileResultString(result);
  init(ps); func_005C2630(ps,0,-1,lit,func_0057F260(lit));
  Handle *ph=&r;
  hString__allocateHandle(ph,ps); assign(arg0,ph); hStringHandle__destroy(ph,2); release(ps);
  pc->vtbl=D_0065CE00;
  mMemoryCardManagerHandle__destroy(pb,2); mMemoryCardFileHandle__destroy(&a,2);
 } else {
  const char *lit=D_00690D20; Str *ps=&err;
  init(ps); func_005C2630(ps,0,-1,lit,func_0057F260(lit));
  Handle *ph=(Handle *)&a;
  hString__allocateHandle(ph,ps); assign(arg0,ph); hStringHandle__destroy(ph,2); release(ps);
 }
}
