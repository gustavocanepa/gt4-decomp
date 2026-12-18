struct Res;
extern "C" void RefCounter__retain(Res *r); /* add a reference */
extern "C" void RefCounter__release(Res *r); /* drop a reference */

/* A reference-counting pointer, named after its destructor (RefHandle__destroy_00309378) so that
   _$_13func_00309378 resolves. */
struct RefHandle__destroy_00309378 {
    Res *p;
    RefHandle__destroy_00309378(const RefHandle__destroy_00309378 &o);
    ~RefHandle__destroy_00309378();
    RefHandle__destroy_00309378 &operator=(const RefHandle__destroy_00309378 &o)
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

struct Key {
    int id;
};

extern "C" RefHandle__destroy_00309378 func_0030BA08(int id);

extern "C" void adhoc__getDeepCopy(RefHandle__destroy_00309378 *self, Key *k)
{
    *self = func_0030BA08(k->id);
}
