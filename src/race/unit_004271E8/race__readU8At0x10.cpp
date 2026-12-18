struct Obj {
    char pad[0x10];
    unsigned char unk10;
};

extern "C" unsigned char race__readU8At0x10(struct Obj *object)
{
    return object->unk10;
}
