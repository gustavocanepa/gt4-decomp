struct Obj { char pad[0x150]; int unk150; };

extern "C" void ui__setWordAt0x150To1(Obj *arg0) {
    arg0->unk150 = 1;
}
