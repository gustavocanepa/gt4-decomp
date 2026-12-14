/* compiler: ee-gcc2.9-991111 */
/* liberx: handler for a call through a stub whose import was never linked.
 * Reports the caller (by module), the library and function number the stub
 * carried in $v0/$v1, dumps the general registers, then halts.
 * Note: the module lookup is passed `lib` before it is assigned; the
 * original code has the same read of an uninitialised variable. */
typedef struct {
    char pad[0x10];
    const char *name;
    unsigned short version;
} ErxLibrary;

typedef struct {
    int pad0;
    const char *name;
    int pad8;
    int id;
} ErxModule;

typedef struct {
    int pad0, pad4;
    unsigned int size;
    unsigned int base;
} ErxArea;

typedef struct {
    unsigned int w[4];
} Gpr;

extern int D_00657A80;
extern char D_006CEFE0[], D_006CF010[], D_006CF038[], D_006CF068[], D_006CF090[];
extern char D_006CF0B0[], D_006CF0F0[], D_006CF108[], D_006CF298[], D_006CF2C0[];
extern const char *D_006CF118[];

void func_005B0750(const char *fmt, ...);
ErxModule *func_005859F8(void *addr);
ErxArea *func_00584380(void *arg);

void func_0058BB18(Gpr *gpr)
{
    unsigned int ra;
    ErxLibrary *lib;
    ErxModule *mod;
    ErxArea *res;
    int i;

    func_005B0750(D_006CEFE0);
    ra = gpr[31].w[0];
    if (D_00657A80) {
        mod = func_005859F8(lib);
        if (mod) {
            if (mod->name)
                func_005B0750(D_006CF010, ra, mod->name, mod->id);
            else
                func_005B0750(D_006CF038, ra, mod->id);
        } else {
            res = func_00584380(0);
            if (ra < res->base || ra >= res->base + res->size)
                func_005B0750(D_006CF068, ra);
            else
                func_005B0750(D_006CF090, ra);
        }
    } else {
        func_005B0750(D_006CF0B0, ra);
    }
    lib = (ErxLibrary *)gpr[2].w[0];
    func_005B0750(D_006CF0F0, lib->name, lib->version);
    func_005B0750(D_006CF108, gpr[3].w[0]);
    for (i = 1; i < 32; i++)
        func_005B0750(D_006CF298, D_006CF118[i], gpr[i].w[3], gpr[i].w[2], gpr[i].w[1], gpr[i].w[0]);
    func_005B0750(D_006CF2C0);
    for (;;)
        ;
}
