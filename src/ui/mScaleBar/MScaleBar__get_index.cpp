typedef int s32;
typedef short s16;
typedef float f32;

struct Obj { char pad0[4]; char *vtbl; };
struct VEntry { s16 delta; s16 index; f32 (*fn)(void *); };
struct H { void *p; };

extern "C" void mScaleBarHandle__destroy(H *, s32);
extern "C" void mScaleBar__initHandleFromCast(H *, void *);
extern "C" f32 ui__readFloatAt0xC4_00239018(void *);
extern "C" void func_00239020(void *, f32);
extern "C" void HInt__dtor(H *, s32);
extern "C" void adhoc__boxInt(H *, s32);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);

extern "C" void MScaleBar__get_index(H *self, void *a1, s32 mode, Obj **args) {
    H h;
    if (mode == 0) {
        mScaleBar__initHandleFromCast(&h, a1);
        f32 f = ui__readFloatAt0xC4_00239018(h.p);
        mScaleBarHandle__destroy(&h, 2);
        /* The destination pointer is assigned in both arms: a two-set pseudo
           that takes $a0, so each arm loads it and reorg moves one copy into
           the branch delay slot (retail has it there, and a nop after the jal). */
        H *out;
        f32 r;
        if (f >= 0.0f) {
            out = &h;
            r = f + 0.5f;
        } else {
            out = &h;
            r = f - 0.5f;
        }
        adhoc__boxInt(out, (s32)r);
        if (self != &h) {
            void *n = h.p;
            if (n != 0) RefCounter__retain(n);
            if (self->p != 0) RefCounter__release(self->p);
            self->p = n;
        }
        HInt__dtor(&h, 2);
    } else if (mode == 1) {
        mScaleBar__initHandleFromCast(&h, a1);
        void *bar = h.p;
        Obj *o = *args;
        VEntry *e = (VEntry *)(o->vtbl + 0x60);
        func_00239020(bar, e->fn((char *)o + e->delta));
        mScaleBarHandle__destroy(&h, 2);
    }
}
