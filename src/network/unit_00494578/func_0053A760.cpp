int func_0053A760(signed char *arg0, unsigned int arg1)
{
  signed char *end = arg0 + arg1;
  int len = 0;
  if (arg0 != 0)
  {
    signed char *p = arg0;
    while (p < end && *p != 0)
      p++;
    len = p - arg0;
  }
  return len;
}
