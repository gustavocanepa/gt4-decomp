/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct S00659988 {
    const char *name;
};

extern Rep D_00659FA8;
extern "C" void mPipeHandle__destroy(void *, s32) throw();
extern "C" void mPipe__initHandleFromCast(void *) throw();
extern "C" s32 func_00227B70(s32, char *, s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" s32 func_0057F260(const char *) throw();
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *);
extern "C" void *func_005C2630(void *, s32, s32, const char *, s32);

extern "C" void MPipe__get(s32 *arg0) {
    char buf[0x100];
    s32 gap[4];
    s32 hv[8];
    s32 str[4];
    s32 *ph = hv;
    s32 *ps;
    s32 n;
    mPipe__initHandleFromCast(ph);
    n = func_00227B70(ph[0], buf, 0x100);
    mPipeHandle__destroy(ph, 2);
    {
        Rep *r = &D_00659FA8;
        char *d;
        ps = str;
        s32 sel = r->sel;
        buf[n] = 0;
        const char *b = buf;
        if (sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        ps[0] = (s32)d;
        func_005C2630(ps, 0, -1, b, func_0057F260(b));
    }
    hString__allocateHandle(ph, ps);
    if (arg0 != ph) {
        s32 v = ph[0];
        if (v != 0) {
            RefCounter__retain(v);
        }
        if (*arg0 != 0) {
            RefCounter__release(*arg0);
        }
        *arg0 = v;
    }
    hStringHandle__destroy(ph, 2);
    {
        Rep *q = (Rep *)(ps[0] - 0x10);
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
    }
}
