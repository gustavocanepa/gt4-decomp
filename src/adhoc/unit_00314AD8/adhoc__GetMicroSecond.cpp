/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef long s64;
struct RefCounter;
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);
extern "C" s64 func_00578560(void);

extern "C" void adhoc__GetMicroSecond(s32 *arg0) {
    s32 buf[4];
    s32 v;
    adhoc__boxInt(buf, (s32)((func_00578560() & 0xFFFFFFFFL) + (s64)(s32)0x80000001));
    if (arg0 != buf) {
        v = buf[0];
        if (v != 0) {
            RefCounter__retain((RefCounter *)v);
        }
        s32 old = *arg0;
        if (old != 0) {
            RefCounter__release((RefCounter *)old);
        }
        *arg0 = v;
    }
    HInt__dtor(buf, 2);
}
