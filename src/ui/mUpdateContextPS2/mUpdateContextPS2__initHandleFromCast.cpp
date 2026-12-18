extern "C" void mUpdateContextHandle__initRetained(void *arg0, void *arg1);
extern "C" void mUpdateContextPS2__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mUpdateContextPS2__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mUpdateContextHandle__initRetained(s0, &local);
    mUpdateContextPS2__tryAssignHandle(s0, s1);
}
