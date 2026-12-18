extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);
extern "C" void hNil__tryAssignHandle(void *arg0, void *arg1);

extern "C" void hNil__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    RefHandle__initRetained_00309348(s0, &local);
    hNil__tryAssignHandle(s0, s1);
}
