struct S { char pad[0x14]; int unk14; };

extern "C" int gamedata__readWordAt0x14_00147D80(S *object) {
    return object->unk14;
}
