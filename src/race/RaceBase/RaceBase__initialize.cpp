/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"
#define FIELD_OFFSET(T, M) ((unsigned long)&((T *)0)->M)
// Partial object layouts: unknown members are named by offset.
struct RaceBase;
// EE-GCC 2.96 vtable entries contain a signed receiver adjustment and code pointer.
struct VEntry {
    s16 delta, index;
    void *fn;
};
// Database lookup copies three 64-bit words; the accessor reads byte +0x14.
struct CarNameInfo {
    char pad00[0x14];
    u8 level;
    char pad15[3];
} __attribute__((aligned(8)));
struct CarModel {
    char pad00[8];
    VEntry *vt;
};
struct CarEntry {
    char pad00[0x20];
    s64 code;
    char pad28[0x2880-0x28];
    CarModel *model;
    char pad2884[0x2900-0x2884];
    char sound[0x345c-0x2900];
    int type;
};
struct Entries {
    int count;
    int field4;
    CarEntry **list;
};
struct Course {
    char pad[0x10];
    u32 flags;
};
struct CourseLink {
    char pad[0x80];
    Course *course;
};
struct Resources {
    char pad[4];
    CourseLink *link;
};
struct Organization {
    char pad[0x60];
    Entries *cars;
    char pad64[0xc];
    void *raceSpec;
    char pad74[4];
    u64 id;
    Resources *resources;
    RaceBase *race;
    char pad88[0x2c];
    int fieldB4;
    char padB8[0x24];
    int flagDC, flagE0;
    char padE4[0xc];
    int flagF0;
};
struct Dynamics {
    char pad[0xF8A0];
    int count;
    char padF8A4[0x10140-0xF8A4];
    VEntry *vt;
};
struct RaceBase {
    char pad00[0x64];
    VEntry *vt;
    char pad68[4];
    Organization *org;
    Dynamics *dyn;
    Organization **orgSlot; // First member of the race binding object at +0x74.
    char pad78[0xCC8-0x78];
    unsigned mode;
    char padCCC[0x14];
    int fieldCE0;
    char padCE4[0x30]; // Signal synchronization object; both readers lock it.
    // Provisional volatile signal mailboxes, consistent with the lock/wakeup path.
    volatile int pendingSignalD14;
    volatile int signalD18;
    char padD1C[0xC];
    int replayFrame;
    int replayFrameLimit;
    float elapsedTime, frameInterval;
    int fieldD38;
    float fieldD3C;
    int fieldD40, fieldD44, fieldD48, fieldD4C, fieldD50, fieldD54, fieldD58, fieldD5C;
};
// Validate the recovered partial layouts with the target compiler ABI.
typedef char LayoutCheck0[(sizeof(VEntry) == 0x8) ? 1 : -1];
typedef char LayoutCheck1[(FIELD_OFFSET(VEntry, fn) == 0x4) ? 1 : -1];
typedef char LayoutCheck2[(sizeof(CarNameInfo) == 0x18) ? 1 : -1];
typedef char LayoutCheck3[(FIELD_OFFSET(CarNameInfo, level) == 0x14) ? 1 : -1];
typedef char LayoutCheck4[(FIELD_OFFSET(CarModel, vt) == 0x8) ? 1 : -1];
typedef char LayoutCheck5[(FIELD_OFFSET(CarEntry, code) == 0x20) ? 1 : -1];
typedef char LayoutCheck6[(FIELD_OFFSET(CarEntry, model) == 0x2880) ? 1 : -1];
typedef char LayoutCheck7[(FIELD_OFFSET(CarEntry, sound) == 0x2900) ? 1 : -1];
typedef char LayoutCheck8[(FIELD_OFFSET(CarEntry, type) == 0x345C) ? 1 : -1];
typedef char LayoutCheck9[(FIELD_OFFSET(Entries, list) == 0x8) ? 1 : -1];
typedef char LayoutCheck10[(FIELD_OFFSET(Course, flags) == 0x10) ? 1 : -1];
typedef char LayoutCheck11[(FIELD_OFFSET(CourseLink, course) == 0x80) ? 1 : -1];
typedef char LayoutCheck12[(FIELD_OFFSET(Resources, link) == 0x4) ? 1 : -1];
typedef char LayoutCheck13[(FIELD_OFFSET(Organization, cars) == 0x60) ? 1 : -1];
typedef char LayoutCheck14[(FIELD_OFFSET(Organization, raceSpec) == 0x70) ? 1 : -1];
typedef char LayoutCheck15[(FIELD_OFFSET(Organization, id) == 0x78) ? 1 : -1];
typedef char LayoutCheck16[(FIELD_OFFSET(Organization, resources) == 0x80) ? 1 : -1];
typedef char LayoutCheck17[(FIELD_OFFSET(Organization, race) == 0x84) ? 1 : -1];
typedef char LayoutCheck18[(FIELD_OFFSET(Organization, fieldB4) == 0xB4) ? 1 : -1];
typedef char LayoutCheck19[(FIELD_OFFSET(Organization, flagDC) == 0xDC) ? 1 : -1];
typedef char LayoutCheck20[(FIELD_OFFSET(Organization, flagE0) == 0xE0) ? 1 : -1];
typedef char LayoutCheck21[(FIELD_OFFSET(Organization, flagF0) == 0xF0) ? 1 : -1];
typedef char LayoutCheck22[(FIELD_OFFSET(Dynamics, count) == 0xF8A0) ? 1 : -1];
typedef char LayoutCheck23[(FIELD_OFFSET(Dynamics, vt) == 0x10140) ? 1 : -1];
typedef char LayoutCheck24[(FIELD_OFFSET(RaceBase, vt) == 0x64) ? 1 : -1];
typedef char LayoutCheck25[(FIELD_OFFSET(RaceBase, org) == 0x6C) ? 1 : -1];
typedef char LayoutCheck26[(FIELD_OFFSET(RaceBase, dyn) == 0x70) ? 1 : -1];
typedef char LayoutCheck27[(FIELD_OFFSET(RaceBase, orgSlot) == 0x74) ? 1 : -1];
typedef char LayoutCheck28[(FIELD_OFFSET(RaceBase, mode) == 0xCC8) ? 1 : -1];
typedef char LayoutCheck29[(FIELD_OFFSET(RaceBase, fieldCE0) == 0xCE0) ? 1 : -1];
typedef char LayoutCheck30[(FIELD_OFFSET(RaceBase, pendingSignalD14) == 0xD14) ? 1 : -1];
typedef char LayoutCheck31[(FIELD_OFFSET(RaceBase, signalD18) == 0xD18) ? 1 : -1];
typedef char LayoutCheck32[(FIELD_OFFSET(RaceBase, replayFrame) == 0xD28) ? 1 : -1];
typedef char LayoutCheck33[(FIELD_OFFSET(RaceBase, replayFrameLimit) == 0xD2C) ? 1 : -1];
typedef char LayoutCheck34[(FIELD_OFFSET(RaceBase, elapsedTime) == 0xD30) ? 1 : -1];
typedef char LayoutCheck35[(FIELD_OFFSET(RaceBase, frameInterval) == 0xD34) ? 1 : -1];
typedef char LayoutCheck36[(FIELD_OFFSET(RaceBase, fieldD5C) == 0xD5C) ? 1 : -1];
template<class R>
static inline R query(void *p, VEntry *vt, int off) {
    VEntry *e = vt + off / 8;
    return ((R (*)(void *))e->fn)((char *)p + e->delta);
}
static inline void action(void *p, VEntry *vt, int off) {
    VEntry *e = vt + off / 8;
    ((void (*)(void *))e->fn)((char *)p + e->delta);
}
template<class R, class A>
static inline R call1(void *p, VEntry *vt, int off, A a) {
    VEntry *e = vt + off / 8;
    return ((R (*)(void *, A))e->fn)((char *)p + e->delta, a);
}
static inline CarEntry *entry(Organization *org, int i) {
    return org->cars->list[i];
}
static inline void enableInputIdle(RaceBase *self) {
    action(self, self->vt, 0xA0);
}
static inline bool mustUseClosedModel(RaceBase *self) {
    return query<int>(self, self->vt, 0xC8)!=0;
}
static inline int getDefaultCarModelType(RaceBase *self) {
    return query<int>(self, self->vt, 0x1A0);
}
static inline void initializeDynamicsConductor(RaceBase *self) {
    action(self, self->vt, 0x138);
}
static inline void changeEntryCarTire(RaceBase *self) {
    action(self, self->vt, 0x2E0);
}
static inline void *getCommonInput(RaceBase *self) {
    return query<void*>(self, self->vt, 0x230);
}
static inline char *getInput(RaceBase *self, int index) {
    return call1<char*, int>(self, self->vt, 0x240, index);
}
extern "C" {
    extern float RaceCarSound__visual_volume_, RaceCarSound__external_volume_;
    extern const char *D_0061870C;
    int race__readWordAt0x0Via0x48OrZero(void *);
    void *func_0034C190(Dynamics *, int);
    void func_0034D418(Dynamics *, Organization *);
    int race__readWordAt0xCBF0(Dynamics *);
    void RaceBase__setRunMode(RaceBase *, int);
    void RaceBase__setVisual(RaceBase *, int);
    void RaceBase__setPause(RaceBase *, int);
    void func_00391A60();
    void func_00391CA8();
    void func_00391D28();
    void func_00391D98(float);
    void RaceCarSound__setDive(int);
    void RaceCarSound__setNarration(int);
    void func_003921A8(void *);
    void func_003922B0(int);
    void func_00394D48(Resources *);
    void func_00394ED8(Resources *, u64);
    void func_00395078(Resources *, u64);
    void func_00397C38(Course *);
    void func_003B4D80(CarEntry *);
    void func_003B4E88(CarEntry *, int);
    void func_003B5358(CarEntry *, int, int);
    void func_003B53D8(CarEntry *);
    void func_003B5438(CarEntry *, int, int, int);
    void func_003B5988(CarEntry *, int);
    void func_003B5C08(CarEntry *, Organization *);
    void func_003B5CA0(CarEntry *);
    void func_003B5D00(CarEntry *);
    void func_003B5D90(CarEntry *);
    void func_003B6AE8(CarEntry *, void *);
    void func_003C0190(Organization *);
    void Serialize__setOrganization(Organization *);
    void race__clearWordAt0x198(void *);
    s64 race__readDoublewordAt0x0(s64 *);
    int SPEC_DATABASE__RaceSpec__getCourseType(void *);
    int func_00447CA0(s64, char *);
    int func_00448820(s64, CarNameInfo *);
    u8 race__readU8At0x14(CarNameInfo *);
    void race__passAddress0x8463B0AsArg0();
    void func_00462E18();
    int func_0057F238(const char *, const char *);
}
extern "C" void RaceBase__initialize(RaceBase *self, int mode) {
    self->pendingSignalD14 = 0;
    self->replayFrameLimit = 0x7fffffff;
    self->fieldCE0 = 0;
    self->signalD18 = 0;
    self->replayFrame = 0;
    float zero = 0.0f;
    self->elapsedTime = zero;
    if (self->mode<2) enableInputIdle(self);
    else self->frameInterval = zero;
    Organization *org = self->org;
    self->fieldD3C = 1.0f;
    self->fieldD38 = 0;
    self->fieldD40 = 0;
    self->fieldD44 = 0;
    self->fieldD4C = 0;
    self->fieldD50 = 0;
    self->fieldD54 = 0;
    self->fieldD58 = 0;
    self->fieldD5C = 0;

    // Bind the organization and initialize input and dynamics.
    Serialize__setOrganization(org);
    *self->orgSlot = org;
    RaceBase__setRunMode(self, mode);
    RaceBase__setVisual(self, org->flagE0!=0||org->flagDC!=0);
    RaceBase__setPause(self, 0);
    func_003C0190(org);
    org->race = self;
    race__clearWordAt0x198(getCommonInput(self));
    func_0034D418(self->dyn, org);
    changeEntryCarTire(self);
    int count = org->cars->count;
    self->dyn->count = count;
    int i = 0;
    for (; i<count; i++) {
        CarEntry *car = entry(org, i);
        func_003B6AE8(car, func_0034C190(self->dyn, i));
        func_003B4D80(car);
        func_003B4E88(car, self->mode>=2||org->flagF0!=0||org->flagDC!=0);
    }

    // Load course resources and select the model configuration for each entry.
    int soundMode = 2;
    func_00394ED8(org->resources, org->id);
    func_00395078(org->resources, org->id);
    u32 flags = self->org->resources->link->course->flags;
    if (!(flags & 0x80000)) {
        if (flags & 0x8000) soundMode = 1;
        else soundMode = 0;
    }
    // Lifetime-extended query result; EE-GCC stores this local at sp+0.
    const int &modelMode = getDefaultCarModelType(self);
    for (i = 0; i<count; i++) {
        CarEntry *car = entry(org, i);
        CarNameInfo info;
        char name[64];
        func_00448820(race__readDoublewordAt0x0(&car->code), &info);
        int level = race__readU8At0x14(&info);
        bool special = SPEC_DATABASE__RaceSpec__getCourseType(org->raceSpec)==2;
        func_00447CA0(race__readDoublewordAt0x0(&car->code), name);
        bool named = func_0057F238(name, D_0061870C)==0;
        bool enabled;
        if (mustUseClosedModel(self)) enabled = level>=2;
        else enabled = level>=2||(!special&&level!=0&&count<3);
        CarModel *model = car->model;
        call1<void, int>(model, model->vt, 0x158, named?1:soundMode);
        func_003B5358(car, modelMode, enabled);
    }

    // Initialize sound state and finish the dynamics setup.
    RaceCarSound__visual_volume_ = 1.0f;
    RaceCarSound__setDive(0);
    RaceCarSound__setNarration(0);
    func_00391CA8();
    for (i = 0; i<count; i++)func_003B5D90(entry(org, i));
    race__passAddress0x8463B0AsArg0();
    func_00462E18();
    func_00397C38(self->org->resources->link->course);
    initializeDynamicsConductor(self);
    Dynamics *dyn = self->dyn;
    switch (query<int>(dyn, dyn->vt, 0x50)) {
    case 0:
    case 3: org->fieldB4 = -1;
        break;
    case 1: break;
    case 2: org->fieldB4 = 3;
        break;
    }

    // Initialize the models in separate passes, preserving resource-load ordering.
    if (modelMode == 4) {
        for (i = 0; i < count; i++) {
            func_003B53D8(entry(org, i));
        }
    }
    for (i = 0; i<count; i++)func_003B5CA0(entry(org, i));
    race__passAddress0x8463B0AsArg0();
    for (i = 0; i<count; i++)func_003B5C08(entry(org, i), org);
    race__passAddress0x8463B0AsArg0();
    for (i = 0; i<count; i++)func_003B5D00(entry(org, i));
    race__passAddress0x8463B0AsArg0();
    bool needsModelSetup = modelMode!=4;
    if (needsModelSetup) for (i = 0; i < count; i++) {
        CarEntry *car = entry(org, i);
        int type = -1;
        switch (car->type) {
        case 0: type = 0; break;
        case 1: type = 1; break;
        case 2: type = 2; break;
        }
        func_003B5438(car, count, 0, type);
    }
    for (i = 0; i<count; i++) {
        CarEntry *car = entry(org, i);
        CarModel *model = car->model;
        action(model, model->vt, 0x80);
        model = car->model;
        call1<void, float>(model, model->vt, 0x48, 200.0f);
    }
    for (i = 0; i<count; i++)func_003B5988(entry(org, i), modelMode);
    race__passAddress0x8463B0AsArg0();

    // Replay modes can override the initial frame limit.
    if (self->mode-2<2) {
        char *c = getInput(self, 0x100);
        int t = race__readWordAt0x0Via0x48OrZero(c+0xDC);
        if (t)self->replayFrameLimit = t;
    }
    func_00394D48(self->org->resources);
    func_00391A60();
    RaceCarSound__external_volume_ = 1.0f;
    func_00391D28();
    if (self->mode-2<2)func_00391D98(3.0f);
    else func_00391D98(0.3f);
    for (i = 0; i<count; i++)func_003921A8(entry(org, i)->sound);
    func_003922B0(race__readWordAt0xCBF0(self->dyn));
}
