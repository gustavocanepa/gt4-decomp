/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Callback { char pad[0x20]; int (*fn)(void *arg, int *size); void *arg; };
struct Buffer { int ready; int size; };

extern "C" int D_00654D80;
extern "C" int D_00654D84;
extern "C" int D_00654D90;
extern "C" int D_00654D94;
extern "C" int D_00654D98;
extern "C" int D_00654D9C;
extern "C" Callback D_0064C480;
extern "C" Buffer D_00874378;
extern "C" void func_005636E8(int size);
extern "C" void func_00563748(void);
extern "C" void func_00563778(void);

extern "C" int func_00563520(void)
{
    int size[2];
    int bytes;
    if (D_00654D98 == 0)
        return 1;
    D_00654D80 = (D_00654D90 + 15) / 16;
    D_00654D84 = D_00654D9C ? (D_00654D94 + 15) / 16 : (D_00654D94 + 31) / 32;
    size[0] = D_00654D80 * 16;
    size[1] = D_00654D84 * 16;
    D_0064C480.fn(D_0064C480.arg, size);
    bytes = D_00654D80 * D_00654D84 * 384;
    if (D_00874378.ready == 0) {
        func_005636E8(bytes);
    } else if (D_00874378.size != bytes) {
        func_00563748();
        func_005636E8(bytes);
    }
    func_00563778();
    return 0;
}
