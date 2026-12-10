typedef int s32;
extern s32 func_00445880(char *self, s32 v);
extern s32 func_00441298(char *arg0, s32 arg1)
{
  char *p = arg0 + 8;
  for (s32 n = 0; n < 3; n++) {
    if (func_00445880(p, arg1) == 0)
      return 0;
    p += 0x178;
  }
  return 1;
}
