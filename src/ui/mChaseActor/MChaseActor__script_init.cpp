/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;
struct VObj;
struct VEntry { s16 delta; s16 index; void (*fn)(void *); };
struct VObj { char pad0[4]; char *vtbl; };
struct H { VObj *p; };
extern "C" void mWidgetHandle__destroy(void *, int);
extern "C" void mWidget__initHandleFromCast(void *, void *);
extern "C" void mChaseActorHandle__destroy(void *, int) throw();
extern "C" void mChaseActor__initHandleFromCast(void *, void *) throw();
extern "C" void func_002841C0(void *, s32);
extern "C" void MChaseActor__script_init(void *unused, void *a1, s32 a2, void *a3) {
    H h;
    s32 s1 = 0;
    if (a2 > 0) {
        mWidget__initHandleFromCast(&h, a3);
        s1 = (s32)h.p;
        mWidgetHandle__destroy(&h, 2);
    }
    mChaseActor__initHandleFromCast(&h, a1);
    VEntry *e = (VEntry *)(h.p->vtbl + 0x190);
    e->fn((char *)h.p + e->delta);
    func_002841C0(h.p, s1);
    mChaseActorHandle__destroy(&h, 2);
}
