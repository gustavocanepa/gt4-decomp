struct S;
struct Sub;

extern "C" Sub *ui__add0x3CToInput_0021A850(S *arg0);

extern "C" Sub *runtime__adjustArg0By0xA0ToAdd0x3CToInput_005E8BA0(char *arg0) {
    return ui__add0x3CToInput_0021A850((S *)(arg0 + 0xA0));
}
