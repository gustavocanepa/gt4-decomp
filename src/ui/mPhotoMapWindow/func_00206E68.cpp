struct S;
extern "C" int ui__readWordAt0xA4_00206868(S *arg0);
extern "C" int ui__readWordAt0x5C_0025C300(S *arg0);

extern "C" int func_00206E68(S *arg0, int arg1) {
    int i = 0;
    int p = ui__readWordAt0xA4_00206868(arg0);
    while (p != 0) {
        if (i == arg1)
            return p;
        i++;
        p = ui__readWordAt0x5C_0025C300((S *)p);
    }
    return 0;
}
