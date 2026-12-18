struct Obj { int refs; char *vtbl; };
struct Entry { short delta; short index; int (*fn)(void *); };
extern Obj *D_00618DD8;
extern char D_006959A0[];
extern "C" void mNetwork__structor_0(void *) throw();
extern "C" void RefHandle__destroy_002EA590(void *, int);
extern "C" int func_002EAB90(int, int, void *);
extern "C" void func_002ECDE0(void *);
extern "C" void *adhoc__allocateAligned(unsigned, int, const char *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);

extern "C" Obj *func_005D4C60(int flag) {
    if (flag) {
        if (D_00618DD8) {
            RefCounter__release(D_00618DD8);
        }
        D_00618DD8 = 0;
    } else if (!D_00618DD8) {
        Obj *p = (Obj *)adhoc__allocateAligned(0x1FC, 4, D_006959A0);
        mNetwork__structor_0(p);
        D_00618DD8 = p;
        RefCounter__retain(p);

        Obj *o = D_00618DD8;
        Entry *e = (Entry *)(o->vtbl + 0x20);
        int value = e->fn((char *)o + e->delta);

        int h[4];
        func_002ECDE0(h);
        func_002EAB90(h[0], value, (void *)func_005D4C60);
        RefHandle__destroy_002EA590(h, 2);
    }
    return D_00618DD8;
}
