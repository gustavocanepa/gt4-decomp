/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Data { char pad[0x20]; int valid, value; };
struct Obj { char pad[0xA0]; Data d; };
struct Handle { Obj *p; char pad[12]; };
struct Tmp { void *p; char pad[12]; };
struct VEntry { short delta,index; int (*fn)(void *); };
struct VObj { int data; VEntry *vtbl; };
extern "C" int mTextFace__initHandleFromCast(Handle *,void *) throw();
extern "C" void mTextFaceHandle__destroy(Handle *,int) throw();
extern "C" void HInt__dtor(Tmp *,int);
extern "C" void adhoc__boxInt(Tmp *,int);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
static inline void assign(Tmp *dst,Tmp *src) {
 if (dst != src) {
  void *p = src->p;
  if (p) RefCounter__retain(p);
  if (dst->p) RefCounter__release(dst->p);
  dst->p = p;
 }
}
static inline int vcall(VObj *o) {
 VEntry *e = &o->vtbl[11];
 return e->fn((char *)o+e->delta);
}
extern "C" void MTextFace__get_align(Tmp *dst,void *arg1,int n,VObj **reader) {
 Handle h;
 Tmp t;
 if (n == 0) {
  mTextFace__initHandleFromCast(&h,arg1);
  Data *d = &h.p->d;
  if (d->valid != 0) {
   adhoc__boxInt(&t,d->value);
   assign(dst,&t);
   HInt__dtor(&t,2);
  } else {
   adhoc__boxInt(&t,-1);
   assign(dst,&t);
   HInt__dtor(&t,2);
  }
  mTextFaceHandle__destroy(&h,2);
 } else if (n == 1) {
  mTextFace__initHandleFromCast(&h,arg1);
  int value = vcall(*reader);
  if (value >= 0) {
   h.p->d.valid = n;
   h.p->d.value = value;
  } else {
   h.p->d.valid = 0;
  }
  mTextFaceHandle__destroy(&h,2);
 }
}
