extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mBinaryAssignOperator__construct(void *obj, void *arg1, void *arg2);
extern "C" void RefHandle__initRetained_002FB190(void *arg0, void *arg1);

extern "C" void mBinaryAssignOperator__allocateHandle(void *arg0, void *arg1, void *arg2) {
    void *s3 = arg0;
    void *s2 = arg1;
    void *s1 = arg2;
    void *s0 = adhoc__allocateAligned(0x14, 4, "RefCounter");
    mBinaryAssignOperator__construct(s0, s2, s1);
    void *local = s0;
    RefHandle__initRetained_002FB190(s3, &local);
}
