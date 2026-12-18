#include "types.h"

struct StringRep {
    u32 len;
    u32 res;
    u32 ref;
    u32 selfish;
    char *data() { return (char *)(this + 1); }
    char &operator[](u32 s) { return data()[s]; }
};

extern const char D_00690F78[]; /* "" */

/* gcc 2.96 bastring.h basic_string<char>: c_str() terminates the data unless it is empty. */
struct String {
    char *dat;
    StringRep *rep() const { return (StringRep *)dat - 1; }
    u32 length() const { return rep()->len; }
    const char *data() const { return dat; }
    void terminate() const { (*rep())[length()] = 0; }
    const char *c_str() const
    {
        if (length() == 0)
            return D_00690F78;
        terminate();
        return data();
    }
};

struct Handle {
    void *p;
    int pad[3];
};

extern "C" void hString__initHandleFromCast(Handle *h, void *arg);
extern "C" void hStringHandle__destroy(Handle *h, int in_chrg);
extern "C" String *adhoc__add0x10ToInput_00314920(void *p);
struct Obj {
    void *p;
    int pad[3];
    void *get() const { return p; }
};

extern "C" void mMemoryCardManager__initHandleFromCast(Obj *o, void *arg);
extern "C" void mMemoryCardManagerHandle__destroy(Obj *o, int in_chrg);
extern "C" void func_0017C9E8(void *p, const char *s);

extern "C" void MMemoryCardManager__test(void *self, void *key, int count, void *arg)
{
    if (count > 0) {
        Handle h;
        hString__initHandleFromCast(&h, arg);
        Obj o;
        mMemoryCardManager__initHandleFromCast(&o, key);
        void *p = o.get();
        func_0017C9E8(p, adhoc__add0x10ToInput_00314920(h.p)->c_str());
        mMemoryCardManagerHandle__destroy(&o, 2);
        hStringHandle__destroy(&h, 2);
    }
}
