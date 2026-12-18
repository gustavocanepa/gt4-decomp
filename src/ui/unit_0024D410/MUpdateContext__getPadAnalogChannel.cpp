/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

struct Handle {
    s32 p;
    char pad[0xC];
};

struct VEntry58 {
    s16 delta;
    s16 index;
    s32 (*fn)(void *);
};

struct VEntry1E0 {
    s16 delta;
    s16 index;
    float (*fn)(void *, s32, s32);
};

struct VObj {
    char pad[4];
    char *vtbl;
};

static inline s32 vcall_58(VObj *o) {
    VEntry58 *e = (VEntry58 *)(o->vtbl + 0x58);
    return e->fn((char *)o + e->delta);
}

extern "C" void mUpdateContextHandle__destroy(void *arg0, int arg1) throw();
extern "C" void mUpdateContext__initHandleFromCast(void *arg0, void *arg1) throw();
extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxFloat(void *arg0, float fparg0);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MUpdateContext__getPadAnalogChannel(s32 *arg0, void *arg1, s32 arg2, VObj **arg3) {
    Handle a;
    VObj **args = arg3;
    s32 *dst = arg0;
    if (arg2 == 2) {
        Handle h;
        Handle *ph;
        mUpdateContext__initHandleFromCast(&a, arg1);
        {
            VObj *self = (VObj *)a.p;
            VEntry1E0 *e = (VEntry1E0 *)(self->vtbl + 0x1E0);
            void *adj = (char *)self + e->delta;
            s32 x = vcall_58(args[0]);
            s32 y = vcall_58(args[1]);
            float f = e->fn(adj, x, y);
            ph = &h;
            adhoc__boxFloat(ph, f);
        }
        if ((void *)dst != (void *)ph) {
            s32 newVal = ph->p;
            s32 oldVal;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *dst;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *dst = newVal;
        }
        HFloat__dtor(ph, 2);
        mUpdateContextHandle__destroy(&a, 2);
    }
}
