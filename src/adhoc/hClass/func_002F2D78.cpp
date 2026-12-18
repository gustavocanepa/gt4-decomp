/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;
struct Obj { char pad0[4]; char *vtbl; };
struct Hold { Obj *p; s32 pad[3]; };
struct VE { s16 delta; s16 index; void (*fn)(void *, void *, s32, s32); };

static inline bool present(Hold *p) { return p->p != 0; }
extern char HSymbol__special_new_002F3AA0[];
extern "C" void hClass__initHandleFromCast(Hold *, void *) throw();
extern "C" void hClassHandle__destroy(Hold *, s32) throw();
extern "C" void *adhoc__returnArgument0_002F3A48(void *);
extern "C" void *adhoc__readWordAt0x34(void *);
extern "C" void *adhoc__readWordAt0x2C(void *);
extern "C" void RefHandle__initEmpty_0030BB18(Hold *);
extern "C" void func_003069F8(void *, Hold *, char *);
extern "C" void RefHandle__destroy_00309378(Hold *, s32);
extern "C" void adhoc__writeWordAt0x8(void *, void *);

extern "C" void func_002F2D78(void **a0, void *a1_unused, void *a2) {
    Hold h;
    hClass__initHandleFromCast(&h, a2);
    void *s0 = adhoc__returnArgument0_002F3A48(h.p);
    if (s0 != 0) do {
        if (adhoc__readWordAt0x34(s0) != 0) {
            Hold u;
            Hold *pu = &u;
            RefHandle__initEmpty_0030BB18(pu);
            func_003069F8(s0, pu, HSymbol__special_new_002F3AA0);
            if (present(pu)) {
                VE *e = (VE *)(pu->p->vtbl + 0xA8);
                e->fn((char *)pu->p + e->delta, a0, 0, 0);
            }
            RefHandle__destroy_00309378(pu, 2);
            break;
        }
        s0 = adhoc__readWordAt0x2C(s0);
    } while (s0 != 0);
    void *t = *a0;
    adhoc__writeWordAt0x8(t, adhoc__returnArgument0_002F3A48(h.p));
    hClassHandle__destroy(&h, 2);
}
