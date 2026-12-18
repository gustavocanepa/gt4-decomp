/* Script native for MGarage.cancelRidingCar (inferred from the symbol name): needs argc >= 2, otherwise it only builds and drops the context handle.
 * The garage object is the pointer at +0x10 of the context handle (mGarage__initHandleFromCast). args[0] is an int through vtable slot 0x58, args[1] is wrapped by
 * mCarGarage__initHandleFromCast and its target converted with gamedata__readWordAt0x14_00147D80; both go to func_00435418(garage, int, converted). No value is written to ret. */
#include "types.h"

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}

extern "C" s32 mGarage__initHandleFromCast(void *unusedRet, void *ctx);
extern "C" void mGarageHandle__destroy(void *unusedRet, s32 ctx);
extern "C" void mCarGarage__initHandleFromCast(void *unusedRet, void *ctx);
extern "C" s32 gamedata__readWordAt0x14_00147D80(s32 unusedRet);
extern "C" void func_00435418(void *o, s32 a, s32 b);
extern "C" void mCarGarageHandle__destroy(void *unusedRet, s32 ctx);

extern "C" void MGarage__cancelRidingCar(s32 *unusedRet, void *ctx, s32 argc, char **args) {
    s32 handle[4];
    char *garage;
    s32 firstInt;

    mGarage__initHandleFromCast(handle, ctx);
    garage = *(char **)((char *)handle[0] + 0x10);
    mGarageHandle__destroy(handle, 2);
    if (argc >= 0x2) {
        firstInt = vcall_58((char *)(*(s32 *)(char *)args));
        mCarGarage__initHandleFromCast(handle, (char *)args + 4);
        func_00435418(garage, firstInt, gamedata__readWordAt0x14_00147D80(handle[0]));
        mCarGarageHandle__destroy(handle, 0x2);
    }
}
