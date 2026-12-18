#include "types.h"

struct Buf {
    s32 val;
    char pad[0xC];
};

extern "C" void mPhotoMapWindowHandle__destroy(void *arg0, int arg1);
extern "C" void mPhotoMapWindow__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_00192EA8(s32 arg0, const char *arg1);

extern "C" void func_00195778(void *arg0, void *arg1) {
    struct Buf buf;
    mPhotoMapWindow__initHandleFromCast(&buf, arg1);
    func_00192EA8(buf.val, "car");
    mPhotoMapWindowHandle__destroy(&buf, 2);
}
