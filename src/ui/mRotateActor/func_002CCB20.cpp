extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mRotateActor__structor_0(void *obj);
extern "C" void mActorHandle__initRetained(void *arg0, void *arg1);

extern "C" void func_002CCB20(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x40, 4, "RefCounter");
    mRotateActor__structor_0(s0);
    void *local = s0;
    mActorHandle__initRetained(s1, &local);
}
