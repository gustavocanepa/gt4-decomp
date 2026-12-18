extern "C" void hIOHandle__initRetained(void *arg0, void *arg1);
extern "C" void hFileIO__tryAssignHandle(void *arg0, void *arg1);

extern "C" void hFileIO__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    hIOHandle__initRetained(s0, &local);
    hFileIO__tryAssignHandle(s0, s1);
}
