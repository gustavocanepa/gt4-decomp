extern "C" void mWidgetHandle__initRetained(void *arg0, void *arg1);
extern "C" void mModelFace__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mModelFace__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mWidgetHandle__initRetained(s0, &local);
    mModelFace__tryAssignHandle(s0, s1);
}
