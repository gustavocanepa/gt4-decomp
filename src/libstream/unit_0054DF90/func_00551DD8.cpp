/* Real C++ constructor: base constructor, the compiler's own vtable store (_vt$10D_006898A8),
   two member objects, then the body. Classes without known names are named after their
   constructors or vtable so the references resolve (tools/symbols.py). */
class libstream__storeAddress0x689BD8At0x0 {
public:
    libstream__storeAddress0x689BD8At0x0();
    virtual void f0();
};

class runtime__forwardToWriteWordTripleAt0x0_0x8_0x4_00610AC8 {
public:
    runtime__forwardToWriteWordTripleAt0x0_0x8_0x4_00610AC8(void *owner);
    int v[3];
};

class func_00574D78 {
public:
    func_00574D78();
    int v[12];
};

extern "C" void func_00551C98(runtime__forwardToWriteWordTripleAt0x0_0x8_0x4_00610AC8 *m);

class D_006898A8 : public libstream__storeAddress0x689BD8At0x0 {
public:
    D_006898A8(int id);
    virtual void f0();

    runtime__forwardToWriteWordTripleAt0x0_0x8_0x4_00610AC8 link;
    func_00574D78 lock;
    int id;
    int pad44[15];
    int count;
    int pad84[4];
    int flags;
};

D_006898A8::D_006898A8(int id_) : link(this)
{
    id = id_;
    count = 0;
    flags = 0;
    func_00551C98(&link);
}
