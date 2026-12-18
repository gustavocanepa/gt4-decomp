struct Name { const char *str; int pad[3]; };

extern "C" void hInt__initHandleFromCast(Name *self, const char *s);
extern "C" void HInt__dtor(Name *self, int flags);
extern "C" int adhoc__readWordAt0x10_002FE250(const char *s);
extern "C" void func_001FE4E8(void *target, int on);
extern "C" char D_00618E40[];

extern "C" void MMovieFace__setPause(void *self, int argc, const char *arg)
{
    int on = 1;
    if (argc > 0) {
        Name n;
        hInt__initHandleFromCast(&n, arg);
        on = adhoc__readWordAt0x10_002FE250(n.str) != 0;
        HInt__dtor(&n, 2);
    }
    func_001FE4E8(D_00618E40, on);
}
