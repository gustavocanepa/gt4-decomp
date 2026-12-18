#include "types.h"
struct Rep { s32 len, cap, ref, sel; };
extern "C" void mNetwork__initHandleFromCast(void *, void *) throw();
extern "C" void mNetworkHandle__destroy(void *, s32) throw();
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, s32);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" char **adhoc__add0x10ToInput_00314920(s32);
extern "C" void func_001F6EF0(s32, const char *, s32);
extern char D_006959D8[];
static inline const char *c_str(char **slot) {
    char *text = *slot;
    s32 length = ((Rep *)text - 1)->len;
    if (length == 0) return D_006959D8;
    text[length] = 0;
    return *slot;
}
extern "C" void MNetwork__raceMenuNotifyCar(void *self, void *arg1, s32 count, char *arg3) {
    if (count < 2) return;
    s32 current[4], code[4], value[4];
    mNetwork__initHandleFromCast(current, arg1);
    s32 *pCode = code;
    hString__initHandleFromCast(pCode, arg3);
    s32 *pValue = value;
    hInt__initHandleFromCast(pValue, arg3 + 4);
    s32 selected = current[0];
    char **slot = adhoc__add0x10ToInput_00314920(*pCode);
    const char *result = c_str(slot);
    func_001F6EF0(selected, result, adhoc__readWordAt0x10_002FE250(*pValue));
    HInt__dtor(pValue, 2);
    hStringHandle__destroy(pCode, 2);
    mNetworkHandle__destroy(current, 2);
}
