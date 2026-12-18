/*
 * HSystemModule::Get (GT HD name): builds the script engine's System module and returns a handle
 * to it (inferred from the calls; names are guesses). It stores two lists in the module's statics
 * (HSymbol__ARGV_00317510, from the program arguments; HSymbol__LOAD_PATH_00317510 holding "."), the constants PLATFORM
 * ("playstation") and HOME (func_00316E18's path), and the functions exit, SetDebugLevel and
 * MemoryBlockDump, then applies func_00306638 with a func_00317C80 value.
 *
 * Every stack buffer is reused by hand for several objects (the module handle at 0x10, the list
 * at 0x20, the iterator and later PLATFORM's value at 0x30, ...), as retail's frame shows; the
 * handle reads go through get() before the arguments that follow are built.
 */
#include "types.h"

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct HeapName { const char *name; };
struct Str { char *p; char pad[0xC]; };
struct Slot { void *p; char pad[0xC]; };

extern Rep D_00659FA8;
extern char HSymbol__System_00317510[];
extern char D_0069E1E8[];   /* "." */
extern char D_0069E1F0[];   /* "playstation" */
extern char D_0069E200[];   /* "PLATFORM" */
extern char D_0069E210[];   /* "HOME" */
extern char D_0069E218[];   /* "exit" */
extern char D_0069E220[];   /* "SetDebugLevel" */
extern char D_0069E230[];   /* "MemoryBlockDump" */
extern char HSymbol__ARGV_00317510[];
extern char HSymbol__LOAD_PATH_00317510[];

extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n1, const char *src, s32 n2);
extern "C" HeapName *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

extern "C" void func_002ECDE0(Slot *args);
extern "C" void HModule__dynamicAssign(Slot *module, void *id);
extern "C" void adhoc__adjustArg1By0x74ToRefHandle_copyRetained(Slot *list, void *args);
extern "C" void func_00306800(void *module, void *id, Slot *value);
extern "C" void hArrayHandle__destroy(Slot *list, s32 flags);
extern "C" void hArray__allocateHandle_002EFBF0(Slot *list);
extern "C" void hString__allocateHandle(Slot *item, Str *s);
extern "C" void func_002EEEB0(Slot *it, void *list, Slot *item);
extern "C" void RefHandle__destroy_00309378(Slot *it, s32 flags);
extern "C" void hStringHandle__destroy(Slot *item, s32 flags);
extern "C" void func_00316E18(Str *path);
extern "C" void func_00306938(void *module, Str *name, Slot *value);
extern "C" void func_003068A8(void *module, Str *name, void (*fn)(void));
extern "C" void func_00317C80(Slot *x);
extern "C" void func_00306638(Slot *ret, void *module, Slot *x);
extern "C" void RefHandle__destroy_00323B60(Slot *s, s32 flags);
extern "C" void hModuleHandle__destroy(Slot *h, s32 flags);
extern "C" void hModuleHandle__copyRetained(Slot *ret, Slot *src);
extern "C" void RefHandle__destroy_002EA590(Slot *args, s32 flags);
extern "C" void adhoc__exit(void);
extern "C" void func_00316E08(void);
extern "C" void adhoc__MemoryBlockDump(void);

static inline void *get(Slot *h) { return h->p; }

static inline Rep *str_rep(Str *s) { return (Rep *)s->p - 1; }

static inline char *grab(Rep *r) {
    if (r->sel)
        return func_005C2560(r);
    ++r->ref;
    return (char *)(r + 1);
}

static inline void construct(Str *s, const char *text) {
    s->p = grab(&D_00659FA8);
    func_005C2630(s, 0, -1, text, func_0057F260(text));
}

static inline void release(Str *s) {
    Rep *q = str_rep(s);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" Slot *HSystemModule__Get(Slot *ret) {
    Slot args;
    Slot module;
    Slot list;
    Slot platform;  /* insert result, then PLATFORM's value */
    Slot item;
    Str text;
    Slot home;      /* "playstation" string, then HOME's value */
    Str name;       /* member names; HOME's path; func_00306638's result */
    Slot x;

    func_002ECDE0(&args);
    HModule__dynamicAssign(&module, HSymbol__System_00317510);
    {
        void *m = get(&module);
        adhoc__adjustArg1By0x74ToRefHandle_copyRetained(&list, args.p);
        func_00306800(m, HSymbol__ARGV_00317510, &list);
    }
    hArrayHandle__destroy(&list, 2);

    hArray__allocateHandle_002EFBF0(&list);
    {
        Slot *it = &platform;
        void *l = get(&list);
        construct(&text, D_0069E1E8);
        hString__allocateHandle(&item, &text);
        func_002EEEB0(it, l, &item);
        RefHandle__destroy_00309378(it, 2);
        hStringHandle__destroy(&item, 2);
        release(&text);
    }
    func_00306800(get(&module), HSymbol__LOAD_PATH_00317510, &list);

    construct((Str *)&home, D_0069E1F0);
    hString__allocateHandle(&platform, (Str *)&home);
    release((Str *)&home);
    func_00316E18(&name);
    hString__allocateHandle(&home, &name);
    release(&name);

    { void *m = get(&module); construct(&name, D_0069E200); func_00306938(m, &name, &platform); release(&name); }
    { void *m = get(&module); construct(&name, D_0069E210); func_00306938(m, &name, &home); release(&name); }
    { void *m = get(&module); construct(&name, D_0069E218); func_003068A8(m, &name, adhoc__exit); release(&name); }
    { void *m = get(&module); construct(&name, D_0069E220); func_003068A8(m, &name, func_00316E08); release(&name); }
    { void *m = get(&module); construct(&name, D_0069E230); func_003068A8(m, &name, adhoc__MemoryBlockDump); release(&name); }

    {
        void *m = get(&module);
        func_00317C80(&x);
        func_00306638((Slot *)&name, m, &x);
        RefHandle__destroy_00323B60((Slot *)&name, 2);
        hModuleHandle__destroy(&x, 2);
    }

    hModuleHandle__copyRetained(ret, &module);
    hStringHandle__destroy(&home, 2);
    hStringHandle__destroy(&platform, 2);
    hArrayHandle__destroy(&list, 2);
    hModuleHandle__destroy(&module, 2);
    RefHandle__destroy_002EA590(&args, 2);
    return ret;
}
