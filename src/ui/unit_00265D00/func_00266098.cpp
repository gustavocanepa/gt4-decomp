extern "C" int ui__readWordAt0x54_0025C2A0(int arg0);
extern "C" int ui__testBit13At0x98(int arg0);
extern "C" void func_00266100(void);

extern "C" void func_00266098(int arg0, int arg1) {
    int s0 = arg0;
    int s1 = arg1;
    func_00266100();
    if (ui__testBit13At0x98(s0) != 0) {
        if (ui__readWordAt0x54_0025C2A0(s0) != 0) {
            func_00266098(ui__readWordAt0x54_0025C2A0(s0), s1);
        }
    }
}
