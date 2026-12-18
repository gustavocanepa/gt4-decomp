extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mRaceRecordUnit__structor_0(void *obj, void *arg1);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void func_001A4AA0(void *arg0, void *arg1) {
    void *s2 = arg0;
    void *s1 = arg1;
    void *s0 = adhoc__allocateAligned(0x14, 4, "RefCounter");
    mRaceRecordUnit__structor_0(s0, s1);
    void *local = s0;
    RefHandle__initRetained_00309348(s2, &local);
}
