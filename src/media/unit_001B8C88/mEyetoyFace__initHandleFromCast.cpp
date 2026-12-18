extern "C" void mWidgetHandle__initRetained(void *arg0, int *arg1);
extern "C" void mEyetoyFace__tryAssignHandle(void *arg0, int arg1);

extern "C" void mEyetoyFace__initHandleFromCast(void *arg0, int arg1) {
    void *s0 = arg0;
    int s1 = arg1;
    int local = 0;
    mWidgetHandle__initRetained(s0, &local);
    mEyetoyFace__tryAssignHandle(s0, s1);
}
