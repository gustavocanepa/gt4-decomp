/* compiler: ee-gcc2.9-991111 */
#include "ee_kernel.h"
#include "erx_module.h"

extern int func_0058B2A8(char *, int, int);
extern int func_0058B268(char *);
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
extern void *func_005A48D8(void *, int, unsigned int);
extern void func_0058B1D0(Module *);
extern void func_00589A70(Module *, int);
extern struct { int a, b; } D_0087E180;
extern char D_006CE998[], D_006CE9E0[];
extern char *D_006CE9D0[];

/* Start a loaded module, registering exports and unwinding them if its entry fails. */
int func_00587F88(Module *m, char *path, int arglen, char *args, int *result)
{
    int rc, intr, remaining, argc, registrationBytes, exportBytes;
    char *p, *registrationCursor;
    char **argv;
    Gp128 oldGp;
    void *moduleGp;

    if ((m->flags & 15) != 1)
        return 0x8105902f;
    if (m->importSize) {
        rc = func_0058B2A8(m->imports, m->importSize, 0);
        if (rc < 0) {
            if ((rc & 0xffff) == 0x9037)
                rc = 0x8105902b;
            return rc;
        }
    }
    exportBytes = m->exportSize;
    if (exportBytes) {
        registrationBytes = exportBytes;
        registrationCursor = m->exports;
        intr = func_005B72A8();
        while (registrationBytes > 0) {
            unsigned short libStatus = func_0058B268(registrationCursor);
            if (libStatus == 0x9036) {
                for (p = m->exports; p < registrationCursor; p += func_0058B290(p))
                    func_0058B278(p);
                if (m->importSize)
                    func_0058B2B0(m->imports, m->importSize);
                if (intr)
                    func_005B72F8();
                return 0x81059036;
            }
            if (libStatus == 0x9039) {
                func_005B72F8();
                func_005B0750(D_006CE998);
                for (;;) {}
            }
            rc = func_0058B290(registrationCursor);
            registrationBytes -= rc;
            registrationCursor += rc;
        }
        func_005ADF20(2);
        if (intr)
            func_005B72F8();
    }
    argc = 1;
    p = args;
    while (p < args + arglen) {
        ++argc;
        p += func_0057F260(p) + 1;
    }
    p = __builtin_alloca(arglen + func_0057F260(path) + 1);
    argv = __builtin_alloca((argc + 1) * sizeof(char *));
    func_005A609C(p, path);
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
    m->flags = (m->flags & 0xfff0) | 2;
    if (m->entry != (ModuleEntry)-1) {
        moduleGp = m->gp;
        oldGp = ReadGp128();
        WriteGpPointer(moduleGp);
        rc = m->entry(0, argc, argv, m);
        RestoreGp128(oldGp);
    } else {
        rc = 2;
    }
    func_005ADB30(D_0087E180.a, D_0087E180.b);
    if (result)
        *result = rc;
    m->flags &= 0xfff0;
    switch (rc & 3) {
    case 0: m->flags |= 3; break;
    case 2: m->flags |= 0x13; break;
    case 1:
    default:
        if (m->entry != (ModuleEntry)-1) {
            moduleGp = m->gp;
            oldGp = ReadGp128();
            WriteGpPointer(moduleGp);
            m->entry(1, 1, D_006CE9D0, m);
            RestoreGp128(oldGp);
        }
        intr = func_005B72A8();
        if (m->exportSize) {
            remaining = m->exportSize;
            p = m->exports;
            while (remaining > 0) {
                rc = func_0058B278(p);
                if (rc < 0) {
                    func_005B0750(D_006CE9E0, rc);
                    for (;;) {}
                }
                rc = func_0058B290(p);
                remaining -= rc;
                p += rc;
            }
        }
        if (m->importSize)
            func_0058B2B0(m->imports, m->importSize);
        if (m->flags & 64) {
            func_005A48D8(m->base, 0x4d, m->textSize);
            func_005A48D8(m->base + m->textSize, 0xff, m->dataSize + m->bssSize);
        }
        func_0058B1D0(m);
        func_00589A70(m, m->flags);
        if (intr)
            func_005B72F8();
        break;
    }
    return 0;
}
