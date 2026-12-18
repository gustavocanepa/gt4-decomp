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
extern "C" struct S00659988 *func_005C11A8(void);
extern "C" void func_00326798(void *p, s32 size, s32 align, const char *name);
extern "C" void func_001740F0(void *arg0, int arg1) throw();
extern "C" int func_00174148(void *arg0, void *arg1) throw();
extern "C" void func_00312318(void *arg0, int arg1);
extern "C" void func_00314B20(void *arg0, void *arg1);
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
    func_00174148(&a, a1);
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
    func_00314B20(pr, ps);
    assign(out, pr);
    func_00312318(pr, 2);
    {
        Rep *q = (Rep *)(ps->p - 0x10);
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            func_00326798(q, cap, 4, func_005C11A8()->name);
        }
    }
    func_001740F0(&a, 2);
}
