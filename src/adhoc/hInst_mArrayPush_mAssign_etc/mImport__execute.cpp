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

extern "C" void RefHandle__initEmpty_0030BB18(void *);
extern "C" void func_00321EC8(void *, void *, void *);
extern "C" void RefHandle__initEmpty_00306E80(void *);
extern "C" s32 hModule__tryAssignHandle(void *, void *);
extern "C" s32 adhoc__readWordAt0x20_00322060(void *);
extern "C" void func_00305DF8(s32, void *, void *);
extern "C" void hModuleHandle__destroy(void *, s32);
extern "C" void RefHandle__destroy_00309378(void *, s32);

/* Layout backed by mImport__read.cpp and config/class_layout.json (size 0x1C):
 *   0x00: ref_count
 *   0x04: vtable (mImport)
 *   0x08: path (HScopePath at 0x08..0x17)
 *   0x18: sym_id / target symbol ID (0x18)
 */
struct mImportLayout {
    void *ref_count;
    void *vtable;
    char path[0x10];
    s32 sym_id;
};

extern "C" void mImport__execute(mImportLayout *self, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    RefHandle__initEmpty_0030BB18(buf0);
    func_00321EC8(arg1, buf0, self->path);
    p_s1 = buf1;
    RefHandle__initEmpty_00306E80(p_s1);
    if (hModule__tryAssignHandle(p_s1, buf0) != 0) {
        func_00305DF8(adhoc__readWordAt0x20_00322060(arg1), p_s1, &self->sym_id);
    }
    hModuleHandle__destroy(p_s1, 0x2);
    RefHandle__destroy_00309378(buf0, 0x2);
}
