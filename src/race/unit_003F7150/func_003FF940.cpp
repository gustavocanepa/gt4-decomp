#include "camera_spot.h"

extern "C" char D_00686100;
extern "C" void func_005C1628(void *);

/* Destructor; bit 0 of `flags` also frees the object. */
extern "C" void func_003FF940(CameraSpotList *list, int flags) {
    list->vtable = &D_00686100;
    func_003FF9A0(list);
    if (flags & 1) {
        return func_005C1628(list);
    }
}
