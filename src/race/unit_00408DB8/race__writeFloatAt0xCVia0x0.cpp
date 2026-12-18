struct S0040CEF0 {
    char pad0[0xC];
    float unkC;
};

void race__writeFloatAt0xCVia0x0(S0040CEF0 **arg0, float arg1) {
    (*arg0)->unkC = arg1;
}
