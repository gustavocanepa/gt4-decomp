/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;
typedef long s64;

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; char pad[0xC]; };
struct S00659988 { const char *name; };
struct D4 { short year; unsigned char month, day; };
struct T4 { unsigned char hour, min, sec, spare; };
struct DT { D4 d; T4 t; };

extern Rep D_00659FA8;
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" s64 func_00548918(void);
extern "C" void func_00579BD8(DT *, long);
extern "C" s32 func_0057DA20(char *, const char *, ...);
extern "C" s32 func_0057F260(const char *) throw();
extern "C" S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *);
extern "C" void *func_005C2630(Str *, u32, u32, const char *, u32);
extern char D_00692E28[];

extern "C" void MSystem__GetCurrentDateTimeString(s32 *arg0) {
    DT now;
    D4 d;
    T4 t;
    char buf[16];
    s32 h[8];
    Str s;
    func_00579BD8(&now, func_00548918());
    d = now.d;
    t = now.t;
    char *pb = buf;
    func_0057DA20(pb, D_00692E28, d.year, d.month, d.day, t.hour, t.min, t.sec);
    pb[14] = 0;
    Str *ps = &s;
    {
        Rep *r = &D_00659FA8;
        char *p;
        if (r->sel != 0) {
            p = func_005C2560(r);
        } else {
            p = (char *)(r + 1);
            r->ref++;
        }
        ps->p = p;
    }
    func_005C2630(ps, 0, -1, pb, func_0057F260(pb));
    s32 *ph = h;
    hString__allocateHandle(ph, ps);
    if (arg0 != ph) {
        s32 nv = *ph;
        if (nv != 0) RefCounter__retain(nv);
        if (*arg0 != 0) RefCounter__release(*arg0);
        *arg0 = nv;
    }
    hStringHandle__destroy(ph, 2);
    {
        Rep *q = (Rep *)(ps->p - 0x10);
        if (--q->ref == 0) {
            s32 size = q->cap + 0x10;
            adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
        }
    }
}
