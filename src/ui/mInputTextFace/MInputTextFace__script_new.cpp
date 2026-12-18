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

struct S00659988 {
    const char *name;
};

extern char D_0069BA00[];
extern "C" s32 adhoc__allocateAligned(s32, s32, void *);
extern "C" void mInputTextFace__structor_0(s32);
extern "C" void mWidgetHandle__initRetained(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mInputTextFaceHandle__destroy(void *, s32);

extern "C" void MInputTextFace__script_new(s32 *result) {
    s32 temporaryHandle[4];
    s32 objectStorage[4];
    s32 *instanceAddress;
    s32 instance;
    s32 newObject;
    s32 oldObject;
    instanceAddress = objectStorage;
    instance = adhoc__allocateAligned(0xdf0, 0x4, &D_0069BA00);
    mInputTextFace__structor_0(instance);
    objectStorage[0] = instance;
    mWidgetHandle__initRetained(temporaryHandle, instanceAddress);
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
    mInputTextFaceHandle__destroy(temporaryHandle, 0x2);
}
