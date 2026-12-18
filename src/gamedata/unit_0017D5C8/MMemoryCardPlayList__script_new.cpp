#include "types.h"

extern "C" void func_0017E588(s32 *arg0, s32 arg1);
extern "C" void func_003285A8(s32 object);
extern "C" void func_003285F8(s32 object);
extern "C" void func_0017D268(s32 *arg0, s32 arg1);

extern "C" void MMemoryCardPlayList__script_new(s32 *result) {
    s32 temporaryHandle[4];

    func_0017E588(temporaryHandle, 0);
    if (result != temporaryHandle) {
        s32 newObject = temporaryHandle[0];
        if (newObject != 0) {
            func_003285A8(newObject);
        }
        s32 oldObject = *result;
        if (oldObject != 0) {
            func_003285F8(oldObject);
        }
        *result = newObject;
    }
    func_0017D268(temporaryHandle, 2);
}
