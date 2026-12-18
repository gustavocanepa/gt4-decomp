extern "C" void mStorageHandle__initRetained(void *arg0, void *arg1);
extern "C" void mStorageMC__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mStorageMC__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mStorageHandle__initRetained(s0, &local);
    mStorageMC__tryAssignHandle(s0, s1);
}
