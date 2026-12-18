#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct MButtonPressEvent {
    s32 pad0;
    void *vtbl;
    char pad8[0x18];
    u16 flag20;
    u16 pad22;
    s32 f24;
    f32 f28;
    f32 f2C;
};

extern char D_0069AA48[];
extern char mButtonReleaseEvent__vtable[];
extern "C" void *adhoc__allocateAligned(s32, s32, void *);
extern "C" void *mWindowEvent__construct(void *, s32, s32);
extern "C" int mButtonEventHandle__initRetained(void *, void *);
extern "C" void mButtonReleaseEventHandle__destroy(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MButtonReleaseEvent__script_new(s32 *result) {
    s32 temporaryHandle[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 v_s0;
    s32 newObject;
    s32 oldObject;
    f32 zero = 0.0f;
    struct MButtonPressEvent *ev;
    p_s1 = buf1;
    ev = (struct MButtonPressEvent *)adhoc__allocateAligned(0x30, 0x4, D_0069AA48);
    v_s0 = (s32)ev;
    mWindowEvent__construct(ev, 0, 0);
    ev->flag20 = 0;
    ev->f24 = 0;
    ev->vtbl = mButtonReleaseEvent__vtable;
    ev->f28 = zero;
    ev->f2C = zero;
    buf1[0] = v_s0;
    mButtonEventHandle__initRetained(temporaryHandle, p_s1);
    if (result != temporaryHandle) {
        newObject = temporaryHandle[0];
        if (newObject != 0) {
            RefCounter__retain(newObject);
        }
        oldObject = *result;
        if (oldObject != 0) {
            RefCounter__release(oldObject);
        }
        *result = newObject;
    }
    mButtonReleaseEventHandle__destroy(temporaryHandle, 0x2);
}
