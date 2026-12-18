struct VEntry {
    short delta;
    short index;
    int (*fn)(void *);
};

struct Obj {
    VEntry *vtbl;
    int a;
    int b;
    int fC;
    char sub[0x10];
};

extern "C" void network__writeWordAt0x0(void *sub, int v);

extern "C" void func_004B3840(Obj *o, int a, int b) {
    o->a = a;
    o->b = b;
    VEntry *e = &o->vtbl[2];
    int v = e->fn((char *)o + e->delta);
    network__writeWordAt0x0(o->sub, v);
}
