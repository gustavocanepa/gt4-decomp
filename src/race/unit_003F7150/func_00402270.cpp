/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Entry { short delta, index; int (*fn)(void *); };
struct Obj { char *vt; };
struct Type { char pad[2]; unsigned char type; };
struct Data { char pad[0x6A]; unsigned short type; };
extern "C" void race__writeWordAt0x0_00386608(int *, int);
extern "C" Type *race__adjustArg0By0x10ToReadWordAt0x8(Obj *);
extern "C" Data *race__adjustArg0By0x10ToReadWordAt0x50Via0x8OrZero(Obj *);
extern "C" int func_00402270(Obj *p, int arg1) {
    int sp;
    race__writeWordAt0x0_00386608(&sp, arg1);
    int result = 0;
    if (race__adjustArg0By0x10ToReadWordAt0x8(p)) {
    Entry *e = (Entry *)(p->vt + 0x180);
    if (e->fn((char *)p + e->delta)) return 1;
    Type *t = race__adjustArg0By0x10ToReadWordAt0x8(p);
    if (t && t->type == 15) return 2;
    Data *d = race__adjustArg0By0x10ToReadWordAt0x50Via0x8OrZero(p);
    if (d) {
        int type = d->type;
        if (type == 3) return 3;
        if (type == 4) return 4;
        if (type == 5) return 5;
    }
    }
    return result;
}
