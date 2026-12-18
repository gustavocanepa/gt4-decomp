extern "C" void func_00266060(void *node, void *arg);
extern "C" int ui__testBit13At0x98(void *node);
extern "C" void *ui__readWordAt0x54_0025C2A0(void *node);

extern "C" void mWidget__setActive(void *node, void *arg)
{
    func_00266060(node, arg);
    if (ui__testBit13At0x98(node)) {
        func_00266060(node, arg);
        if (ui__readWordAt0x54_0025C2A0(node))
            mWidget__setActive(ui__readWordAt0x54_0025C2A0(node), arg);
    }
}
