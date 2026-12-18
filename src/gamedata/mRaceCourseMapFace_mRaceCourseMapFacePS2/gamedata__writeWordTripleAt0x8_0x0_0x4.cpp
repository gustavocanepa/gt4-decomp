struct Obj {
    int unk0;
    int unk4;
    int unk8;
};

extern "C" void gamedata__writeWordTripleAt0x8_0x0_0x4(Obj *arg0, int arg1, int arg2, int arg3) {
    arg0->unk0 = arg1;
    arg0->unk4 = arg2;
    arg0->unk8 = arg3;
}
