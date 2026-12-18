/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef short s16;
typedef int s32;

struct VEntry { s16 delta; s16 index; void (*fn)(void *); };
struct VObj { s32 m0; VEntry *vtbl; };
struct Guard { VObj *p; s32 pad[3]; };
extern "C" void mActor__initHandleFromCast(Guard *);
extern "C" void mActorHandle__destroy(Guard *, s32);

extern "C" void MActor__initialize(void) {
    Guard g;
    mActor__initHandleFromCast(&g);
    {
        VObj *o = g.p;
        VEntry *e = &o->vtbl[50];
        e->fn((char *)o + e->delta);
    }
    mActorHandle__destroy(&g, 2);
}
