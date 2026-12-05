/* compiler: ee-gcc2.96-nosched1 */
/* NOT MATCHING: 4 of 29 instructions differ. Not part of the build. */
extern "C" const char *func_0048EDA0(int locale);
extern "C" int func_0057DA20(char *buf, const char *fmt, ...);
extern "C" void func_004AE230(void *str, const char *s, int n);
extern "C" int PDISTD__LOCALE;
extern "C" char D_006A3CD0[];
extern "C" char D_006A3CE0[];

extern "C" void *func_003EC2B8(void *ret, int value, int plain)
{
    char buf[0x40];
    const char *name;
    if (plain)
        name = D_006A3CE0;
    else
        name = func_0048EDA0(PDISTD__LOCALE);
    func_0057DA20(buf, D_006A3CD0, name, value);
    func_004AE230(ret, buf, 1);
    return ret;
}
