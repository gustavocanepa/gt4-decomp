typedef int s32;

struct Obj {
    char pad0[4];
    s32 unk4;
};

extern "C" s32 race__readFloatAt0x590(s32 arg0);

extern "C" s32 race__forwardWordAt0x4ToReadFloatAt0x590(Obj *arg0)
{
    return race__readFloatAt0x590(arg0->unk4);
}
