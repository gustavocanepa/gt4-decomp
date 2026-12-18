/* dynamic_cast<T *>(self->obj) written out as gcc 2.96's func_005C0F40 call (__dynamic_cast_2),
   as in hFileIO__tryAssignHandle: the type-info functions are typeInfo__PDISTD__FileInternalStreamDefault (target) and typeInfo__PDISTD__FileInternalStream (source). */
struct VEntry {
    short delta;
    short pad2;
    void *tf;
};

struct Base {
    char pad0[0x20];
    VEntry *vtbl;
};

struct Obj {
    char pad0[0x4C];
    Base *obj;
};

extern "C" void typeInfo__PDISTD__FileInternalStreamDefault(void);
extern "C" void typeInfo__PDISTD__FileInternalStream(void);
extern "C" void *__dynamic_cast_2(void *tf, void (*target)(void), int require_public, void *address,
                               void (*source)(void), void *subptr);
extern "C" void func_004AFD50(void *p);

extern "C" void func_004AD168(Obj *self) {
    void *p = 0;
    Base *b = self->obj;
    if (b) {
        VEntry *e = b->vtbl;
        p = __dynamic_cast_2(e->tf, typeInfo__PDISTD__FileInternalStreamDefault, 0, (char *)b + e->delta, typeInfo__PDISTD__FileInternalStream, b);
    }
    if (p)
        func_004AFD50(p);
}
