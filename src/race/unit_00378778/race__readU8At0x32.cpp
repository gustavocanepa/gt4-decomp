struct Obj_00385EF0 {
    char pad[0x32];
    unsigned char unk32;
};

extern "C" unsigned char race__readU8At0x32(struct Obj_00385EF0 *object)
{
    return object->unk32;
}
