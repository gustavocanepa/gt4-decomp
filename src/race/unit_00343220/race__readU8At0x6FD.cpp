struct Obj {
    char pad[0x6FD];
    unsigned char unk6FD;
};

extern "C" unsigned char race__readU8At0x6FD(struct Obj *object)
{
    return object->unk6FD;
}
