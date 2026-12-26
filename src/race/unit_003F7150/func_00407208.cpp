extern "C" float *func_00407208(float *dst, const float *src) {
    int i = 0;
    do {
        int offset = i * 4;
        ++i;
        *(float *)((char *)dst + offset) = *(const float *)((const char *)src + offset);
    } while (i < 64);
    return dst;
}
