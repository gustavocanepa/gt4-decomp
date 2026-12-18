struct Obj {
    char pad[0x33];
    unsigned char unk33;
};

unsigned char race__readU8At0x33(struct Obj *arg0)
{
    return arg0->unk33;
}
