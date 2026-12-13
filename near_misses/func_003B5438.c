/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (duplicated per-case stores; Base *b re-read alias of vm; hand-built vtable calls). Rewritten naturally it is 145 of 324 instructions off. Not part of the build. */
/* Picks an item for a race car from per-kind tables of three entries.
 * The tables are function-local statics with dynamic initializers in the original C++
 * (guard word, brace initializer built in a stack temporary, guard set, block copy);
 * they are written out here as externs with explicit guards. */
typedef struct VEntry { short delta, index; void *fn; } VEntry;
typedef struct Info { unsigned char b0, b1, kind, flag; } Info;
typedef struct Base { char pad[8]; VEntry *vt; } Base;
typedef struct Model {
    char pad[8]; VEntry *vt;
    char pad2[0x5E0 - 0xC]; int f5E0;
    char pad3[0x1670 - 0x5E4]; int f1670; int f1674;
} Model;
typedef struct CarEntry { char pad[0x14]; int f14; char pad2[0x2880 - 0x18]; Base *vm; } CarEntry;
typedef struct Triple { int a, b, c; } Triple;

extern char RaceCarModel__tf[], VehicleModel__tf[];
extern void *__dynamic_cast_2(void *, void *, int, void *, void *, void *);
extern int func_0038FE30(Model *, int);

extern int D_006219C8, D_006219CC, D_006219D0, D_006219D4, D_006219D8, D_006219DC, D_006219E0, D_006219E4;
extern int D_006219E8, D_006219EC, D_006219F0, D_006219F4, D_006219F8, D_006219FC;
extern int D_00621A00, D_00621A04, D_00621A08, D_00621A0C, D_00621A10, D_00621A14;
extern Triple D_008453C0, D_008453D0, D_008453E0, D_008453F0, D_00845400, D_00845410, D_00845420, D_00845430;

void func_003B5438(CarEntry *self, int count, int flag, int type) {
    int *tbl;
    int extra;
    Model *m;
    Base *vm;
    VEntry *e;
    Info *info;
    int sel;
    int item;

    if (!D_006219C8) { D_008453C0 = (Triple){ D_006219EC, D_006219E8, D_006219F0 }; D_006219C8 = 1; }
    if (!D_006219CC) { D_008453D0 = (Triple){ D_006219F4, D_006219F4, D_006219F4 }; D_006219CC = 1; }
    if (!D_006219D0) { D_008453E0 = (Triple){ D_00621A08, D_00621A08, D_00621A08 }; D_006219D0 = 1; }
    if (!D_006219D4) { D_008453F0 = (Triple){ D_006219F8, D_006219F8, D_006219F8 }; D_006219D4 = 1; }
    if (!D_006219D8) { D_00845400 = (Triple){ D_00621A04, D_00621A04, D_00621A04 }; D_006219D8 = 1; }
    if (!D_006219DC) { D_00845410 = (Triple){ D_00621A0C, D_00621A0C, D_00621A0C }; D_006219DC = 1; }
    if (!D_006219E0) { D_00845420 = (Triple){ D_006219FC, D_006219FC, D_006219FC }; D_006219E0 = 1; }
    if (!D_006219E4) { D_00845430 = (Triple){ D_00621A00, D_00621A00, D_00621A00 }; D_006219E4 = 1; }

    tbl = 0;
    extra = 0;
    m = 0;
    vm = self->vm;
    if (vm) {
        VEntry *vt = vm->vt;
        m = (Model *)__dynamic_cast_2(vt->fn, RaceCarModel__tf, 0, (char *)vm + vt->delta, VehicleModel__tf, vm);
    }
    if (!m) return;
    e = (VEntry *)((char *)m->vt + 0x50);
    info = ((Info *(*)(char *))e->fn)((char *)m + e->delta);
    sel = info->flag && count < 3;
    if (func_0038FE30(m, sel)) {
        m->f1674 = sel;
        m->f1670 = 1;
    } else {
        int k = info->kind;
        if (k == 1) { m->f1670 = 1; m->f1674 = sel; tbl = &D_008453C0.a; }
        else if (k == 2) { m->f1670 = 1; m->f1674 = sel; tbl = &D_008453D0.a; }
        else if (k == 5) { m->f1670 = 1; m->f1674 = sel; tbl = &D_00845420.a; }
        else if (k == 6) { m->f1670 = 1; m->f1674 = sel; tbl = &D_00845430.a; }
        else if (k == 7) { m->f1670 = 1; m->f1674 = sel; tbl = &D_00845420.a; }
        else if (k == 10) { m->f1670 = 1; m->f1674 = sel; tbl = &D_00845400.a; }
        else if (k == 14) {
            if (sel) { tbl = &D_00845410.a; extra = D_00621A10; }
            else tbl = &D_008453E0.a;
            m->f1670 = 1; m->f1674 = sel;
        } else if (k == 15) {
            if (sel) tbl = &D_008453F0.a;
            else tbl = &D_00845400.a;
            m->f1670 = 1; m->f1674 = sel;
        } else { m->f1670 = 0; m->f1674 = 0; }
    }
    if (!m->f1670 || !tbl) return;
    if (m->f5E0) item = 0;
    else {
        int idx;
        if (type >= 0) idx = type % 3;
        else if (flag) { idx = D_00621A14; D_00621A14 = (idx + 1) % 3; }
        else idx = self->f14 % 3;
        item = tbl[idx];
    }
    if (item) {
        Base *b = self->vm;
        VEntry *f = (VEntry *)((char *)b->vt + 0x68);
        ((void (*)(char *, int, int))f->fn)((char *)b + f->delta, item, extra);
    }
}
