extern "C" int ui__passWordAt0xD8AsSecondArg(int arg1);
extern "C" void mWidgetHandle__initRetained(int arg0, int *arg1);

extern "C" int func_002C9AA0(int arg0, int arg1) {
    int local1;
    int local2;
    int v0 = ui__passWordAt0xD8AsSecondArg(arg1);
    if (v0 != 0) {
        local1 = v0;
        mWidgetHandle__initRetained(arg0, &local1);
    } else {
        local2 = 0;
        mWidgetHandle__initRetained(arg0, &local2);
    }
    return arg0;
}
