/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct S00659988 { const char *name; };
struct Str { char *p; int pad[3]; };
struct Ref { char *p; int pad[3]; };
struct O { char pad[0x4C]; char *tab; };
struct H { char pad[0x10]; char *obj; };
struct VE { s16 delta; s16 idx; char *(*fn)(void *); };

extern Rep D_00659FA8;

extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s) throw();
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void mMemoryCardFileHandle__destroy(void *arg0, int arg1) throw();
extern "C" int mMemoryCardFile__initHandleFromCast(void *arg0, void *arg1) throw();
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);

static inline void assign(Ref *d, Ref *s) {
    if (d != s) {
        char *q = s->p;
        if (q) RefCounter__retain(q);
        if (d->p) RefCounter__release(d->p);
        d->p = q;
    }
}

extern "C" void MMemoryCardFile__get_title(Ref *out, void *a1) {
    Ref a;
    Ref r;
    Str s;
    mMemoryCardFile__initHandleFromCast(&a, a1);
    Str *ps = &s;
    H *h = (H *)a.p;
    char *obj = h->obj;
    VE *e = (VE *)(((O *)obj)->tab + 0x60);
    char *name = e->fn(obj + e->delta);
    {
        Rep *rp = &D_00659FA8;
        char *d;
        if (rp->sel != 0) {
            d = func_005C2560(rp);
        } else {
            d = (char *)(rp + 1);
            rp->ref++;
        }
        ps->p = d;
        func_005C2630(ps, 0, -1, name, func_0057F260(name));
    }
    Ref *pr = &r;
    hString__allocateHandle(pr, ps);
    assign(out, pr);
    hStringHandle__destroy(pr, 2);
    {
        Rep *q = (Rep *)(ps->p - 0x10);
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
    }
    mMemoryCardFileHandle__destroy(&a, 2);
}
