#include "types.h"

struct Ref { s32 p; s32 pad[3]; };
struct Rep { s32 len, cap, ref, sel; };
extern "C" void mRunViewer__initHandleFromCast(void *, void *);
extern "C" void mRunViewerHandle__destroy(void *, s32);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, s32);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" char **adhoc__add0x10ToInput_00314920(void *);
extern "C" void func_00427600(s32, s32, s32);
extern "C" char D_00692C08[];

extern "C" void MRunViewer__setEntryCarCode(void *self, void *arg1, s32 count, s32 arg3) {
    if (count < 2) return;
    s32 current[4];
    s32 entry[4];
    s32 code[4];
    mRunViewer__initHandleFromCast(current, arg1);
    s32 *pEntry = entry;
    hInt__initHandleFromCast(pEntry, (void *)arg3);
    s32 *pCode = code;
    hString__initHandleFromCast(pCode, (void *)(arg3 + 4));
    s32 selected = *(s32 *)((char *)(void *)current[0] + 0x10);
    s32 value = adhoc__readWordAt0x10_002FE250(*pEntry);
    char **slot = adhoc__add0x10ToInput_00314920((void *)*pCode);
    char *text = *slot;
    s32 length = ((Rep *)text - 1)->len;
    const char *result = D_00692C08;
    if (length != 0) {
        text[length] = 0;
        result = *slot;
    }
    func_00427600(selected, value, (s32)result);
    hStringHandle__destroy(pCode, 2);
    HInt__dtor(pEntry, 2);
    mRunViewerHandle__destroy(current, 2);
}
