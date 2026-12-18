#include "gt4/hThreadGroup.h"
typedef int s32;

extern void *hThreadGroup__vtable;
extern "C" void func_005F1AE0(void *);
extern "C" void *func_005F1BC0(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const void *);
extern "C" void hThreadHandle__destroy(void *, s32);
extern "C" void hObject__dtor(void *, s32);
/* Layout backed by config/class_layout.json (size 0x1C) and hThreadGroup__construct.cpp:
 *   0x00: ref_count
 *   0x04: vtable (hThreadGroup)
 *   0x08..0x0F: base words
 *   0x10: alloc
 *   0x14: list
 */
struct hThreadGroupNodeHolder {
    void *pad0;
    void *node;
};

struct hThreadGroupDestruct {
    void *ref_count;
    void *vtable;
    s32 base_words[2];
    s32 alloc;
    hThreadGroupNodeHolder list;
};

static inline void member_0(hThreadGroupNodeHolder *m) {
    func_005F1AE0(m);
    void *p0 = m->node;
    void *r1 = func_005F1BC0();
    adhoc__deallocateAligned(p0, 0xc, 0x4, *(void **)(r1));
}

extern "C" void hThreadGroup__dtor(hThreadGroupDestruct *self, s32 deleteFlags) {
    self->vtable = &hThreadGroup__vtable;
    member_0(&self->list);
    hThreadHandle__destroy(&self->alloc, 0x2);
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x1c, 0x4, "RefCounter");
    }
}
