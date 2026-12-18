struct S { char pad[0x10]; int unk10; };

extern "C" int adhoc__readWordAt0x10_002FE250(S *object) {
    return object->unk10;
}
