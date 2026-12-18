struct S;
struct Sub;

extern "C" Sub *ui__add0x30ToInput_0021A820(S *arg0);

extern "C" Sub *runtime__adjustArg0By0xA0ToAdd0x30ToInput_005E8B50(char *arg0) {
    return ui__add0x30ToInput_0021A820((S *)(arg0 + 0xA0));
}
