extern "C" void func_005F5040(const float *from, float *to);

/* Copies the car's position. */
extern "C" void func_003FC618(void *car, float *out) {
    func_005F5040((const float *)((char *)car + 0x14), out);
}
