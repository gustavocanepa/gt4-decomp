/* compiler: ee-gcc2.96-no-strict-aliasing */
/**
 * Constructor / module setup for mKeyReleaseEvent.
 * Initializes the string descriptor for the UI module context and registers
 * the class ID associated with mKeyEvent, binding virtual dispatch tables.
 */
#define GT4_CXX
#include "gt4/hModule.h"
typedef int s32;

struct StringRep {
    s32 length;
    s32 capacity;
    s32 refCount;
    s32 isStatic;
};

struct AllocatorInfo {
    const char *allocatorName;
};

struct StringWrapper {
    char *buffer;
};

struct EventObject {
    char headerPadding[4];
    char *vtablePtr;
};

extern StringRep D_00659FA8;

extern "C" char *func_005C2560(StringRep *rep);
extern "C" s32 func_0057F260(const char *sourceStr);
extern "C" void *func_005C2630(StringWrapper *destWrapper, s32 position, s32 count, const char *sourceStr, s32 sourceLen);
extern "C" struct AllocatorInfo *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *memoryPtr, s32 totalSize, s32 alignment, const char *allocatorName);
extern "C" int ui__readWordFromGlobal0x6197A0(void);
extern "C" void adhoc__writeWordAt0x2C(EventObject *eventObj, s32 classId);

extern char HSymbol__special_new_002AB858[];
extern "C" void MKeyReleaseEvent__script_new(void);
extern "C" void func_00306780(EventObject *eventObj, void *tableData, void (*handlerFunc)(void));

extern "C" void mKeyReleaseEvent__registerNatives(EventObject *eventObj) {
    StringWrapper moduleNameStr;
    StringWrapper *destPtr = &moduleNameStr;
    const char *sourceStr = "MKeyReleaseEvent";
    StringRep *defaultRep = &D_00659FA8;
    char *dataPtr = (char *)(defaultRep + 1);
    if (defaultRep->isStatic != 0) {
        dataPtr = func_005C2560(defaultRep);
    } else {
        defaultRep->refCount++;
    }
    destPtr->buffer = dataPtr;
    func_005C2630(destPtr, 0, -1, sourceStr, func_0057F260(sourceStr));
    ((hModule *)(void *)eventObj)->setName(&moduleNameStr);
    {
        StringRep *activeRep = (StringRep *)(moduleNameStr.buffer - 0x10);
        if (--activeRep->refCount == 0) {
            s32 totalCap = activeRep->capacity + 0x10;
            adhoc__deallocateAligned(activeRep, totalCap, 4, typeInfo__Char()->allocatorName);
        }
    }
    adhoc__writeWordAt0x2C(eventObj, ui__readWordFromGlobal0x6197A0());
    func_00306780(eventObj, HSymbol__special_new_002AB858, MKeyReleaseEvent__script_new);
}
