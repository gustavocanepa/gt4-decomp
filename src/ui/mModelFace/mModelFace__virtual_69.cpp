#include "types.h"

struct VE { s16 delta; s16 index; s32 (*fn)(void *); };
struct Wid { char pad0[4]; VE *vtbl; };
struct Vec { f32 v[3]; f32 &operator[](int i) { return v[i]; } };
struct MModel { char pad0[0x4C]; };
struct Obj {
    char pad0[0xA0];
    MModel model;
    char padEC[0x2BC - (0xA0 + sizeof(MModel))];
    Wid *w;
    char pad2C0[0x2F0 - 0x2C0];
    Vec cur;
    Vec tgt;
    s32 flags;
};
extern "C" void mColorChipFace__noOp(Obj *, void *, int);
extern "C" void func_002BD068(Obj *, Vec *) throw();
extern "C" void func_002BD258(Obj *, Vec *) throw();
extern "C" Vec *ui__add0x3CToInput_0021A850(MModel *);

extern "C" void mModelFace__virtual_69(Obj *self, void *p1, int flag) {
    mColorChipFace__noOp(self, p1, 0);
    if (flag != 0) {
        Wid *w = self->w;
        if (w != 0) {
            VE *e = &w->vtbl[9];
            if (e->fn((char *)w + e->delta) != 0) {
                if (((self->flags >> 1) & 1) == 0) {
                    Vec *t = &self->tgt;
                    func_002BD068(self, t);
                    if (self->flags & 1) {
                        Vec *m = ui__add0x3CToInput_0021A850(&self->model);
                        bool ok = true;
                        for (int i=0; i<3; ++i) {
                            Vec *target = &self->tgt;
                            if ((*target)[i] != 0.0f) {
                                float d = self->cur[i] - (*m)[i];
                                if (d >= 0.0f) { if (!(d > 1.0f)) continue; }
                                else { if (!(d < -1.0f)) continue; }
                                ok = false;
                            }
                        }
                        if (ok) {
                            for (int i=0; i<3; ++i) {
                                Vec *target = &self->tgt;
                            if ((*target)[i] != 0.0f) {
                                    (*m)[i] = self->cur[i];
                                    (*target)[i] = 0.0f;
                                }
                            }
                            self->flags = self->flags & ~1;
                        }
                    }
                } else {
                    func_002BD258(self, &self->tgt);
                }
            }
        }
    }
}
