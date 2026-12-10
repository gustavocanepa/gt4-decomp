
typedef int s32;
typedef short s16;
typedef signed char s8;
struct func_004B4BA8_arg0
{
  char pad0[0x858];
  s32 unk858;
};
extern s32 func_004B4BA8(void *arg0)
{
  char *temp;
  char *e;
  char *p;
  s32 key;
  s32 count;
  s32 sum;
  s32 n;
  s8 b;
  temp = ((char *) arg0) + ((1 - ((struct func_004B4BA8_arg0 *) arg0)->unk858) * 0x41C);
  e = temp + 0x20;
  count = *((s32 *) (e + 0x214));
  sum = 0;
  if (count > 0)
  {
    n = count;
    do
    {
      key = *((s32 *) (temp + 0x20));
      p = e + 0x218;
      if (key == 0)
      {
        b = *((s8 *) p);
        if (b == 6)
        {
          sum += (*((s16 *) (p + 6))) - (*((s16 *) (p + 4)));
        }
      }
      else
        if (key == 1)
      {
        b = *((s8 *) p);
        if ((b == 6) || (b == 1))
        {
          sum += (*((s16 *) (p + 6))) - (*((s16 *) (p + 4)));
        }
      }
      else
        if (key == 2)
      {
        b = *((s8 *) p);
        if (((((b == 6) || (b == 2)) || (b == 3)) || (b == 4)) || (b == 5))
        {
          sum += (*((s16 *) (p + 6))) - (*((s16 *) (p + 4)));
        }
      }
      n--;
      e += 8;
    }
    while (n != 0);
  }
  return sum;
}
