struct Obj {
    char pad[0x10];
    float unk10;
};

float adhoc__readFloatAt0x10(struct Obj *arg0)
{
    return arg0->unk10;
}
