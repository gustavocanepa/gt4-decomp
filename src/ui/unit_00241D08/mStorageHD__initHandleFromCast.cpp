extern "C" void mStorageHandle__initRetained(void *arg0, void *arg1);
extern "C" void mStorageHD__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mStorageHD__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mStorageHandle__initRetained(s0, &local);
    mStorageHD__tryAssignHandle(s0, s1);
}
