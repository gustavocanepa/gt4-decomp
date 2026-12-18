extern "C" void func_0057DA20(char *, const char *, ...);
extern "C" int newlib__atoi(const char *);
extern "C" char *newlib__strstr(const char *, const char *);
extern "C" void func_005A6AB0(char *, char *, int);

extern "C" int func_0056FFD0(char *out, int n) {
    char months[] = "JanFebMarAprMayJunJulAugSepOctNovDec\0";
    char b1[16];
    char b2[32];
    if (out == 0) return -0x200;
    const char *date = "Sep 22 2004";
    const char *time = "01:44:37";
    func_0057DA20(b1, "%.3s", date);
    int m = (newlib__strstr(months, b1) - months) / 3 + 1;
    func_0057DA20(b2, "%.2d.%.2d.%.4s.%.2s.%.2s.%.2s", m, newlib__atoi(date + 4), date + 7, time, time + 3, time + 6);
    func_005A6AB0(out, b2, n);
    return 0;
}
