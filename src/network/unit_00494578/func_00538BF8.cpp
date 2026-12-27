#include "network_memory.h"

extern "C" void *memset(void *, int, unsigned int);
extern "C" int func_00538BF8(void **out, unsigned long size)
{
  int ret = 0x64;
  if (out != 0)
  {
    *out = 0;
    ret = func_00538B08(out, size);
    if (ret == 0)
    {
      if (*out != 0)
      {
        memset(*out, 0, size);
        return 0;
      }
      ret = 0x64;
    }
  }
  return ret;
}
