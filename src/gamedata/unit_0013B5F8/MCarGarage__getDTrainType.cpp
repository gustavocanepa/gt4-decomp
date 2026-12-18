/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;
struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct S00659988 { const char *name; };
struct Str { char *p; char pad[0xC]; };
extern Rep D_00659FA8;
extern char D_0068EE70[];
extern "C" {
void mCarGarageHandle__destroy(void *, int) throw();
void mCarGarage__initHandleFromCast(void *, void *) throw();
s32 func_00145EF0(void *);
void hStringHandle__destroy(void *, int);
void hString__allocateHandle(void *, void *);
void adhoc__deallocateAligned(void *, s32, s32, const char *);
void RefCounter__retain(void *);
void RefCounter__release(void *);
s32 func_0057F260(const char *) throw();
struct S00659988 *typeInfo__Char(void);
char *func_005C2560(void *);
void *func_005C2630(void *, u32, u32, const char *, u32);

void MCarGarage__getDTrainType(void **arg0, void *arg1) {
    void *h[8];
    const char *s;
    Str st;
    mCarGarage__initHandleFromCast(h, arg1);
    s = (const char *)func_00145EF0(h[0]);
    mCarGarageHandle__destroy(h, 2);
    if (s == 0) s = D_0068EE70;
    char *d;
    Str *ps = &st;
    if (D_00659FA8.sel != 0) {
        d = func_005C2560(&D_00659FA8);
    } else {
        d = (char *)(&D_00659FA8 + 1);
        D_00659FA8.ref++;
    }
    ps->p = d;
    func_005C2630(ps, 0, -1, s, func_0057F260(s));
    hString__allocateHandle(h, ps);
    if (arg0 != h) {
        void *p = h[0];
        if (p != 0) RefCounter__retain(p);
        if (*arg0 != 0) RefCounter__release(*arg0);
        *arg0 = p;
    }
    hStringHandle__destroy(h, 2);
    Rep *q = (Rep *)ps->p - 1;
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}
}
