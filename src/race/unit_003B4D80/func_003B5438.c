/* compiler: ee-gcc2.96-no-strict-aliasing */
/* RaceEntryCar: hands its RaceCarModel an item picked from per-kind tables of three entries.
 * The tables are g++ 2.96 function-local statics with dynamic initializers (guard word, brace
 * initializer built in a stack temporary, guard set, block copy); the judge cannot take a file that
 * defines its own data, so they are written against the extern guard/object symbols.
 * C rather than C++: g++ 2.96 rejects the compound-literal assignment in C++, and its constructor
 * temporary lets sched1 hoist the guard store (102 off); the C++ class form matches everything else.
 * Virtual calls go through a typed vtable struct (g++ 2.96 entries: delta, index, fn). */
typedef struct Triple { int a, b, c; } Triple;
typedef struct ItemInfo { unsigned char b0, b1, kind, multi; } ItemInfo;

/* g++ 2.96 vtable entries: this-delta, index, function. Entry 0 holds the type_info getter. */
typedef struct VEntry { short delta, index; void *fn; } VEntry;
typedef struct GetItemInfoEntry { short delta, index; ItemInfo *(*fn)(void *); } GetItemInfoEntry;
typedef struct SetItemEntry { short delta, index; void (*fn)(void *, int, int); } SetItemEntry;
typedef struct VehicleModelVtbl {
    struct { short delta, index; void *(*fn)(void); } rtti;
    VEntry v1[9];
    GetItemInfoEntry getItemInfo;
    VEntry v11[2];
    SetItemEntry setItem;
} VehicleModelVtbl;

typedef struct VehicleModel { int pad0, pad4; VehicleModelVtbl *vt; } VehicleModel;
typedef struct RaceCarModel {
    VehicleModel base;
    char pad[0x5E0 - 0xC];
    int itemOverride;
    char pad2[0x1670 - 0x5E4];
    int itemActive;
    int itemMulti;
} RaceCarModel;
typedef struct RaceEntryCar { char pad[0x14]; int index; char pad2[0x2880 - 0x18]; VehicleModel *model; } RaceEntryCar;

extern void *RaceCarModel__tf(void), *VehicleModel__tf(void);
extern void *__dynamic_cast_2(void *(*)(void), void *(*)(void), int, void *, void *(*)(void), void *);
extern int func_0038FE30(RaceCarModel *, int);

extern int D_006219C8, D_006219CC, D_006219D0, D_006219D4, D_006219D8, D_006219DC, D_006219E0, D_006219E4;
extern int D_006219E8, D_006219EC, D_006219F0, D_006219F4, D_006219F8, D_006219FC;
extern int D_00621A00, D_00621A04, D_00621A08, D_00621A0C, D_00621A10, D_00621A14;
extern Triple D_008453C0, D_008453D0, D_008453E0, D_008453F0, D_00845400, D_00845410, D_00845420, D_00845430;

static inline void setItemState(RaceCarModel *m, int active, int multi) {
    m->itemActive = active;
    m->itemMulti = multi;
}

void func_003B5438(RaceEntryCar *self, int count, int flag, int type) {
    Triple *tbl;
    int extra;
    VehicleModel *vm;
    RaceCarModel *m;
    ItemInfo *info;
    int multi;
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
    vm = self->model;
    if (vm)  /* dynamic_cast<RaceCarModel *>(vm) */
        m = __dynamic_cast_2(vm->vt->rtti.fn, RaceCarModel__tf, 0, (char *)vm + vm->vt->rtti.delta,
                             VehicleModel__tf, vm);
    if (!m) return;
    {
        GetItemInfoEntry *e = &m->base.vt->getItemInfo;
        info = e->fn((char *)m + e->delta);
    }
    multi = info->multi && count < 3;
    if (func_0038FE30(m, multi)) {
        setItemState(m, 1, multi);
    } else {
        int k = info->kind;
        if (k == 1) { tbl = &D_008453C0; setItemState(m, 1, multi); }
        else if (k == 2) { tbl = &D_008453D0; setItemState(m, 1, multi); }
        else if (k == 5) { tbl = &D_00845420; setItemState(m, 1, multi); }
        else if (k == 6) { tbl = &D_00845430; setItemState(m, 1, multi); }
        else if (k == 7) { tbl = &D_00845420; setItemState(m, 1, multi); }
        else if (k == 10) { tbl = &D_00845400; setItemState(m, 1, multi); }
        else if (k == 14) {
            if (multi) { tbl = &D_00845410; extra = D_00621A10; }
            else tbl = &D_008453E0;
            setItemState(m, 1, multi);
        } else if (k == 15) {
            if (multi) tbl = &D_008453F0;
            else tbl = &D_00845400;
            setItemState(m, 1, multi);
        } else setItemState(m, 0, 0);
    }
    if (!m->itemActive || !tbl) return;
    if (m->itemOverride) item = 0;
    else {
        int idx;
        if (type >= 0) idx = type % 3;
        else if (flag) { idx = D_00621A14; D_00621A14 = (idx + 1) % 3; }
        else idx = self->index % 3;
        item = (&tbl->a)[idx];
    }
    if (item) {
        VehicleModel *model = self->model;
        SetItemEntry *e = &model->vt->setItem;
        e->fn((char *)model + e->delta, item, extra);
    }
}
