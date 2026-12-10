
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef int s128;
typedef unsigned int u128;
s32 func_0034C190(s32, s32);
s32 RaceDisplayTimeDiffEvent__structor_0(s32, s32, s32);
s32 RaceDisplayGeneralTimeEvent__structor_0(s32 *, s32, s32, s32, s32, s32, u8);
struct func_003F5028_temp_v0
{
  char pad0[0x5B7];
  u8 unk5B7;
};
struct func_003F5028_obj
{
  char pad0[0x928];
  s32 unk928[1];
};
s32 DynamicsConductorFreePractice__ProcessCheckPoint(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
  s32 temp_s0 = *arg0;
  struct func_003F5028_temp_v0 *temp_v0 = (struct func_003F5028_temp_v0 *) func_0034C190((s32) arg0, arg1);
  u8 flag = temp_v0->unk5B7;
  if (flag == 0)
  {
    s32 *bestTimes = ((struct func_003F5028_obj *) temp_s0)->unk928;
    s32 best = bestTimes[arg3];
    if (best != 0x157529FF)
    {
      RaceDisplayTimeDiffEvent__structor_0(temp_s0, arg1, arg6 - best);
    }
  }
  return RaceDisplayGeneralTimeEvent__structor_0(arg0, arg1, arg2, arg3, arg5, arg6, temp_v0->unk5B7);
}
