extern "C" void ui__passAddress0x618E40AsArg0(void);
extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *);
};

struct Sub {
    int pad0;
    char *vt;
};

struct Obj {
    char pad0[0x70];
    Sub *sub;
    char lock[8];
};

extern "C" void func_00109B38(Obj *self)
{
    acquireLock(self->lock);
    if (self->sub != 0) {
        ui__passAddress0x618E40AsArg0();
        Sub *s = self->sub;
        VEntry *e = (VEntry *)(s->vt + 0x200);
        e->fn((char *)s + e->delta);
    }
    releaseLock(self->lock);
}
