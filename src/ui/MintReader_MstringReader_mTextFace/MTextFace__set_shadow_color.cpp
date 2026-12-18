#include "types.h"

struct Str {
    s32 p;
    s32 pad[3];
    s32 get() const { return p; }
};

extern "C" void mTextFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mColorObject__initHandleFromCast(void *arg0, void *arg1);
extern "C" void *func_002030E8(void *arg0, void *arg1);
extern "C" void mColorObjectHandle__destroy(void *arg0, int arg1);
extern "C" void mTextFaceHandle__destroy(void *arg0, int arg1);

extern "C" void MTextFace__set_shadow_color(void *arg0, void *arg1, int argc, void *name)
{
    if (argc > 0) {
        Str s;
        mTextFace__initHandleFromCast(&s, arg1);
        Str t;
        mColorObject__initHandleFromCast(&t, name);
        func_002030E8((void *)(s.get() + 0xE0), (void *)(t.get() + 0x10));
        mColorObjectHandle__destroy(&t, 2);
        mTextFaceHandle__destroy(&s, 2);
    }
}
