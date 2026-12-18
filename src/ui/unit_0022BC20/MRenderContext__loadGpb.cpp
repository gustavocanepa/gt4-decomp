struct Slot { short delta; short pad; void (*fn)(void *, unsigned char *, unsigned char *); };
struct Obj { int pad; Slot *vt; };
struct Owner { char pad[0x10]; Obj *target; };
extern "C" void mRenderContextHandle__destroy(void *, int) throw();
extern "C" int mRenderContext__initHandleFromCast(void *, void *) throw();
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" unsigned char *adhoc__add0x10ToInput_00314920(unsigned char *);
extern "C" void MRenderContext__loadGpb(void *arg0, void *arg1, int n, char *args) {
    unsigned char *a[4];
    unsigned char *b[4];
    Owner *c[4];
    if (n >= 2) {
        hString__initHandleFromCast(a, args);
        unsigned char **pb = b;
        hString__initHandleFromCast(pb, args + 4);
        Owner **pc = c;
        mRenderContext__initHandleFromCast(pc, arg1);
        Obj *target = pc[0]->target;
        mRenderContextHandle__destroy(pc, 2);
        unsigned char *x = adhoc__add0x10ToInput_00314920(a[0]);
        unsigned char *y = adhoc__add0x10ToInput_00314920(pb[0]);
        Slot *slot = target->vt + 54;
        slot->fn((char *)target + slot->delta, x, y);
        hStringHandle__destroy(pb, 2);
        hStringHandle__destroy(a, 2);
    }
}
