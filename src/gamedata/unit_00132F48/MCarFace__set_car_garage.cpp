#include "types.h"

/* Classes named after their constructors (mCarFace__initHandleFromCast, mCarGarage__initHandleFromCast); their sizes are only
   bounded by the frame (the first takes 0x11-0x20 bytes, the second at most 0x10). */
struct mCarFace__initHandleFromCast {
    void *p;
    char data[0x1C];
    mCarFace__initHandleFromCast(void *src);
    ~mCarFace__initHandleFromCast() { mCarFaceHandle__destroy(this, 2); }
    static void mCarFaceHandle__destroy(mCarFace__initHandleFromCast *self, s32 flags);
};

struct mCarGarage__initHandleFromCast {
    void *p;
    char data[0xC];
    mCarGarage__initHandleFromCast(void *src);
    ~mCarGarage__initHandleFromCast() { mCarGarageHandle__destroy(this, 2); }
    static void mCarGarageHandle__destroy(mCarGarage__initHandleFromCast *self, s32 flags);
};

extern "C" void func_0013A9E0(void *obj, mCarGarage__initHandleFromCast *arg);

extern "C" void MCarFace__set_car_garage(void *self, void *a, void *b, void *c) {
    mCarFace__initHandleFromCast x(a);
    void *obj = x.p;
    mCarGarage__initHandleFromCast y(c);
    func_0013A9E0(obj, &y);
}
