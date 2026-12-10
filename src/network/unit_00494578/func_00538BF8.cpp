extern int func_00538B08();
extern "C" void *memset(void *, int, unsigned int);
extern "C" int func_00538BF8(int *out, unsigned long size)
{
  int ret = 0x64;
  if (out != 0)
  {
    *out = 0;
    ret = func_00538B08();
    if (ret == 0)
    {
      if (*out != 0)
      {
        memset((void *)*out, 0, size);
        return 0;
      }
      ret = 0x64;
    }
  }
  return ret;
}
