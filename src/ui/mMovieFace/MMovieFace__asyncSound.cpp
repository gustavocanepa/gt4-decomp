struct Name {
    const char *str;
    Name(const char *s) __asm__("func_002FC8C8");
    ~Name() __asm__("func_002FC870");
};

extern "C" int adhoc__readWordAt0x10_002FE250(const char *s);
extern "C" int D_00618EE8;

extern "C" void MMovieFace__asyncSound(void *self, int count, const char *s) {
    int ok = 1;
    if (count > 0) {
        Name n(s);
        ok = adhoc__readWordAt0x10_002FE250(n.str) != 0;
    }
    D_00618EE8 = ok;
}
