struct Arena {
    char pad[0x18];
    void *vtable;
    int pad1C;
    char member[0x10];
};

extern "C" Arena D_00621F58;
extern "C" char D_00621F78[];
extern "C" char D_0067E228[];
extern "C" void _UnitArenaBase__structor_1(Arena *a);
extern "C" void _UnitArenaBase__dtor(Arena *a, int flags);
extern "C" void func_003ED710(void *m);

extern "C" void unitStatics_003EDAE8__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF && initialize == 1) {
        _UnitArenaBase__structor_1(&D_00621F58);
        D_00621F58.vtable = D_0067E228;
    }
    if (priority == 0xFFFF && initialize == 1)
        func_003ED710(D_00621F78);
    if (priority == 0xFFFF && initialize == 0)
        _UnitArenaBase__dtor(&D_00621F58, 0);
}
