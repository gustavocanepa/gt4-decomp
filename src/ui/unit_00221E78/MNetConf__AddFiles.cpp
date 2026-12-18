/* Script native for MNetConf.AddFiles (inferred from the symbol name): needs four arguments (argc >= 4) and forwards four strings.
 * Each of args[0..3] is wrapped in its own handle (hString__initHandleFromCast) and converted to a string with adhoc__add0x10ToInput_00314920; the context object's
 * vtable slot 0x2F8 is then called with (this, text0, text1, text2, text3). Its result is boxed by adhoc__boxInt and stored into ret
 * with retain-new / release-old, and the five handles are destroyed in reverse order. Purpose of the four strings unknown. */
#include "types.h"

struct RefCounter;

struct Obj {
    char pad0[4];
    char *vt;
};

struct VEntry_2F8 {
    s16 delta;
    s16 index;
    void *(*fn)(void *, u8 *, u8 *, u8 *, u8 *);
};

extern "C" void mNetConf__initHandleFromCast(void *ret, void *ctx);
extern "C" void hString__initHandleFromCast(void *ret, void *ctx);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *ret);
extern "C" void adhoc__boxInt(void *ret, void *ctx);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);
extern "C" void HInt__dtor(void *ret, int ctx);
extern "C" void hStringHandle__destroy(void *ret, int ctx);
extern "C" void mNetConfHandle__destroy(void *ret, int ctx);

extern "C" void MNetConf__AddFiles(s32 *ret, void *ctx, s32 argc, void *args) {
    s32 ctxHandle[4];
    s32 argHandle0[4];
    s32 argHandle1[4];
    s32 argHandle2[4];
    s32 argHandle3[4];
    s32 resultHandle[4];
    s32 *argHandle1Ptr;
    s32 *argHandle2Ptr;
    s32 *argHandle3Ptr;
    s32 *resultPtr;
    char *ctxObj;
    VEntry_2F8 *e;
    u8 *arg0Target;
    u8 *text0;
    u8 *text1;
    u8 *text2;
    u8 *text3;
    void *callResult;
    s32 newVal;
    s32 oldVal;

    if (argc >= 0x4) {
        mNetConf__initHandleFromCast(ctxHandle, ctx);
        hString__initHandleFromCast(argHandle0, args);
        argHandle1Ptr = argHandle1;
        hString__initHandleFromCast(argHandle1Ptr, (char *)args + 0x4);
        argHandle2Ptr = argHandle2;
        hString__initHandleFromCast(argHandle2Ptr, (char *)args + 0x8);
        argHandle3Ptr = argHandle3;
        hString__initHandleFromCast(argHandle3Ptr, (char *)args + 0xC);
        arg0Target = (u8 *)argHandle0[0];
        ctxObj = (char *)ctxHandle[0];
        e = (VEntry_2F8 *)(((Obj *)ctxObj)->vt + 0x2F8);
        ctxObj = ctxObj + e->delta;
        text0 = adhoc__add0x10ToInput_00314920(arg0Target);
        text1 = adhoc__add0x10ToInput_00314920((u8 *)argHandle1Ptr[0]);
        text2 = adhoc__add0x10ToInput_00314920((u8 *)argHandle2Ptr[0]);
        text3 = adhoc__add0x10ToInput_00314920((u8 *)argHandle3Ptr[0]);
        callResult = e->fn(ctxObj, text0, text1, text2, text3);
        resultPtr = resultHandle;
        adhoc__boxInt(resultPtr, callResult);
        if (ret != resultPtr) {
            newVal = *resultPtr;
            if (newVal != 0) {
                RefCounter__retain((RefCounter *)newVal);
            }
            oldVal = *ret;
            if (oldVal != 0) {
                RefCounter__release((RefCounter *)oldVal);
            }
            *ret = newVal;
        }
        HInt__dtor(resultPtr, 0x2);
        hStringHandle__destroy(argHandle3Ptr, 0x2);
        hStringHandle__destroy(argHandle2Ptr, 0x2);
        hStringHandle__destroy(argHandle1Ptr, 0x2);
        hStringHandle__destroy(argHandle0, 0x2);
        mNetConfHandle__destroy(ctxHandle, 0x2);
    }
}
