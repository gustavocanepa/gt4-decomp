struct Obj {
    int unk0;
    char pad4[4];
    int unk8;
    char pad54[0x54 - 0xC];
    int unk54;
};

extern "C" void race__clearWordTripleAt0x54_0x0_0x8_003B0820(Obj *arg0) {
    arg0->unk0 = 0;
    arg0->unk8 = 0;
    arg0->unk54 = 0;
}
