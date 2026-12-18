/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Obj { char pad[0x30]; unsigned long bits; };
struct Handle { Obj *p; int pad[3]; };
extern "C" void func_002E09C8(void *, int) throw();
extern "C" void *func_002E0A20(void *, void *) throw();
extern "C" void HInt__dtor(void *, int);
extern "C" void func_002FC8C8(void *, void *);
extern "C" int func_002FE250(void *);
extern "C" void adhoc__boxInt(void *, int);
extern "C" void RefCounter__retain(int);
extern "C" void RefCounter__release(int);
extern "C" void MStorageEntry__get_size(int *dst, void *src, int n, void *value) {
    Handle a;
    int b4[4];
    int shift = 0;
    if (n > 0) {
        func_002FC8C8(&a, value);
        shift = func_002FE250(a.p);
        HInt__dtor(&a, 2);
    }
    func_002E0A20(&a, src);
    int *b = b4;
    adhoc__boxInt(b, (int)(a.p->bits >> shift));
    if (dst != b) {
        int v = *b;
        if (v) RefCounter__retain(v);
        int old = *dst;
        if (old) RefCounter__release(old);
        *dst = v;
    }
    HInt__dtor(b, 2);
    func_002E09C8(&a, 2);
}
