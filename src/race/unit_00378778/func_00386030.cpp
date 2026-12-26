/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned char u8;

struct Regs {
    unsigned int w[16];
};

struct Obj {
    Regs *regs;
};

extern "C" void func_00386030(void *handle, int which, int v) {
    Obj *o = (Obj *)handle;
    int i = 12;
    if (which == 0) {
        o->regs->w[i] &= ~0xFF;
        o->regs->w[i] |= (u8)v;
    } else {
        o->regs->w[i] &= ~0xFF00;
        o->regs->w[i] |= (u8)v << 8;
    }
}
