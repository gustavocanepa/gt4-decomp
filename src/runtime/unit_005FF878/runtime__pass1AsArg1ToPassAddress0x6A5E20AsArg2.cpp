typedef int s32;

extern "C" s32 race__passAddress0x6A5E20AsArg2(s32 arg0, s32 arg1);

extern "C" s32 runtime__pass1AsArg1ToPassAddress0x6A5E20AsArg2(s32 arg0) {
    return race__passAddress0x6A5E20AsArg2(arg0, 1);
}
