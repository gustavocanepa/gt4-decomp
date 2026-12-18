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
void race__writeByteAt0x14EByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x14FByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x150ByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x151ByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x152ByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x153ByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x154ByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x155ByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x141ByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x142ByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x148ByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x149ByIndexAt0x490(void *ctx, int);
void func_0043E850(void *ctx, int);
void func_0043E878(void *ctx, int);
void race__writeByteAt0x14AByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x14BByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x156ByIndexAt0x490(void *ctx, int);
void race__writeByteAt0x157ByIndexAt0x490(void *ctx, int);
}

extern "C" void MCarGarage__setSuspensionSetting(int a0, int a1, int a2, VObj **args) {
    Handle h;
    mCarGarage__initHandleFromCast(&h);
    void *ctx = gamedata__readWordAt0x14_00147D80(h.p);
    mCarGarageHandle__destroy(&h, 2);
    int v = vcall11(args[1]);
    switch (vcall11(args[0])) {
    case 0:
        race__writeByteAt0x14EByIndexAt0x490(ctx, v);
        break;
    case 1:
        race__writeByteAt0x14FByIndexAt0x490(ctx, v);
        break;
    case 2:
        race__writeByteAt0x150ByIndexAt0x490(ctx, v);
        break;
    case 3:
        race__writeByteAt0x151ByIndexAt0x490(ctx, v);
        break;
    case 4:
        race__writeByteAt0x152ByIndexAt0x490(ctx, v);
        break;
    case 5:
        race__writeByteAt0x153ByIndexAt0x490(ctx, v);
        break;
    case 6:
        race__writeByteAt0x154ByIndexAt0x490(ctx, v);
        break;
    case 7:
        race__writeByteAt0x155ByIndexAt0x490(ctx, v);
        break;
    case 8:
        race__writeByteAt0x141ByIndexAt0x490(ctx, v);
        break;
    case 9:
        race__writeByteAt0x142ByIndexAt0x490(ctx, v);
        break;
    case 10:
        race__writeByteAt0x148ByIndexAt0x490(ctx, v);
        break;
    case 11:
        race__writeByteAt0x149ByIndexAt0x490(ctx, v);
        break;
    case 12:
        func_0043E850(ctx, v);
        break;
    case 13:
        func_0043E878(ctx, v);
        break;
    case 14:
        race__writeByteAt0x14AByIndexAt0x490(ctx, v);
        break;
    case 15:
        race__writeByteAt0x14BByIndexAt0x490(ctx, v);
        break;
    case 16:
        race__writeByteAt0x156ByIndexAt0x490(ctx, v);
        break;
    case 17:
        race__writeByteAt0x157ByIndexAt0x490(ctx, v);
        break;
    }
}
