extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mMagnifyActor__construct(void *obj);
extern "C" void mActorHandle__initRetained(void *arg0, void *arg1);

extern "C" void mMagnifyActor__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x38, 4, "RefCounter");
    mMagnifyActor__construct(s0);
    void *local = s0;
    mActorHandle__initRetained(s1, &local);
}
