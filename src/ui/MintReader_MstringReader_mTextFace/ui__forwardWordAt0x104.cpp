typedef int s32;

struct Obj { char pad[0x104]; s32 unk104; };

extern "C" s32 func_002B77D8(s32 arg0);

extern "C" s32 ui__forwardWordAt0x104(Obj *arg0) {
    return func_002B77D8(arg0->unk104);
}
