extern "C" void mEyetoyImageProcessorHandle__initRetained(void *arg0, void *arg1);
extern "C" void mGTShirt__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mGTShirt__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mEyetoyImageProcessorHandle__initRetained(s0, &local);
    mGTShirt__tryAssignHandle(s0, s1);
}
