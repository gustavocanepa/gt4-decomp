struct Obj { char pad[0xA0]; int unkA0; };

extern "C" void startup__setWordAt0xA0To1(Obj *arg0) {
    arg0->unkA0 = 1;
}
