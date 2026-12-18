struct Obj {
    char pad[0xD8];
    float unkD8;
};

float ui__readFloatAt0xD8(struct Obj *arg0)
{
    return arg0->unkD8;
}
