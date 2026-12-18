/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int u32;
typedef int s32;
struct Rep { u32 len, res, ref, selfish; };
struct Str { char *dat; char pad[12]; };
struct Heap { const char *name; };
struct Cb { void **vtbl; void *p; char pad[8]; };
extern Rep D_00659FA8;
extern char D_0068FEE8[], D_0068FEF8[];
extern void *MstringReader__vtable[];
extern "C" char *func_005C2560(Rep *r);
extern "C" u32 func_0057F260(const char *s) throw();
extern "C" Heap *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, u32 n, u32 align, const char *name);
extern "C" Str *func_005C2630(Str *, u32, u32, const char *, u32);
extern "C" s32 mSlideShowFace__virtual_61(char *, void *);
extern "C" s32 func_0020FD38(void *, Str *, Cb *);
extern "C" void MReaderBase__dtor(Cb *, s32);
extern "C" void func_0020FE28(Str *, void *, Str *);
extern "C" void func_0015A220(char *, Str *, s32);
static inline char *grab(Rep *r) {
 if (r->selfish) return func_005C2560(r);
 ++r->ref; return (char *)(r+1);
}
static inline Str &assign(Str *s, const char *p, u32 n) {return *func_005C2630(s,0,(u32)-1,p,n);}
static inline void construct(Str *s) {s->dat=grab(&D_00659FA8);}
static inline void construct(Str *s,const char *p) {s->dat=grab(&D_00659FA8); assign(s,p,func_0057F260(p));}
static inline Rep *rep(Str *s) {return (Rep *)s->dat-1;}
static inline void deallocate(void *p,u32 n) {adhoc__deallocateAligned(p,n,4,typeInfo__Char()->name);}
static inline void rep_delete(void *p) {deallocate(p,sizeof(Rep)+((Rep *)p)->res);}
static inline void release(Rep *r) {if (--r->ref==0) rep_delete(r);}
static inline void destroy(Str *s) {release(rep(s));}
extern "C" s32 MstringReader__structor_0(char *self,void *reader) {
 if (mSlideShowFace__virtual_61(self,reader)) return 1;
 struct Locals { Str value; Str name; Cb cb0; Str result0; Cb cb1; Str result1; } u;
 construct(&u.value);
 {
  construct(&u.name,D_0068FEE8);
  Cb *cb=&u.cb0;
  cb->vtbl=MstringReader__vtable; cb->p=&u.value;
  s32 r=func_0020FD38(reader,&u.name,cb);
  cb->vtbl=MstringReader__vtable; MReaderBase__dtor(cb,0); destroy(&u.name);
  if (r) {func_0020FE28(&u.result0,reader,&u.value);func_0015A220(self,&u.result0,0);destroy(&u.result0);destroy(&u.value);return 1;}
 }
 {
  construct(&u.name,D_0068FEF8);
  Cb *cb=&u.cb1;
  cb->vtbl=MstringReader__vtable; cb->p=&u.value;
  s32 r=func_0020FD38(reader,&u.name,cb);
  cb->vtbl=MstringReader__vtable; MReaderBase__dtor(cb,0); destroy(&u.name);
  if (r) {func_0020FE28(&u.result1,reader,&u.value);func_0015A220(self,&u.result1,1);destroy(&u.result1);destroy(&u.value);return 1;}
 }
 destroy(&u.value);return 0;
}
