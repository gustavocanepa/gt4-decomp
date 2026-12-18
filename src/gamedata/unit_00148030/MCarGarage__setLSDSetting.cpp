struct VEntry {
    short delta;
    short index;
    int (*fn)(void *);
};

struct VObj {
    int pad;
    VEntry *vtbl;
};

static inline int vcall11(VObj *o) {
    VEntry *e = &o->vtbl[11];
    return e->fn((char *)o + e->delta);
}

struct Handle {
    void *p;
    int pad[3];
};

extern "C" {
void mCarGarage__initHandleFromCast(Handle *h);
void mCarGarageHandle__destroy(Handle *h, int flags);
void *gamedata__readWordAt0x14_00147D80(void *p);
void race__writeByteAt0x158ByIndexAt0x490(void *ctx, int v);
void race__writeByteAt0x15AByIndexAt0x490(void *ctx, int v);
void race__writeByteAt0x15CByIndexAt0x490(void *ctx, int v);
void race__writeByteAt0x159ByIndexAt0x490(void *ctx, int v);
void race__writeByteAt0x15BByIndexAt0x490(void *ctx, int v);
void race__writeByteAt0x15DByIndexAt0x490(void *ctx, int v);
}

extern "C" void MCarGarage__setLSDSetting(int a0, int a1, int a2, VObj **args) {
    Handle h;
    mCarGarage__initHandleFromCast(&h);
    void *ctx = gamedata__readWordAt0x14_00147D80(h.p);
    mCarGarageHandle__destroy(&h, 2);
    int v = vcall11(args[1]);
    switch (vcall11(args[0])) {
    case 0:
        race__writeByteAt0x158ByIndexAt0x490(ctx, v);
        break;
    case 1:
        race__writeByteAt0x15AByIndexAt0x490(ctx, v);
        break;
    case 2:
        race__writeByteAt0x15CByIndexAt0x490(ctx, v);
        break;
    case 3:
        race__writeByteAt0x159ByIndexAt0x490(ctx, v);
        break;
    case 4:
        race__writeByteAt0x15BByIndexAt0x490(ctx, v);
        break;
    case 5:
        race__writeByteAt0x15DByIndexAt0x490(ctx, v);
        break;
    }
}
