extern "C" const char *func_00443E90(void *a, int b, int c);

extern "C" const char *func_00443E60(void *a, long b) {
    return func_00443E90(a, (int)(b & 0xFFFFFFFF), (int)(b >> 32));
}
