typedef int s32;

struct S0038F8A0 {
    char pad0[0x94];
    s32 unk94;
};

extern "C" void func_003901D0(void *arg0, s32 arg1);

extern "C" void race__forwardSecondArgWordAt0x94_0038F8C0(void *arg0, S0038F8A0 *arg1) {
    func_003901D0(arg0, arg1->unk94);
}
