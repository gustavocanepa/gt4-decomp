struct Obj {
    char pad[0xB8];
    float unkB8;
};

extern "C" float ui__readFloatAt0xB8_00200EC8(struct Obj *object)
{
    return object->unkB8;
}
