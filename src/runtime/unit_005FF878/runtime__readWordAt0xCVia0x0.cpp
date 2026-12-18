typedef int s32;

struct UnkStruct {
    char pad[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xCVia0x0(UnkStruct **arg0) {
    return (*arg0)->unkC;
}
