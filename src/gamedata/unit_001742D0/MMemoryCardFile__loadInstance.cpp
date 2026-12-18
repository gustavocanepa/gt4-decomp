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
struct Rec { Vt *tab; };
extern Rep D_00659FA8;
extern "C" void func_00174148(void *,void *) throw();
extern "C" void func_001740F0(void *, int) throw();
extern "C" void func_00312318(void *, int);
extern "C" void func_00314B20(void *, void *);
extern "C" void func_00326798(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" s32 func_0057F260(const char *) throw();
extern "C" Type *func_005C11A8();
extern "C" char *func_005C2560(Rep *);
extern "C" void *func_005C2630(Str *,u32,u32,const char *,u32);
static inline void init(Str *s) {
 Rep *r=&D_00659FA8; char *p;
 if(r->sel) p=func_005C2560(r); else { p=(char *)(r+1); r->ref=r->ref+1; }
 s->p=p;
}
static inline void release(Str *s) {
 Rep *q=(Rep *)(s->p-16);
 if(--q->ref==0) { s32 cap=q->cap+16; func_00326798(q,cap,4,func_005C11A8()->name); }
}
static inline void assign(s32 *dst,Handle *h) {
 if(dst!=&h->v) { s32 nv=h->v; if(nv) RefCounter__retain(nv); s32 ov=*dst; if(ov) RefCounter__release(ov); *dst=nv; }
}

struct Cb { void *vtbl; void *fn; char *p; int pad; };
extern char D_0065CDE0[],D_0065CE00[];
extern char D_005D1680[],D_005D1260[];
extern "C" void func_001742F0(void *);
extern "C" void func_001792D8(void *,void *);
extern "C" void func_00179280(void *,int);
extern "C" Inner *__dynamic_cast_2(void *, const char *, int, void *, const char *, Inner *);
extern "C" int func_002EFC48(void *, int);
extern "C" s32 *HArray__operator_index(void *, int);
extern "C" void func_002ED5C0(void *, int);
extern "C" Rec *exception__structor_0(u32);
extern "C" int func_0043A528(Rec *);
extern "C" int func_001CDE38(Inner *, void *, void *, Cb *, Rec *);
extern "C" void func_0015F718(void *, Rec *, int);
extern "C" void func_0015F388(void *, int);

extern char D_00690D28[],D_00690D30[],D_00690D40[],D_00690D50[],D_00690D68[];
extern "C" void MMemoryCardFile__loadInstance(s32 *arg0,void *arg1,int count,void *arg3) {
 Obj a; Obj b; Cb c; Handle arr; Handle r1; Str s1; Handle r2; Str s2; Str s3;
 if(count>0) {
  func_00174148(&a,arg1);
  Obj *pb=&b;
  func_001792D8(pb,arg3);
  arg3=0;
  Cb *pc=&c;
  void *fnp=(void *)func_001742F0;
  char *t=(char *)pb->p+0x10;
  pc->vtbl=D_0065CE00; pc->vtbl=D_0065CDE0; c.fn=fnp; c.p=t;
  Inner *in=((Outer *)a.p)->in;
  arg3=in?(void*)__dynamic_cast_2(in->tab->fn,D_005D1680,0,(char *)in+in->tab->delta,D_005D1260,in):(void*)0;
  Inner *gd=(Inner *)arg3;
  if(gd==0) {
   Handle *pa=&arr;
   func_002EFC48(pa,2);
   s32 *slot=HArray__operator_index(pa,0);
   const char *lit=D_00690D50;
   Str *ps=&s1;
   init(ps); func_005C2630(ps,0,-1,lit,func_0057F260(lit));
   Handle *ph=&r1;
   func_00314B20(ph,ps); assign(slot,ph); func_00312318(ph,2); release(ps);
   func_002ED5C0(pa,2);
   pc->vtbl=D_0065CE00;
   func_00179280(pb,2); func_001740F0(&a,2);
   return;
  } else {
   int ok=0;
   const char *msg=0;
   Rec *obj=exception__structor_0(0x3B088);
   func_0043A528(obj);
   int result=func_001CDE38(gd,*(void **)((char *)pb->p+0x1c),*(void **)((char *)pb->p+0x28),pc,obj);
   Handle *pa=&arr;
   func_002EFC48(pa,2);
   switch(result) {
    case 0: ok=1; msg=D_00690D28; break;
    case 1: msg=D_00690D30; break;
    case 2: msg=D_00690D40; break;
    default: ok=0; break;
   }
   s32 *slot=HArray__operator_index(pa,0);
   Str *ps=&s2;
   init(ps); func_005C2630(ps,0,-1,msg,func_0057F260(msg));
   Handle *ph=&r2;
   func_00314B20(ph,ps); assign(slot,ph); func_00312318(ph,2); release(ps);
   if(ok) {
    slot=HArray__operator_index(pa,1);
    func_0015F718(ph,obj,1);
    assign(slot,ph);
    func_0015F388(ph,2);
   } else {
    if(obj) { Vt *e=(Vt *)((char *)obj->tab+8); ((void (*)(void *,int))e->fn)((char *)obj+e->delta,3); }
   }
   assign(arg0,pa);
   func_002ED5C0(pa,2);
  }
  pc->vtbl=D_0065CE00;
  func_00179280(pb,2); func_001740F0(&a,2);
 } else {
  func_002EFC48(&a,2);
  s32 *slot=HArray__operator_index(&a,0);
  const char *lit=D_00690D68;
  Str *ps=&s3;
  init(ps); func_005C2630(ps,0,-1,lit,func_0057F260(lit));
  Handle *ph=(Handle *)&b;
  func_00314B20(ph,ps); assign(slot,ph); func_00312318(ph,2); release(ps);
  assign(arg0,(Handle *)&a);
  func_002ED5C0(&a,2);
 }
}
