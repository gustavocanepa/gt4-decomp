struct Obj { char pad[0x17C]; int key; };
struct Handle;
extern "C" {
void mCarGarage__initHandleFromCast(Handle *h, void *src);
void mCarGarageHandle__destroy(Handle *h, int flags);
}
struct Handle {
    Obj *p;
    int pad[3];
    Handle(void *x) { mCarGarage__initHandleFromCast(this, x); }
    ~Handle() { mCarGarageHandle__destroy(this, 2); }
    Obj *operator->() { return p; }
};

extern "C" int func_00146A20(void *x, void *y)
{
    Handle a(x);
    int ka = a->key;
    Handle b(y);
    return ka < b->key;
}
