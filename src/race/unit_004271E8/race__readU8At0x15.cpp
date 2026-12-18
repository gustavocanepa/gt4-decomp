struct Obj {
    char pad[0x15];
    unsigned char unk15;
};

extern "C" unsigned char race__readU8At0x15(struct Obj *object)
{
    return object->unk15;
}
