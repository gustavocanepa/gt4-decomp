extern "C" void *mCarFace__initHandleFromCast(void *h);
extern "C" void mCarFaceHandle__destroy(void *h, int in_chrg);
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
    mCarFace__initHandleFromCast(&h);
    out->assign(h.p->ref);
    mCarFaceHandle__destroy(&h, 2);
}
