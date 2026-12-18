struct Obj {
    int unk0;
    char pad4[4];
    int unk8;
};

extern "C" void race__clearWordPairAt0x8And0x0(Obj *arg0) {
    arg0->unk0 = 0;
    arg0->unk8 = 0;
}
