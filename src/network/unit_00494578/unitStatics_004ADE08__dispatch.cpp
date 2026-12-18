class A {
    int data[0xC];
public:
    ~A() __asm__("func_00574DA8");
};

class B {
    int a;
    int b;
public:
    virtual ~B() __asm__("func_0057CA38");
};

class D_00688E18 : public B {
public:
    virtual ~D_00688E18() {}
    virtual void key(); /* declared only: the vtable stays the original's */
};

extern A D_00631880;
extern D_00688E18 D_006318B0;

extern "C" void func_00574D78(A *o);
extern "C" void func_0060AB60(D_00688E18 *o);

extern "C" void unitStatics_004ADE08__dispatch(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize == 1) {
        func_00574D78(&D_00631880);
    }
    if (priority == 0xFFFF && initialize == 1) {
        func_0060AB60(&D_006318B0);
    }
    if (priority == 0xFFFF && initialize == 0) {
        D_006318B0.D_00688E18::~D_00688E18();
    }
    if (priority == 0xFFFF && initialize == 0) {
        D_00631880.~A();
    }
}
