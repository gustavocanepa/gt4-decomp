#include "types.h"

struct RefCounter;

extern char *D_00622F4C;
extern "C" void func_00132F48(void *, void *);
extern "C" void mCalendarHandle__destroy(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MCalendar__script_new(s32 *result) {
    s32 temporaryHandle[4];
    s32 newObject;
    s32 oldObject;
    func_00132F48(temporaryHandle, (char *)D_00622F4C + 0x568);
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
    mCalendarHandle__destroy(temporaryHandle, 2);
}
