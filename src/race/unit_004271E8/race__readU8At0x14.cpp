struct Obj {
    char pad[0x14];
    unsigned char unk14;
};

extern "C" unsigned char race__readU8At0x14(struct Obj *object)
{
    return object->unk14;
}
