typedef int s32;

extern void func_004F0B08(s32 a0, s32 a1);

void network__passZeroAsArg1(s32 a0)
{
    func_004F0B08(a0, 0);
}
