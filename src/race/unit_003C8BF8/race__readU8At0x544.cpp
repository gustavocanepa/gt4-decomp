struct Obj_003C9F90 {
    char pad[0x544];
    unsigned char unk544;
};

extern "C" unsigned char race__readU8At0x544(struct Obj_003C9F90 *object)
{
    return object->unk544;
}
