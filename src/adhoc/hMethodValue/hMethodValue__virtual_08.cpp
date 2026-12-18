struct Res;
extern "C" void RefCounter__retain(Res *r); /* add a reference */
extern "C" void RefCounter__release(Res *r); /* drop a reference */

/* A reference-counting pointer, named after its destructor (hMethodObjectHandle__destroy) so that
   _$_13func_00302A80 resolves. */
struct hMethodObjectHandle__destroy {
    Res *p;
    hMethodObjectHandle__destroy(const hMethodObjectHandle__destroy &o);
    ~hMethodObjectHandle__destroy();
    hMethodObjectHandle__destroy &operator=(const hMethodObjectHandle__destroy &o)
    {
        if (this != &o) {
            Res *np = o.p;
            if (np)
                RefCounter__retain(np);
            if (p)
                RefCounter__release(p);
            p = np;
        }
        return *this;
    }
};

extern "C" hMethodObjectHandle__destroy hMethodObject__allocateHandle(int b, int a);

extern "C" void hMethodValue__virtual_08(int a, hMethodObjectHandle__destroy *out, int b)
{
    *out = hMethodObject__allocateHandle(b, a);
}
