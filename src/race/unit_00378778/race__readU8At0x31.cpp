struct Obj {
    char pad[0x31];
    unsigned char unk31;
};

extern "C" unsigned char race__readU8At0x31(struct Obj *object)
{
    return object->unk31;
}
