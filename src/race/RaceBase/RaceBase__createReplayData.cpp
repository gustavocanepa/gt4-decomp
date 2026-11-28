/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef long s64;

/* RaceBase::createReplayData(): fills the replay file header from the race
 * information and the state of every entered car. */

extern "C" void *memset(void *, int, unsigned int) __asm__("func_005A48D8");
extern "C" char *func_005A609C(char *, const char *); /* strcpy */

struct CarState {
    s64 d[0x2F];
};
struct CarSetting {
    s32 w[8];
};
struct CarParameter {
    char pad0[0x10];
    s32 code;
    u32 getColor(s32 index) __asm__("func_003BBB60");
};
struct Car {
    char pad0[0x20];
    CarState state;       /* 0x20 */
    s32 m198;
    char pad19C[4];
    CarParameter param;   /* 0x1A0 */
    char pad1B4[0x3290];
    s32 m3444;
    s32 option[6];        /* 0x3448 */
    s32 getOption(s32 i) const { return option[i]; }
    char pad3460[8];
    CarSetting setting;   /* 0x3468 */
};
struct CarList {
    s32 count;
    s32 pad4;
    Car **cars;
};
struct RaceHeader {
    s32 w[0x18];
};
struct RaceInformation {
    RaceHeader header;
    CarList *entries;     /* 0x60 */
    s32 pad64;
    s64 m68;
    s64 m70;
    s64 m78;
};

struct ReplayCar {
    CarState state;
    CarSetting setting;   /* 0x178 */
    s32 m198;
    s32 m19C;
    u8 option[6];         /* 0x1A0 */
    char pad1A6[0x82];
};
struct ReplayData {
    s32 size;
    u32 magic;
    s32 version;
    s32 mC;
    char course[0x40];    /* 0x10 */
    RaceHeader header;    /* 0x50 */
    s64 mB0;
    s64 mB8;
    s32 carCode;          /* 0xC0 */
    u32 carColor;
    char mC8[0x80];
    char m148[0x810];
    s32 count;            /* 0x958 */
    s32 pad95C;
    ReplayCar cars[8];    /* 0x960 */
    s32 m1AA0;
};

struct GameObject {
    char pad0[0x64];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void fillReplayExtra(void *out);  /* slot 27 */
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual const char *getCourseName();      /* slot 67 */
};
struct RaceBase : GameObject {
    s32 pad68;
    RaceInformation *info;  /* 0x6C */
    char pad70[0xC54];
    s32 mCC4;
    void createReplayData(ReplayData *r) __asm__("func_00388E38");
};

void RaceBase::createReplayData(ReplayData *r) {
    memset(r->course, 0, sizeof(r->course));
    memset(r->cars, 0, sizeof(r->cars));
    memset(r->mC8, 0, sizeof(r->mC8));
    r->size = 0x1AA4; /* file size: the struct without its tail padding */
    r->magic = 0x4D345447;
    r->version = 0x40000;
    r->mC = mCC4;
    func_005A609C(r->course, getCourseName());
    RaceInformation *ri = info;
    r->header = ri->header;
    r->mB0 = ri->m68;
    r->mB8 = ri->m78;
    CarParameter *param = &ri->entries->cars[0]->param;
    r->carCode = param->code;
    r->carColor = param->getColor(-1);
    fillReplayExtra(r->m148);
    r->count = ri->entries->count;
    for (s32 i = 0; i < r->count; i++) {
        Car *car = ri->entries->cars[i];
        ReplayCar &rc = r->cars[i];
        rc.state = car->state;
        rc.setting = car->setting;
        rc.m198 = car->m198;
        rc.m19C = car->m3444;
        rc.option[0] = car->getOption(0);
        rc.option[1] = car->getOption(1);
        rc.option[2] = car->getOption(2);
        rc.option[3] = car->getOption(3);
        rc.option[4] = car->getOption(4);
        rc.option[5] = car->getOption(5);
    }
    r->m1AA0 = 0;
}
