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
    Key(int i) : id(i) {}
};

extern "C" RefHandle__destroy_00309378 RefHandle__initRetained_00309348(const Key &k);

extern "C" void hObject__evaluate(int v, RefHandle__destroy_00309378 *out)
{
    *out = RefHandle__initRetained_00309348(Key(v));
}
