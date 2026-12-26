/* RGB setter with default alpha; the original callers use no return value. */
extern "C" int func_004AA0D0(float,float,float,float,float);
extern "C" void func_004AA168(int);
extern "C" void func_004AB2E8(float a,float b,float c) {
    return func_004AA168(func_004AA0D0(a,b,c,1.0f,255.0f));
}
