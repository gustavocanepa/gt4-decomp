/* Color setter: all three original callers discard the incidental v0 value. */
extern "C" int func_004AA0D0(float, float, float, float, float);
extern "C" void func_004AA168(int);
extern "C" void func_004AB2B0(float *s) {
    return func_004AA168(func_004AA0D0(s[0], s[1], s[2], s[3], 255.0f));
}
