struct Obj {
    char pad0[0x80];
    int unk80;
};

extern "C" void engine__setWordAt0x80To2(Obj *arg0) {
    arg0->unk80 = 2;
}
