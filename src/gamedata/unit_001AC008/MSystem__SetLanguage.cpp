#include "types.h"

struct Buf001AC538 {
    void *unk0;
    char pad[0xC];
};

extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" char *func_00314AD8(void *arg0);
extern "C" void func_00436170(char *arg0);

extern "C" void MSystem__SetLanguage(void *self, s32 n, s32 x) {
    struct Buf001AC538 buf;

    if (n > 0) {
        hString__initHandleFromCast(&buf, (void *)x);
        func_00436170(func_00314AD8(buf.unk0));
        hStringHandle__destroy(&buf, 2);
    }
}
