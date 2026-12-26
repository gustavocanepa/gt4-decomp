typedef int s32;

extern "C" void func_00550C68(char *arg0, s32 arg1, s32 arg2, void *arg3, unsigned arg4);

extern char D_0086F800[];

extern "C" void func_00550DB8(s32 arg0, void *arg1, unsigned arg2) {
    func_00550C68(D_0086F800, 4, arg0, arg1, arg2);
}
