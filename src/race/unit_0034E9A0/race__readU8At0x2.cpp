struct Obj_003594E0 {
    char pad[0x2];
    unsigned char unk2;
};

extern "C" unsigned char race__readU8At0x2(struct Obj_003594E0 *object)
{
    return object->unk2;
}
