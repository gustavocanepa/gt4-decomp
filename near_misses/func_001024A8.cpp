/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 14 of 80 instructions differ: `li 2` is set too early at the head of the switch (4), and two
   loads of the second triple come before the first stores (10). Not part of the build. */
#include "types.h"

/*
 * Reads the current controller state into out: both short triples are cleared, then, if the
 * device object D_006182D0 exists and reports itself active, its state is fetched. Kind 1 copies
 * the two axis triples remapped with sign flips; kind 2 copies them directly, with -0x8000 in the
 * first axis clamped to 0x7FFF. Other kinds leave out zeroed.
 */

struct Vec3i { s32 x, y, z; };

struct Vec3s {
    short x, y, z;
    void set(s32 a, s32 b, s32 c) { x = a; y = b; z = c; }
};

struct PadState {
    s32 kind;
    s32 pad4[2];
    Vec3i a;
    Vec3i b;
    s32 pad24[3];
};

struct Entry0 { short delta, index; s32 (*fn)(void *); };
struct Entry1 { short delta, index; PadState (*fn)(void *); };
struct Vt { char head[0x18]; Entry0 active; Entry1 read; };
struct Obj { char p[0x60]; Vt *vt; };

struct Out { Vec3s a; Vec3s b; };

extern Obj *D_006182D0;

extern "C" void func_001024A8(Out *out) {
    out->a.x = out->a.y = out->a.z = 0;
    out->b.x = out->b.y = out->b.z = 0;
    if (D_006182D0 == 0) return;
    Entry0 *e = &D_006182D0->vt->active;
    if (e->fn((char *)D_006182D0 + e->delta) == 0) return;
    Entry1 *r = &D_006182D0->vt->read;
    const PadState s = r->fn((char *)D_006182D0 + r->delta);
    s32 value, axis, x, y;
    switch (s.kind) {
    case 1:
        value = s.a.y;
        out->a.x = value;
        axis = s.a.z;
        value = -axis;
        out->a.y = value;
        axis = s.a.x;
        value = -axis;
        out->a.z = value;
        x = -s.b.y;
        y = -s.b.x;
        axis = s.b.z;
        out->b.x = x;
        out->b.y = y;
        out->b.z = -axis;
        break;
    case 2:
        out->a.x = s.a.x;
        if (out->a.x == -0x8000) out->a.x = 0x7FFF;
        out->a.y = s.a.y;
        out->a.z = s.a.z;
        out->b.x = s.b.x;
        out->b.y = s.b.y;
        out->b.z = s.b.z;
        break;
    }
}
