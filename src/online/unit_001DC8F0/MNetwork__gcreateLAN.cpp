/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct Str {
    char *p;
    char pad[0xC];
};

extern char D_006959D8[];

extern "C" void mNetworkHandle__destroy(void *, int) throw();
extern "C" void mNetwork__initHandleFromCast(void *, void *) throw();
extern "C" s32 func_001F6828(void *, Str *, void *, s32, const char *, s32);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(void *);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void *hString__initHandleFromCast(void *, void *);
extern "C" Str *adhoc__add0x10ToInput_00314920(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);
extern "C" void func_005A6AB0(void *, const char *, s32) throw();

struct Handle {
    char *p;
    char pad[12];
    Handle(void *src) { hInt__initHandleFromCast(this, src); }
    ~Handle() { HInt__dtor(this, 2); }
    int get() { return adhoc__readWordAt0x10_002FE250(p); }
};

static inline const char *c_str(Str *t) {
    s32 len = *(s32 *)(t->p - 0x10);
    if (len == 0) return D_006959D8;
    t->p[len] = 0;
    return t->p;
}

extern "C" void MNetwork__gcreateLAN(void **arg0, void *arg1, s32 arg2, void **arg3) {
    Str sp0;
    Str o10;
    Str o20;
    char b30[0x20];
    Str o50;
    Str o60;
    s32 flag;
    if (arg2 >= 4) {
        mNetwork__initHandleFromCast(&sp0, arg1);
        Str *p10 = &o10;
        hString__initHandleFromCast(p10, arg3);
        Str *p20 = &o20;
        hString__initHandleFromCast(p20, arg3 + 1);
        func_005A6AB0(b30, c_str(adhoc__add0x10ToInput_00314920(p20->p)), 0x20);
        flag = 0;
        Str *p50 = &o50;
        hInt__initHandleFromCast(p50, arg3 + 2);
        s32 v = adhoc__readWordAt0x10_002FE250(p50->p);
        Str *p60 = &o60;
        hString__initHandleFromCast(p60, arg3 + 3);
        if (arg2 >= 5) {
            flag = Handle(arg3 + 4).get();
        }
        Str o70;
        Str *p70 = &o70;
        void *obj = sp0.p;
        Str *a = adhoc__add0x10ToInput_00314920(p10->p);
        const char *name = c_str(adhoc__add0x10ToInput_00314920(p60->p));
        adhoc__boxInt(p70, func_001F6828(obj, a, b30, v, name, flag) != 0);
        if ((void *)arg0 != (void *)p70) {
            void *p = p70->p;
            if (p != 0) {
                RefCounter__retain(p);
            }
            if (*arg0 != 0) {
                RefCounter__release(*arg0);
            }
            *arg0 = p;
        }
        HInt__dtor(p70, 2);
        hStringHandle__destroy(p60, 2);
        HInt__dtor(p50, 2);
        hStringHandle__destroy(p20, 2);
        hStringHandle__destroy(p10, 2);
        mNetworkHandle__destroy(&sp0, 2);
    }
}
