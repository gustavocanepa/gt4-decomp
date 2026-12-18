/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Rep { int len,cap,ref,sel; };
struct Str { char *p; int pad[3]; };
struct Obj { int refs; char *vtbl; };
struct Handle { Obj *p; int pad[3]; };
struct E1 { short delta,index; int (*fn)(void *,const char *); };
struct E2 { short delta,index; int (*fn)(void *,const char *,char *,int); };
struct Type { const char *name; };
extern Rep D_00659FA8;
extern char D_00698F10[];
extern "C" void mStorageHandle__destroy(void *,int) throw();
extern "C" void mStorage__initHandleFromCast(void *,void *) throw();
extern "C" void hStringHandle__destroy(void *,int);
extern "C" void hString__initHandleFromCast(void *,void *);
extern "C" Str *adhoc__add0x10ToInput_00314920(void *);
extern "C" void hString__allocateHandle(void *,void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" char *malloc(int) throw();
extern "C" void free(void *) throw();
extern "C" int func_0057F260(const char *) throw();
extern "C" char *func_005C2560(Rep *);
extern "C" void *func_005C2630(Str *,int,int,const char *,int);
extern "C" Type *typeInfo__Char();
extern "C" void adhoc__deallocateAligned(void *,int,int,const char *);
static inline const char *c_str(Str *t) {
 int len = ((Rep *)t->p)[-1].len;
 if (len == 0) return D_00698F10;
 t->p[len] = 0;
 return t->p;
}
static inline void release(Str *s) {
 Rep *q = (Rep *)(s->p - 0x10);
 if (--q->ref == 0) {
  int cap = q->cap + 0x10;
  adhoc__deallocateAligned(q,cap,4,typeInfo__Char()->name);
 }
}
extern "C" void MStorage__read(Obj **dst,void *ctx,int n,void *args) {
 if (n > 0) {
  Handle h,src,out;
  Str s;
  Handle *psrc;
  int size;
  char *buf;
  mStorage__initHandleFromCast(&h,ctx);
  psrc = &src;
  hString__initHandleFromCast(psrc,args);
  {
   Obj *o = h.p;
   E1 *e = (E1 *)(o->vtbl + 0x1B0);
   void *self = (char *)o + e->delta;
   size = e->fn(self,c_str(adhoc__add0x10ToInput_00314920(psrc->p)));
  }
  buf = malloc(size);
  {
   Obj *o = h.p;
   E2 *e = (E2 *)(o->vtbl + 0x1C0);
   void *self = (char *)o + e->delta;
   if (e->fn(self,c_str(adhoc__add0x10ToInput_00314920(psrc->p)),buf,size) >= 0) {
    Str *ps;
    Rep *r = &D_00659FA8;
    char *d;
    ps = &s;
    if (r->sel) d = func_005C2560(r);
    else { d = (char *)(r + 1); r->ref++; }
    ps->p = d;
    func_005C2630(ps,0,-1,buf,func_0057F260(buf));
    Handle *ph = &out;
    hString__allocateHandle(ph,ps);
    if ((void *)dst != (void *)ph) {
     Obj *p = ph->p;
     if (p) RefCounter__retain(p);
     if (*dst) RefCounter__release(*dst);
     *dst = p;
    }
    hStringHandle__destroy(ph,2);
    release(ps);
   }
  }
  free(buf);
  hStringHandle__destroy(psrc,2);
  mStorageHandle__destroy(&h,2);
 }
}
