/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
extern char D_0069DE48[];
struct Vec { s32 pad0; s32 *begin; s32 *end; s32 *cap; };
struct Obj { char pad[8]; s32 x8; Vec *vec; };
extern "C" void RefHandle__destroy_00309378(void *, s32) throw();
extern "C" void *adhoc__allocateAligned(long, int, const char *);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" s32 adhoc__returnArgument0_003284E0(void);
extern "C" const char **HObject__tf(void);
extern "C" s32 *func_005EC5E0(s32 *, s32 *, s32 *, s32);

extern "C" Obj *func_0030A798(Obj *self, Obj *other) {
    s32 it[8];
    if (self != other) {
        adhoc__returnArgument0_003284E0();
        s32 x8 = other->x8;
        Vec *old = self->vec;
        self->x8 = x8;
        if (old) {
            it[0] = (s32)old->begin;
            s32 *p = (s32 *)it[0];
            s32 *e = old->end;
            if (p != e) {
                s32 *q = p;
                do {
                    p++;
                    RefHandle__destroy_00309378(q, 2);
                    q = p;
                } while (p != e);
            }
            s32 *b = old->begin;
            s32 sz = (old->cap - b);
            if (b)
                adhoc__deallocateAligned(b, sz * 4, 4, *HObject__tf());
            adhoc__deallocateAligned(old, 0x100, 4, D_0069DE48);
        }
        if (other->vec) {
            Vec *nv = (Vec *)adhoc__allocateAligned(0x100, 4, D_0069DE48);
            Vec *ov = other->vec;
            s32 bytes = (((s32)ov->end - (s32)ov->begin) >> 2) * 4;
            nv->begin = 0;
            nv->end = 0;
            nv->cap = 0;
            s32 *mem = (s32 *)adhoc__allocateAligned(bytes, 4, *HObject__tf());
            nv->begin = mem;
            nv->cap = (s32 *)((char *)mem + bytes);
            nv->end = mem;
            s32 *f = ov->begin;
            s32 *l = ov->end;
            it[0] = (s32)mem;
            nv->end = func_005EC5E0(f, l, mem, 0);
            self->vec = nv;
        } else {
            self->vec = 0;
        }
    }
    return self;
}
