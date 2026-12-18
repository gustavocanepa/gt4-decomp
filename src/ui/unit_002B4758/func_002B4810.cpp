typedef int s32;

struct SomeStruct {
    char pad[0x114];
    s32 unk114;
};

extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void func_002B4810(struct SomeStruct *arg0, s32 *arg1) {
    s32 *s1 = &arg0->unk114;

    if (s1 != arg1) {
        s32 temp_s0 = *arg1;
        if (temp_s0 != 0) {
            RefCounter__retain(temp_s0);
        }
        s32 temp_v0 = *s1;
        if (temp_v0 != 0) {
            RefCounter__release(temp_v0);
        }
        *s1 = temp_s0;
    }
}
