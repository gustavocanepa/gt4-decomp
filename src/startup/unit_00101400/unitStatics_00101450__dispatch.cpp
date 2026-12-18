class B {
    int a;
    int b;
public:
    virtual ~B() __asm__("func_00578F48");
};

class D_00659B88 : public B {
public:
    virtual ~D_00659B88() {}
    virtual void key(); /* declared only: the vtable stays the original's */
};

extern D_00659B88 D_00617CB8;
extern D_00659B88 D_00617CF8;

extern "C" void func_00100E10(D_00659B88 *o);
extern "C" void func_00100E70(D_00659B88 *o);

extern "C" void unitStatics_00101450__dispatch(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize == 1) {
        func_00100E10(&D_00617CB8);
    }
    if (priority == 0xFFFF && initialize == 1) {
        func_00100E70(&D_00617CF8);
    }
    if (priority == 0xFFFF && initialize == 0) {
        D_00617CF8.D_00659B88::~D_00659B88();
    }
    if (priority == 0xFFFF && initialize == 0) {
        D_00617CB8.D_00659B88::~D_00659B88();
    }
}
