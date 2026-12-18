struct Obj {
    char pad0[0x1C];
    int unk1C;
    int unk20;
};

extern "C" void libstream__writeWordPairAt0x20And0x1C(Obj *arg0, int arg1, int arg2) {
    arg0->unk1C = arg1;
    arg0->unk20 = arg2;
}
