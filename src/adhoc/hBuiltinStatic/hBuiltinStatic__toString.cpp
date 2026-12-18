#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct S00659988 {
    const char *name;
};

struct SS {
    char *p;
    s32 pad[3];
};

struct Str {
    char *p;
};

struct Obj {
    char pad0[0xC];
    s32 a;
    s32 b;
};

extern char D_0069F030[];

extern "C" void func_0032B5C0(SS *arg0);
extern "C" void **func_0032B808(SS *arg0, const char *arg1);
extern "C" Str *adhoc__returnArgument0_0032B8C0(SS *arg0);
extern "C" char *func_005C2560(Rep *src);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void func_0057DA20(int arg0, int arg1, ...);

extern "C" Str *hBuiltinStatic__toString(Str *arg0, Obj *arg1) {
    SS ss;
    char buf[0x80];
    func_0032B5C0(&ss);
    char *pb = buf;
    func_0057DA20((s32)pb, (s32)D_0069F030, arg1->a, arg1->b);
    func_0032B808(&ss, pb);
    {
        s32 p = *(s32 *)&adhoc__returnArgument0_0032B8C0(&ss)->p;
        Rep *r = (Rep *)(p - 0x10);
        s32 d = p;
        if (r->sel != 0) {
            d = (s32)func_005C2560(r);
        } else {
            r->ref++;
        }
        *(s32 *)&arg0->p = d;
    }
    {
        Rep *q = (Rep *)(*(s32 *)&ss.p - 0x10);
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
    }
    return arg0;
}
