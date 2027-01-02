/* Sets up and runs a short drawing sequence on the script engine's draw context (purpose unknown; inferred only from the call order):
 * when no context object exists yet it creates one with colour 0x80ffffff, then switches draw modes, optionally installs
 * drawData, and calls func_004A74B4(drawArg) between two pglMatrixMode calls (name as in the symbol table). */
#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern "C" s32 func_0047E658(void *, void *);
extern "C" void func_00473380(s32, s32);
extern "C" void func_004A1638(s32);
extern "C" void func_004AB040(s32);
extern "C" void func_00473750(s32, void *);
extern "C" void pglMatrixMode(s32);
extern "C" void func_004A74B4(s32);

struct func_00478B30_arg0 {
    char pad0[0x6E14];
    s32 unk6E14;
    char pad6E18[0x20];
    s32 unk6E38;
};
struct func_00478B30_v_s0 {
    char pad0[0x4];
    s32 unk4;
};

extern "C" void func_00478B30(s32 *self, void *drawData, s32 drawArg) {
    s32 buf0[4];
    s32 drawContext;
    if (((struct func_00478B30_arg0 *)self)->unk6E38 == 0) {
        buf0[0] = 0x80ffffff;
        func_00473380(((struct func_00478B30_arg0 *)self)->unk6E14, func_0047E658((char *)self + 0x6e18, buf0));
    }
    drawContext = ((struct func_00478B30_arg0 *)self)->unk6E14;
    func_004A1638(0x2);
    func_004AB040(0x9);
    ((struct func_00478B30_v_s0 *)drawContext)->unk4 = 0x1;
    if (drawData != 0) {
        func_00473750(((struct func_00478B30_arg0 *)self)->unk6E14, drawData);
    }
    pglMatrixMode(0x2);
    func_004A74B4(drawArg);
    pglMatrixMode(0);
}
