/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct Hdr;

extern char D_00690F78[];
extern char D_00691410[];
extern "C" void func_00179280(void *, int);
extern "C" void func_001792D8(void *);
extern "C" s32 func_001794A0(void *, const char *);
extern "C" void func_0017C348(void *, s32, s32);
extern "C" void HInt__dtor(void *, int);
extern "C" void func_002FC8C8(void *, void *);
extern "C" s32 func_002FE250(void *);
extern "C" s32 adhoc__boxInt(void *, int);
extern "C" void func_00312318(void *, int);
extern "C" void func_00312370(void *, void *);
extern "C" char **func_00314920(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);

extern "C" void MMemoryCardManager__script_init(int unused, void *arg1, int count, void *obj) {
    Hdr *a[4];
    void *h[4];
    void *r[4];
    void *t[4];
    func_001792D8(a);
    if (count > 0) {
        void **ph = h;
        func_00312370(ph, obj);
        void **pr = r;
        adhoc__boxInt(pr, 0);
        if (count >= 2) {
            void **pt = t;
            func_002FC8C8(pt, (char *)obj + 4);
            if (pr != pt) {
                void *nv = pt[0];
                if (nv != 0)
                    RefCounter__retain(nv);
                if (pr[0] != 0)
                    RefCounter__release(pr[0]);
                pr[0] = nv;
            }
            HInt__dtor(pt, 2);
        }
        Hdr *a0 = a[0];
        char **sp = func_00314920(ph[0]);
        const char *s;
        if (((s32 *)*sp)[-4] == 0) {
            s = D_00690F78;
        } else {
            (*sp)[((s32 *)*sp)[-4]] = 0;
            s = *sp;
        }
        s32 w = func_001794A0(D_00691410, s);
        func_0017C348(a0, w, func_002FE250(pr[0]));
        HInt__dtor(pr, 2);
        func_00312318(ph, 2);
    }
    func_00179280(a, 2);
}
