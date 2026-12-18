/* compiler: ee-gcc2.96-no-strict-aliasing */
/**
 * Component logic and event handler implementation for mInputNumberFace.
 * Handles state transitions and low-level widget updates.
 */

typedef int s32;

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

struct Obj;

struct VObj {
    char pad0[4];
    char *vtbl;
};

struct VEntryCall {
    short delta;
    short index;
    void (*fn)(void *, s32 *, s32, void *);
};

extern Rep D_00659FA8;

extern "C" void *RefHandle__initEmpty_002FA120(void *arg0);
extern "C" void hFunctionObjectHandle__destroy(void *arg0, int arg1);
extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s) throw();
extern "C" void func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" s32 HSymID__GetID(Str *s);
extern "C" void func_003069F8(Obj *obj, void *h, s32 *val);
extern "C" void RefHandle__initEmpty_0030BB18(void *h);
extern "C" void RefHandle__destroy_00309378(void *h, int flags);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

struct Value {
    s32 p;
    Value() { RefHandle__initEmpty_0030BB18(this); }
};

struct MethodHandle {
    s32 p;
    s32 pad[3];
    MethodHandle() { RefHandle__initEmpty_002FA120(this); }
    ~MethodHandle() { hFunctionObjectHandle__destroy(this, 2); }
};

static inline void vcall20(VObj *o, s32 *ret, s32 n, void *args) {
    VEntryCall *e = (VEntryCall *)(o->vtbl + 0xA8);
    e->fn((char *)o + e->delta, ret, n, args);
}


extern "C" void mWidget__setActive(Obj *,s32);
extern "C" void func_002117A0(s32 *);
extern "C" s32 ui__readWordAt0x20_00213158(s32);
extern "C" s32 ui__readWordIndexedAt0xBCStride4(s32,s32);
extern "C" void mManagerHandle__destroy(s32 *,s32);
extern "C" s32 mRenderContextHandle__initRetained(s32 *,s32 *);
extern "C" void mRenderContextHandle__destroy(s32 *,s32) throw();
extern "C" void adhoc__boxInt(s32 *,s32);
extern "C" void HInt__dtor(s32 *,s32);
static inline void copy(Value *dst,s32 *p0) {
 if(dst!=(Value *)p0){s32 n=*p0;if(n)RefCounter__retain(n);s32 o=dst->p;if(o)RefCounter__release(o);dst->p=n;}
}
extern "C" void func_002A4768(Obj *self,s32 active) {
 mWidget__setActive(self,active);
 MethodHandle h;
 s32 ret[4];
 Str s;
 s32 *pv=ret;
 {
  Str *ps=&s;const char *src="onModeToggled";Rep *r=&D_00659FA8;char *d;
  if(r->sel)d=func_005C2560(r);else {d=(char *)(r+1);r->ref++;}
  ps->p=d;
  func_005C2630(ps,0,-1,src,func_0057F260(src));
  *pv=HSymID__GetID(ps);
  func_003069F8(self,&h,pv);
  Rep *q=(Rep *)(ps->p-16);
  if(--q->ref==0){s32 cap=q->cap+16;adhoc__deallocateAligned(q,cap,4,typeInfo__Char()->name);}
 }
 if(h.p){
  RefHandle__initEmpty_0030BB18(pv);
  Value args[2];
  s32 tmp[4];
  s32 val;
  s32 *p0=tmp;
  func_002117A0(p0);
  s32 v=ui__readWordIndexedAt0xBCStride4(ui__readWordAt0x20_00213158(*p0),0);
  mManagerHandle__destroy(p0,2);
  val=v;mRenderContextHandle__initRetained(p0,&val);
  copy(args,p0);mRenderContextHandle__destroy(p0,2);
  Value *dst=args+1;
  adhoc__boxInt(p0,active!=0);
  copy(dst,p0);HInt__dtor(p0,2);
  vcall20((VObj *)h.p,pv,2,args);
  Value *q=args+2;
  while(args!=q){--q;RefHandle__destroy_00309378(q,2);}
  RefHandle__destroy_00309378(pv,2);
 }
}
