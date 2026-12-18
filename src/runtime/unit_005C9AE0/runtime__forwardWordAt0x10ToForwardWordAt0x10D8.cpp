/* Thin wrapper: forwards the pointer-sized field at +0x10 to race__forwardWordAt0x10D8 and returns its result. */
typedef int s32;

struct Obj {
    char pad0[0x10];
    s32 unk10;
};

extern "C" s32 race__forwardWordAt0x10D8(s32 arg0);

extern "C" s32 runtime__forwardWordAt0x10ToForwardWordAt0x10D8(Obj *self)
{
    return race__forwardWordAt0x10D8(self->unk10);
}
