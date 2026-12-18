extern "C" void mWidgetHandle__initRetained(void *arg0, void *arg1);
extern "C" void mRaceCourseMapFace__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mRaceCourseMapFace__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mWidgetHandle__initRetained(s0, &local);
    mRaceCourseMapFace__tryAssignHandle(s0, s1);
}
