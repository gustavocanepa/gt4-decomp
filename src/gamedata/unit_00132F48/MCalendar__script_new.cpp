#include "types.h"

struct RefCounter;

extern char *D_00622F4C;
extern "C" void func_00132F48(void *, void *);
extern "C" void func_00132D60(void *, s32);
extern "C" void func_003285A8(s32);
extern "C" void func_003285F8(s32);

extern "C" void MCalendar__script_new(s32 *result) {
    s32 temporaryHandle[4];
    s32 newObject;
    s32 oldObject;
    func_00132F48(temporaryHandle, (char *)D_00622F4C + 0x568);
    if (result != temporaryHandle) {
        newObject = temporaryHandle[0];
        if (newObject != 0) {
            func_003285A8(newObject);
        }
        oldObject = *result;
        if (oldObject != 0) {
            func_003285F8(oldObject);
        }
        *result = newObject;
    }
    func_00132D60(temporaryHandle, 2);
}
