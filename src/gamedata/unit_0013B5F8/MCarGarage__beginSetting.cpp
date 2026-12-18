#include "types.h"

struct Handle {
    s32 obj;
    char pad4[0xC];
};

extern "C" void mCarGarage__initHandleFromCast(Handle *h, void *src);
extern "C" void mCarGarageHandle__destroy(Handle *h, s32 flags);
extern "C" void func_00147D08(s32 obj);
extern "C" void func_00147D50(s32 obj);

extern "C" void MCarGarage__beginSetting(void *self, void *src) {
    Handle h;
    mCarGarage__initHandleFromCast(&h, src);
    func_00147D08(h.obj);
    mCarGarageHandle__destroy(&h, 2);
    mCarGarage__initHandleFromCast(&h, src);
    func_00147D50(h.obj);
    mCarGarageHandle__destroy(&h, 2);
}
