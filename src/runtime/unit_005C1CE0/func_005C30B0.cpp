/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
struct Rep { int len,cap,ref,sel; };
struct Str { char *p; char pad[12]; Str() {} Str(const Str&); };
struct Obj { char pad[4]; };
typedef Str (Obj::*PM)();
struct Handle { Obj *p; char pad[12]; };
struct TI { const char *name; };
extern "C" void mLoggerControlHandle__destroy(void *,int);
extern "C" void mLoggerControl__initHandleFromCast(void *,void *);
extern "C" void hStringHandle__destroy(void *,int);
extern "C" void hString__allocateHandle(void *,void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" TI *typeInfo__Char() throw();
extern "C" void adhoc__deallocateAligned(void *,int,int,const char *);
static inline Obj *hget(Handle *h) { return h->p; }
static inline void release(Str *s) {
 Rep *q=(Rep *)(s->p-16);
 if (--q->ref == 0) {
  int size=q->cap+16;
  adhoc__deallocateAligned(q,size,4,typeInfo__Char()->name);
 }
}
inline void *operator new(unsigned int,void *p) throw() { return p; }
extern "C" void func_005C30B0(void **arg0,void *arg1,int arg2,int arg3,PM pmf) {
 Handle h;
 Str s;
 Handle o;
 Handle *po=&o;
 Str *ps=&s;
 mLoggerControl__initHandleFromCast(po,arg1);
 new (ps) Str((hget(po)->*pmf)());
 Handle *ph=&h;
 hString__allocateHandle(ph,ps);
 if ((void *)arg0 != (void *)ph) {
  void *v=ph->p;
  if(v) RefCounter__retain(v);
  if(*arg0) RefCounter__release(*arg0);
  *arg0=v;
 }
 hStringHandle__destroy(ph,2);
 release(ps);
 mLoggerControlHandle__destroy(po,2);
}
