/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int u32;
struct Heap { const char *name; };
extern "C" Heap *typeInfo__Char();
extern "C" void adhoc__deallocateAligned(void *, int, int, const char *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void hString__initHandleFromCast(void *, void *) throw();
extern "C" void hStringHandle__destroy(void *, int) throw();
extern "C" void hString__allocateHandle(void *, void *);
struct Rep { u32 len, cap, ref, selfish;
 static void operator delete(void *p,u32 n) { adhoc__deallocateAligned(p,n,4,typeInfo__Char()->name); }
 void release() { if(--ref==0) operator delete(this,sizeof(Rep)+cap); }
};
struct Str { char *p; char pad[12]; };
struct H { void *p; char pad[12]; };
extern Rep D_00659FA8;
extern "C" char *func_005C2560(Rep *);
extern "C" Str *func_005CE388(Str *, u32, u32, const Str *, u32, u32);
struct Entry { short delta, idx; void *fn; };

/* Layout backed by include/gt4/hObject.h and config/class_layout.json:
 *   HObjectHeader: 0x00 ref_count, 0x04 vtable
 *   vtable slot 3  (0x18 / 8): toString(Str *) const
 *   vtable slot 11 (0x58 / 8): toInt() const
 */
struct HObjectHeader {
    void *ref_count;
    Entry *vtbl;
};

static inline void strcall(Str *r, void *o) {
    HObjectHeader *obj = (HObjectHeader *)o;
    Entry *e = &obj->vtbl[3];
    ((void (*)(Str *, void *))e->fn)(r, (char *)o + e->delta);
}
static inline int intcall(void *o) {
    HObjectHeader *obj = (HObjectHeader *)o;
    Entry *e = &obj->vtbl[11];
    return ((int (*)(void *))e->fn)((char *)o + e->delta);
}
static inline void assign(H *d, H *s) {
 if (d != s) { void *v=s->p; if(v)RefCounter__retain(v); if(d->p)RefCounter__release(d->p); d->p=v; }
}
static inline void release(Str *s) {
 Rep *r=(Rep *)s->p-1; r->release();
}
static inline void init(Str *s) {
 char *v;
 if(D_00659FA8.selfish) v=func_005C2560(&D_00659FA8);
 else { ++D_00659FA8.ref; v=(char *)(&D_00659FA8+1); }
 s->p=v;
}
static inline void substring(Str *d, const Str *s, u32 pos, u32 n) { init(d); func_005CE388(d,0,-1,s,pos,n); }
extern "C" void string__substr(H *out,H *src,int mode,void **args) {
 Str s;
 H h0;
 H h1;
 Str s1;
 H h2;
 Str s2;
 if(mode==0) {
 hString__initHandleFromCast(&s,src);
 H *p=&h0;
 hString__initHandleFromCast(p,src);
 assign(out,p);
 hStringHandle__destroy(p,2);
 hStringHandle__destroy(&s,2);
 return;
 }
 if(mode==1) {
 strcall(&s,src->p);
 int start=intcall(args[0]);
 Str *ps=&s1;
 substring(ps,&s,start,-1);
 H *p=&h1;
 hString__allocateHandle(p,ps);
 assign(out,p);
 hStringHandle__destroy(p,2);
 release(ps);
 release(&s);
 } else {
 strcall(&s,src->p);
 int start=intcall(args[0]);
 int count=intcall(args[1]);
 Str *ps=&s2;
 substring(ps,&s,start,count);
 H *p=&h2;
 hString__allocateHandle(p,ps);
 assign(out,p);
 hStringHandle__destroy(p,2);
 release(ps);
 release(&s);
 }
}
