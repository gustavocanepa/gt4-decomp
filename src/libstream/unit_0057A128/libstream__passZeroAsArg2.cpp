typedef int s32;

extern void func_005804B0(s32 a0, s32 a1, s32 a2);

void libstream__passZeroAsArg2(s32 a0, s32 a1)
{
    func_005804B0(a0, a1, 0);
}
