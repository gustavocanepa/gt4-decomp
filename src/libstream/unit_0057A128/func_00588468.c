/* compiler: ee-gcc2.9-991111 */
#include "ee_kernel.h"
#include "erx_module.h"

extern int func_0058B278(char *);
extern int func_0058B290(char *);
extern int func_0058B2B0(char *, int);
extern int func_005B72A8(void);
extern int func_005B72F8(void);
extern int func_005B0750(const char *, ...);
extern void func_005ADF20(int);
extern int func_005ADB30(int, int);
extern int func_0057F260(const char *);
extern char *func_005A609C(char *, const char *);
extern void *func_005A4724(void *, const void *, unsigned int);
extern struct { int a, b; } D_0087E180;
extern char D_006CEA28[], D_006CEA30[], D_006CEA38[];
extern int func_0058B2A0(char *, int *);

/* Stop a module after checking that its exported libraries can be released. */
int func_00588468(Module *m, int mode, int arglen, char *args, int *result)
{
    int rc, intr, remaining, argc, expected;
    char *p;
    char **argv;
    Gp128 oldGp;
    void *moduleGp;
    unsigned short flags = m->flags;

    switch (flags & 15) {
    case 1: case 2: return 0x81059030;
    case 4: case 5: return 0x81059031;
    case 6: case 7: return 0x81059032;
    case 3:
    default:
        if (!(flags & 16))
            return 0x81059035;
        if (m->exportSize) {
            remaining = m->exportSize;
            p = m->exports;
            while (remaining > 0) {
                rc = func_0058B2A0(p, &expected);
                if (rc < 0)
                    return rc;
                if (rc != expected)
                    return 0x81059038;
                rc = func_0058B290(p);
                remaining -= rc;
                p += rc;
            }
        }
        break;
    }
    argc = 1;
    p = args;
    while (p < args + arglen) {
        ++argc;
        p += func_0057F260(p) + 1;
    }
    /* Preserve the original allocation size; the SDK rounds this to a quadword. */
    p = __builtin_alloca(arglen + 1);
    argv = __builtin_alloca((argc + 1) * sizeof(char *));
    func_005A609C(p, mode == 5 ? D_006CEA28 : D_006CEA30);
    argv[0] = p;
    p += func_0057F260(p) + 1;
    argc = 1;
    if (arglen > 0) {
        argv[1] = p;
        func_005A4724(p, args, arglen);
        while (p < argv[1] + arglen) {
            argv[argc++] = p;
            p += func_0057F260(p) + 1;
        }
    }
    argv[argc] = 0;
    m->flags &= 0xfff0;
    m->flags |= mode == 5 ? 4 : 5;
    if (m->entry != (ModuleEntry)-1) {
        moduleGp = m->gp;
        oldGp = ReadGp128();
        WriteGpPointer(moduleGp);
        rc = m->entry(1, argc, argv, m);
        RestoreGp128(oldGp);
    } else {
        rc = 1;
    }
    func_005ADB30(D_0087E180.a, D_0087E180.b);
    if (result)
        *result = rc;
    m->flags &= 0xfff0;
    switch (rc & 3) {
    case 0:
        m->flags |= 3;
        return 0x81059034;
    case 1:
        if (m->exportSize) {
            remaining = m->exportSize;
            p = m->exports;
            intr = func_005B72A8();
            while (remaining > 0) {
                rc = func_0058B278(p);
                if (rc < 0) {
                    func_005B0750(D_006CEA38, rc);
                    for (;;) {}
                }
                rc = func_0058B290(p);
                remaining -= rc;
                p += rc;
            }
            if (intr)
                func_005B72F8();
        }
        if (m->importSize)
            func_0058B2B0(m->imports, m->importSize);
        func_005ADF20(2);
        m->flags |= mode == 5 ? 6 : 7;
        return 0;
    case 2:
    default:
        m->flags |= 0x13;
        return 0x81059034;
    }
}
