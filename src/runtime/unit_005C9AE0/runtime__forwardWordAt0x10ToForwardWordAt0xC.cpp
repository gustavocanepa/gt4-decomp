typedef int s32;

struct Obj {
    char pad0[0x10];
    s32 unk10;
};

extern "C" s32 race__forwardWordAt0xC(s32 arg0);

extern "C" s32 runtime__forwardWordAt0x10ToForwardWordAt0xC(Obj *arg0)
{
    return race__forwardWordAt0xC(arg0->unk10);
}
