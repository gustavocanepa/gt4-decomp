struct Obj {
    char pad0[4];
    int unk4;
    int unk8;
};

extern "C" void gamedata__clearWordPairAt0x4And0x8(Obj *arg0) {
    arg0->unk8 = 0;
    arg0->unk4 = 0;
}
