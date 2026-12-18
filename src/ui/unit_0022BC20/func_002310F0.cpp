extern "C" void RefCounter__retain(void *obj);
extern "C" void RefCounter__release(void *obj);

struct Ref {
    void *p;
    int pad[3];
    void assign(const Ref &o)
    {
        if (this != &o) {
            void *np = o.p;
            if (np)
                RefCounter__retain(np);
            if (p)
                RefCounter__release(p);
            p = np;
        }
    }
};

struct Obj {
    char pad0[0x6D8];
    Ref ref;
};

extern "C" void mTransitionHandle__initRetained(Ref *r, const int *value);
extern "C" void mTransitionHandle__destroy(Ref *r, int in_chrg);

extern "C" void func_002310F0(Obj *self, int value)
{
    Ref *r = &self->ref;
    Ref tmp;
    int v = value;
    mTransitionHandle__initRetained(&tmp, &v);
    r->assign(tmp);
    mTransitionHandle__destroy(&tmp, 2);
}
