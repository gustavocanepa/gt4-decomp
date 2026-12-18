/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Script native for MNetConf.LoadFile (inferred from the symbol name): needs argc >= 3 and forwards one int and two strings to a virtual method.
 * args[0] is wrapped by hInt__initHandleFromCast and unwrapped to an int with adhoc__readWordAt0x10_002FE250; args[1] and args[2] go through hString__initHandleFromCast and adhoc__add0x10ToInput_00314920 to
 * become strings. The context object (mNetConf__initHandleFromCast) is called through vtable entry 94 (byte offset 0x2F0, one entry before AddFiles' 0x2F8) with
 * (this, int, text1, text2); the result is boxed by adhoc__boxInt and stored into ret. What the int selects is unknown. */
typedef int s32;
typedef short s16;
typedef unsigned char u8;

struct RefCounter;

struct VEntry { s16 delta; s16 index; void *(*fn)(void *, s32, void *, void *); };
struct VObj { char pad0[4]; VEntry *vtbl; };

extern "C" void hString__initHandleFromCast(void *ret, void *ctx) throw();
extern "C" void mNetConf__initHandleFromCast(void *ret, void *ctx) throw();
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *ret);
extern "C" s32 adhoc__readWordAt0x10_002FE250(void *ret);
extern "C" void hInt__initHandleFromCast(void *ret, void *ctx);
extern "C" void adhoc__boxInt(void *ret, void *ctx);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);
extern "C" void HInt__dtor(void *ret, int ctx);
extern "C" void mNetConfHandle__destroy(void *ret, int ctx) throw();
extern "C" void hStringHandle__destroy(void *ret, int ctx);

extern "C" void MNetConf__LoadFile(s32 *ret, void *ctx, s32 argc, void *args) {
    if (argc >= 3) {
        s32 ctxHandle[4];
        s32 argHandle0[4];
        s32 argHandle1[4];
        s32 argHandle2[4];
        s32 resultHandle[4];
        s32 *argHandle0Ptr;
        s32 *argHandle1Ptr;
        s32 *argHandle2Ptr;
        s32 *resultPtr;
        char *ctxObj;
        VEntry *e;
        s32 intArg;
        u8 *text1;
        u8 *text2;
        void *callResult;
        s32 newVal;
        s32 oldVal;

        mNetConf__initHandleFromCast(ctxHandle, ctx);
        argHandle0Ptr = argHandle0;
        hInt__initHandleFromCast(argHandle0Ptr, args);
        argHandle1Ptr = argHandle1;
        hString__initHandleFromCast(argHandle1Ptr, (char *)args + 4);
        argHandle2Ptr = argHandle2;
        hString__initHandleFromCast(argHandle2Ptr, (char *)args + 8);
        ctxObj = (char *)ctxHandle[0];
        e = &((VObj *)ctxObj)->vtbl[94];
        ctxObj = ctxObj + e->delta;
        intArg = adhoc__readWordAt0x10_002FE250((void *)argHandle0Ptr[0]);
        text1 = adhoc__add0x10ToInput_00314920((u8 *)argHandle1Ptr[0]);
        text2 = adhoc__add0x10ToInput_00314920((u8 *)argHandle2Ptr[0]);
        callResult = e->fn(ctxObj, intArg, text1, text2);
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
        HInt__dtor(resultPtr, 2);
        hStringHandle__destroy(argHandle2Ptr, 2);
        hStringHandle__destroy(argHandle1Ptr, 2);
        HInt__dtor(argHandle0Ptr, 2);
        mNetConfHandle__destroy(ctxHandle, 2);
    }
}
