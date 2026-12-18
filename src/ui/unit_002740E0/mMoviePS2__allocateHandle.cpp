extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mMoviePS2__construct(void *obj);
extern "C" void RefHandle__initRetained_0021D7F8(void *arg0, void *arg1);

extern "C" void mMoviePS2__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x14, 4, "RefCounter");
    mMoviePS2__construct(s0);
    void *local = s0;
    RefHandle__initRetained_0021D7F8(s1, &local);
}
