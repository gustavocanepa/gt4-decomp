/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

extern "C" void RefHandle__destroy_00210710(void *, int);
extern "C" void ui__adjustArg1By0x30ToRefHandle_copyRetained(void *, void *);
extern "C" void mTextFace__virtual_67(void);
extern "C" void mWindowContextHandle__destroy(void *, int);
extern "C" void func_0026A990(void *, s32, void *, int, int, int);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void mColorChipFace__virtual_67(char *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    char *p;
    s32 i;
    mTextFace__virtual_67();
    i = 1;
    p = arg0;
    do {
        s32 *src = (s32 *)(p + 0xA0);
        if (__builtin_expect(*(s32 *)(*src - 0x10), 0)) {
            s32 *dst = (s32 *)(p + 0xA8);
            s32 *handle = buf1;
            ui__adjustArg1By0x30ToRefHandle_copyRetained(handle, arg0);
            func_0026A990(buf0, *handle, src, 1, 0, 1);
            if (dst != buf0) {
                s32 n = buf0[0];
                if (n != 0) RefCounter__retain(n);
                if (*dst != 0) RefCounter__release(*dst);
                *dst = n;
            }
            RefHandle__destroy_00210710(buf0, 2);
            mWindowContextHandle__destroy(handle, 2);
        }
        i--;
        p += 4;
    } while (i >= 0);
}
