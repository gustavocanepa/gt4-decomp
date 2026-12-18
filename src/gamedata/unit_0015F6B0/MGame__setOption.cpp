extern "C" void mGame__initHandleFromCast(void *a);
extern "C" void mGameHandle__destroy(void *a, int in_chrg);
extern "C" void *mOption__initHandleFromCast(void *b, void *name);
extern "C" void mOptionHandle__destroy(void *b, int in_chrg);
extern "C" void func_0043A970(void *dst, void *src);
extern "C" void func_004365B8(void *obj);

struct Node {
    char pad0[0x10];
    void *obj;
};

struct Handle {
    Node *p;
    int pad[3];
    void *get() { return p->obj; }
};

extern "C" void MGame__setOption(void *arg0, void *arg1, int count, void *name)
{
    if (count > 0) {
        Handle a;
        Handle b;
        mGame__initHandleFromCast(&a);
        mOption__initHandleFromCast(&b, name);
        func_0043A970(a.get(), b.get());
        func_004365B8(b.get());
        mOptionHandle__destroy(&b, 2);
        mGameHandle__destroy(&a, 2);
    }
}
