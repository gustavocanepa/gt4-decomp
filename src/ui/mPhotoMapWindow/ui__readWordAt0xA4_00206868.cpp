struct S { char pad[0xA4]; int unkA4; };

extern "C" int ui__readWordAt0xA4_00206868(S *object) {
    return object->unkA4;
}
