struct Obj {
    char pad[0x6FC];
    unsigned char unk6FC;
};

extern "C" unsigned char race__readU8At0x6FC(struct Obj *object)
{
    return object->unk6FC;
}
