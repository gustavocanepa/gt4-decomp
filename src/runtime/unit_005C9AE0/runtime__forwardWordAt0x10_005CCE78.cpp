typedef int s32;

struct Obj {
    char pad0[0x10];
    s32 unk10;
};

extern "C" s32 func_00436870(s32 arg0);

extern "C" s32 runtime__forwardWordAt0x10_005CCE78(Obj *arg0)
{
    return func_00436870(arg0->unk10);
}
