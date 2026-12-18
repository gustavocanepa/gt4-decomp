#include "types.h"

struct RefCounter;

extern s32 D_00622F4C;
extern "C" void func_00170A18(void *, void *);
extern "C" void mGarageHandle__destroy(void *, s32);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void MGarage__script_new(s32 *result) {
    s32 temporaryHandle[4];
    s32 newObject;
    s32 oldObject;
    func_00170A18(temporaryHandle, (void *)(D_00622F4C + 0xBC30));
    if (result != temporaryHandle) {
        newObject = temporaryHandle[0];
        if (newObject != 0) {
            RefCounter__retain((RefCounter *)newObject);
        }
        oldObject = *result;
        if (oldObject != 0) {
            RefCounter__release((RefCounter *)oldObject);
        }
        *result = newObject;
    }
    mGarageHandle__destroy(temporaryHandle, 2);
}
