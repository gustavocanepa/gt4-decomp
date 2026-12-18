extern "C" void func_005BFB88(void *a0, void *a1);

extern char D_006A29D8[];

extern int D_006D6018;

extern "C" void *typeInfo__16RaceOrganization(void) {
    if (D_006D6018 == 0) {
        func_005BFB88(&D_006D6018, D_006A29D8);
    }
    return &D_006D6018;
}
