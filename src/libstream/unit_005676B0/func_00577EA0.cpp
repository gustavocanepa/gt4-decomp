struct VEntry {
    short delta;
    short index;
    void (*fn)(void *);
};

struct Stream {
    int f0;
    VEntry *vtbl;
};

extern "C" void libstream__passZeroAsArg0(Stream *s);
extern "C" void func_00577A08(Stream *s);

extern "C" void func_00577EA0(Stream *s) {
    libstream__passZeroAsArg0(s);
    VEntry *e = &s->vtbl[4];
    e->fn((char *)s + e->delta);
    libstream__passZeroAsArg0(s);
    func_00577A08(s);
}
