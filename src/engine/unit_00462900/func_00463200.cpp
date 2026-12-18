struct Slot {
    char data[0x24];
};

extern int D_00623A74;
extern Slot D_008485C0[3];

extern "C" void free(int h);
extern "C" void func_00462D10(int a);
extern "C" void func_00462960(Slot *s);
extern "C" void engine__passAddress0x84862CAsArg0(void);
extern "C" void engine__passAddress0x848650AsArg0(void);

extern "C" void func_00463200(void) {
    int *h = &D_00623A74;
    if (*h) {
        free(*h);
        *h = 0;
    }
    func_00462D10(1);
    func_00462960(&D_008485C0[0]);
    func_00462960(&D_008485C0[1]);
    func_00462960(&D_008485C0[2]);
    engine__passAddress0x84862CAsArg0();
    engine__passAddress0x848650AsArg0();
}
