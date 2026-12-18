typedef int s32;

extern "C" void RefCounter__retain(s32 arg0);

extern "C" void RefHandle__copyRetained(s32 *arg0, s32 *arg1) {
    s32 temp_v0 = *arg1;

    *arg0 = temp_v0;
    if (temp_v0 != 0) {
        RefCounter__retain(temp_v0);
    }
}
