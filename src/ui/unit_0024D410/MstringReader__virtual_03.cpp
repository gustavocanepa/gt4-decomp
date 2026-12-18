/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

struct Holder {
    char pad[4];
    Str *out;
};

extern Rep D_00659FA8;
extern char D_006995C8[];

extern "C" s32 func_0020EEA0(void *arg1, Str *s);
extern "C" void func_0020FC58(void *r, int depth);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" s32 func_0057F260(const char *s) throw();
extern "C" struct S00659988 *typeInfo__Char(void) throw();
extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_005CD320(void *self, const char *s, u32 pos, u32 n);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MstringReader__virtual_03(Holder *arg0, void *arg1, void *arg2) {
    Str s;
    if (func_005CD320(arg2, D_006995C8, 0, func_0057F260(D_006995C8)) == 0) {
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        s.p = d;
        func_0020EEA0(arg1, &s);
        if (func_0020EEA0(arg1, &s) == 0x102) {
            Str *o = arg0->out;
            if (&s != o) {
                str_release(o);
                {
                    Rep *q = (Rep *)(s.p - 0x10);
                    char *e;
                    if (q->sel != 0) {
                        e = func_005C2560(q);
                    } else {
                        e = s.p;
                        q->ref++;
                    }
                    o->p = e;
                }
            }
        }
        func_0020FC58(arg1, 1);
        str_release(&s);
    }
}
