struct Obj {
    char pad0[0];
    int unk0;
    int unk4;
};

void libstream__clearWordPairAt0x4And0x0_005680D8(Obj *arg0) {
    arg0->unk0 = 0;
    arg0->unk4 = 0;
}
