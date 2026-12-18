/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct Hdr;

extern char D_00690F78[];
extern char D_00691410[];
extern "C" void mMemoryCardManagerHandle__destroy(void *, int);
extern "C" void mMemoryCardManager__initHandleFromCast(void *);
extern "C" s32 func_001794A0(void *, const char *);
extern "C" void func_0017C348(void *, s32, s32);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(void *);
extern "C" s32 adhoc__boxInt(void *, int);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" char **adhoc__add0x10ToInput_00314920(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);

extern "C" void MMemoryCardManager__script_init(int unused, void *arg1, int count, void *obj) {
    Hdr *a[4];
    void *h[4];
    void *r[4];
    void *t[4];
    mMemoryCardManager__initHandleFromCast(a);
    if (count > 0) {
        void **ph = h;
        hString__initHandleFromCast(ph, obj);
        void **pr = r;
        adhoc__boxInt(pr, 0);
        if (count >= 2) {
            void **pt = t;
            hInt__initHandleFromCast(pt, (char *)obj + 4);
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
        char **sp = adhoc__add0x10ToInput_00314920(ph[0]);
        const char *s;
        if (((s32 *)*sp)[-4] == 0) {
            s = D_00690F78;
        } else {
            (*sp)[((s32 *)*sp)[-4]] = 0;
            s = *sp;
        }
        s32 w = func_001794A0(D_00691410, s);
        func_0017C348(a0, w, adhoc__readWordAt0x10_002FE250(pr[0]));
        HInt__dtor(pr, 2);
        hStringHandle__destroy(ph, 2);
    }
    mMemoryCardManagerHandle__destroy(a, 2);
}
