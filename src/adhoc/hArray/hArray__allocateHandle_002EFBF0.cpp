extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void hArray__construct_002EF6A0(void *obj);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void hArray__allocateHandle_002EFBF0(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x24, 4, "RefCounter");
    hArray__construct_002EF6A0(s0);
    void *local = s0;
    RefHandle__initRetained_00309348(s1, &local);
}
