/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Rep { int len, cap, ref, sel; };
struct Str { char *p; char pad[12]; };
union U { Str s; void *h[4]; };
struct Heap { const char *name; };
struct VEntry { short delta, index; void (*fn)(void *,void *); };
struct Obj { int word; char *vt; };
extern Rep D_00659FA8;
extern char D_00699620[], D_00699628[];
extern "C" Heap *typeInfo__Char();
extern "C" void adhoc__deallocateAligned(void *,int,int,const char *);
extern "C" char *func_005C2560(Rep *);
extern "C" int func_0057F260(const char *) throw();
extern "C" int func_005C2630(void *,unsigned int,unsigned int,const char *,unsigned int);
extern "C" void hString__allocateHandle(void *,void *);
extern "C" void hStringHandle__destroy(void *,int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
static inline Rep *rep(Str *s) { return (Rep *)s->p - 1; }
static inline char *data(Rep *r) { return (char *)(r+1); }
static inline int length(Str *s) { return rep(s)->len; }
static inline void terminate(Str *s) { data(rep(s))[length(s)] = 0; }
static inline const char *c_str(Str *s) {
    if (length(s)==0) return D_00699620;
    terminate(s);
    return data(rep(s));
}
static inline void release(Str *s) {
    Rep *r=rep(s);
    if (--r->ref == 0) {
        int size = r->cap+16;
        adhoc__deallocateAligned(r,size,4,typeInfo__Char()->name);
    }
}
static inline void empty(Str *s) {
 Rep *r=&D_00659FA8; char *p;
 if(r->sel) p=func_005C2560(r);
 else { r->ref=r->ref+1; p=(char *)(r+1); }
 s->p=p;
}
static inline void vcall(void *ret,Obj *o) {
 VEntry *e=(VEntry *)(o->vt+0x18); e->fn(ret,(char *)o+e->delta);
}
extern char D_00699648[];
extern "C" void mRootWindow__initHandleFromCast(void *,void *);
extern "C" void mRootWindowHandle__destroy(void *,int);
extern "C" void mWidget__initHandleFromCast(void *,void *);
extern "C" void mWidgetHandle__destroy(void *,int);
extern "C" char *func_0025C110(void *);
extern "C" void *hModule__getName(void *);
extern "C" const char *func_00229D40(void *,void *,void *);
extern "C" const char *func_00486028(void *,const char *,const char *);
extern "C" void func_005DB110(const char *,const char *,int,const char *);
static inline void assign(void **dst,void **src) {
 if(dst!=src) { void *v=*src; if(v)RefCounter__retain(v); if(*dst)RefCounter__release(*dst); *dst=v; }
}
extern "C" void MUpdateContext__translate(void **dst,int unused,int count,Obj **args) {
 struct Work { U u; Str a,b; char reserved[16]; Str d; char reserved2[16]; Str f; } w;
 if(count==2) {
  mRootWindow__initHandleFromCast(&w.u,args);
  Obj **key=args+1;
  char *context=func_0025C110(w.u.h[0]);
  void *name=hModule__getName(w.u.h[0]);
  vcall(&w.a,*key);
  const char *value=func_00229D40(context,name,&w.a); release(&w.a);
  if(value) {
   empty(&w.b); func_005C2630(&w.b,0,-1,value,func_0057F260(value));
   hString__allocateHandle(&w.a,&w.b); assign(dst,(void **)&w.a); hStringHandle__destroy(&w.a,2); release(&w.b);
  } else {
   vcall(&w.a,*key); func_005DB110(D_00699628,D_00699648,0xA7,c_str(&w.a)); release(&w.a); assign(dst,(void **)key);
  }
  mRootWindowHandle__destroy(&w.u,2);
 } else if(count>=3) {
  mWidget__initHandleFromCast(&w.u,args); char *context=func_0025C110(w.u.h[0]); mWidgetHandle__destroy(&w.u,2); char *dict = context + 0xB0;
  vcall(&w.u,args[1]); const char *key=c_str(&w.u.s);
  Obj **fallback=args+2;
  vcall(&w.d,*fallback); const char *value=func_00486028(dict,key,c_str(&w.d)); release(&w.d); release(&w.u.s);
  if(value) {
   empty(&w.f); func_005C2630(&w.f,0,-1,value,func_0057F260(value));
   hString__allocateHandle(&w.u,&w.f); assign(dst,w.u.h); hStringHandle__destroy(&w.u,2); release(&w.f);
  } else {
   vcall(&w.u,*fallback); func_005DB110(D_00699628,D_00699648,0xB5,c_str(&w.u.s)); release(&w.u.s); assign(dst,(void **)fallback);
  }
 }
}
