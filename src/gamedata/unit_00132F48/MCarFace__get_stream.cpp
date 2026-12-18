extern "C" void *func_00137DB8(void *h);
extern "C" void func_00137D60(void *h, int in_chrg);
extern "C" void RefCounter__retain(void *obj);
extern "C" void RefCounter__release(void *obj);

/* Reference-counted pointer with the inline assignment of 002F8B00. */
struct Ref {
    void *p;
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

struct Owner {
    char pad0[0x2AC];
    Ref ref;
};

struct Handle {
    Owner *p;
    int pad[3];
};

extern "C" void MCarFace__get_stream(Ref *out)
{
    Handle h;
    func_00137DB8(&h);
    out->assign(h.p->ref);
    func_00137D60(&h, 2);
}
