/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct S00659988 { const char *name; };

extern char D_00698E18[];

extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

struct String {
    char *p;
    String(const String &);
    Rep *rep() const { return (Rep *)p - 1; }
    static char *data(Rep *r) { return (char *)(r + 1); }
    s32 length() const { return rep()->len; }
    void terminate() const { data(rep())[length()] = 0; }
    const char *c_str() const {
        if (length() == 0) return D_00698E18;
        terminate();
        return data(rep());
    }
    ~String() {
        Rep *q = rep();
        if (--q->ref == 0) { s32 size = q->cap + 0x10; adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name); }
    }
};

struct Stream {
    void start(const char *name, const char *path, s32 channel, s32 loop, f32 volume) __asm__("func_0023FAB8");
};
struct StreamRef {
    Stream *p;
    StreamRef(const StreamRef &);
    ~StreamRef() __asm__("func_0023DDF0");
    Stream *operator->() const { return p; }
};
StreamRef stream_of(void *) __asm__("func_0023DE48");

struct VEntry { s16 delta; s16 index; void *fn; };
struct Value {
    char pad0[4];
    VEntry *vtbl;
    String toString() {
        VEntry *e = &vtbl[3];
        return ((String (*)(void *))e->fn)((char *)this + e->delta);
    }
    s32 toInt() {
        VEntry *e = &vtbl[11];
        return ((s32 (*)(void *))e->fn)((char *)this + e->delta);
    }
    f32 toFloat() {
        VEntry *e = &vtbl[12];
        return ((f32 (*)(void *))e->fn)((char *)this + e->delta);
    }
};

static inline const char *text_of(Value *v) { return v->toString().c_str(); }

extern "C" void MSound__startStreamEx(void *self, void *arg1, s32 argc, Value **argv) {
    f32 volume = 1.0f;
    s32 channel = -1;
    s32 loop = 0;
    const char *path = 0;
    const char *name = 0;

    switch (argc) {
    case 5:
        volume = argv[4]->toFloat();
    case 4:
        loop = argv[3]->toInt() != 0;
    case 3:
        channel = argv[2]->toInt();
    case 2:
        path = text_of(argv[1]);
        name = text_of(argv[0]);
        stream_of(arg1)->start(name, path, channel, loop, volume);
    }
}
