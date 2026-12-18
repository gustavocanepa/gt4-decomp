typedef int s32;

extern void func_004330D0(s32 a0, s32 a1, s32 a2);

void race__passZeroAsArg2(s32 a0, s32 a1)
{
    func_004330D0(a0, a1, 0);
}
