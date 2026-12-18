struct Obj {
    char pad[0x30];
    unsigned char unk30;
};

extern "C" unsigned char race__readU8At0x30(struct Obj *object)
{
    return object->unk30;
}
