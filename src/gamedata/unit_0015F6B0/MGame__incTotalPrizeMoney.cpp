/* Script method incTotalPrizeMoney: when the script passed a positive argument count, adds the integer argument (vtable slot 11, +0x58, an integer getter,
 * inferred from its return type) to the total prize money at +0x48 of the sub-record at +0x348 of the object behind the handle (mGame__initHandleFromCast fills it, mGameHandle__destroy with 2 releases it). */
struct VEntry { short delta; short index; int (*fn)(void *); };
struct Obj { int unk0; VEntry *vt; };
struct Owner { char pad[0x10]; char *p; };
extern "C" void mGame__initHandleFromCast(void *, void *);
extern "C" void mGameHandle__destroy(void *, int);
extern "C" void MGame__incTotalPrizeMoney(void *, void *selfRef, int argc, Obj **args) {
    if (argc > 0) {
        Owner *buf[4];
        mGame__initHandleFromCast(buf, selfRef);
        char *p = buf[0]->p + 0x348;
        Obj *o = *args;
        VEntry *e = (VEntry *)((char *)o->vt + 0x58);
        *(long *)((char *)p + 0x48) += e->fn((char *)o + e->delta);
        mGameHandle__destroy(buf, 2);
    }
}
