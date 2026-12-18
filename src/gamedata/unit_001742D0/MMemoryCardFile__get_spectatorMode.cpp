/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;
typedef s32 (*Fn)(char *);
struct Entry { s16 delta; s16 index; Fn fn; };
struct Obj { char pad[0x4c]; Entry *vt; };
struct Holder { char pad[0x10]; Obj *obj; };
extern "C" void mMemoryCardFile__initHandleFromCast(void *) throw();
extern "C" void mMemoryCardFileHandle__destroy(void *, int) throw();
extern "C" void adhoc__boxInt(void *, int);
extern "C" void HInt__dtor(void *, int);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" s32 typeInfo__GT4MC__FileGT4(char *);
extern "C" s32 typeInfo__GT4MC__File(char *);
extern "C" Obj *__dynamic_cast_2(Fn, Fn, int, char *, Fn, Obj *);
static inline s32 invoke(Obj *self) {
    Entry *e = (Entry *)((char *)self->vt + 0xa0);
    return e->fn((char *)self + e->delta);
}
extern "C" void MMemoryCardFile__get_spectatorMode(s32 *arg0) {
    s32 buf[4];
    Obj *object;
    s32 newVal, oldVal;
    mMemoryCardFile__initHandleFromCast(buf);
    Obj *base = ((Holder *)buf[0])->obj;
    object = 0;
    if (base) {
        Entry *e = base->vt;
        object = __dynamic_cast_2(e->fn, typeInfo__GT4MC__FileGT4, 0, (char *)base + e->delta, typeInfo__GT4MC__File, base);
    }
    mMemoryCardFileHandle__destroy(buf, 2);
    s32 flag;
    if (object == 0 || invoke(object) == 0) flag = 0;
    else flag = 1;
    adhoc__boxInt(buf, flag);
    if (arg0 != buf) {
        newVal = buf[0];
        if (newVal) RefCounter__retain(newVal);
        oldVal = *arg0;
        if (oldVal) RefCounter__release(oldVal);
        *arg0 = newVal;
    }
    HInt__dtor(buf, 2);
}
