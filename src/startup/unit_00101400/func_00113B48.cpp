/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef short s16;
typedef long s64;
typedef float f32;

struct Mat4 { f32 m[16]; };
struct Rec { s64 u0; s64 u8; s32 u10; s32 u14; s32 u18; void *u1C; };

struct VEntry { short delta; short index; void (*fn)(void *); };
struct VEntryI { short delta; short index; void (*fn)(void *, s32); };

struct Car { char pad0[0x18]; void *f18; char pad1C[0x345C - 0x1C]; s32 f345C; };
struct P8 { Car *p0; };
struct P60 { char pad[8]; P8 *p8; };
struct Course {
    char pad0[0x60];
    P60 *p60;
    char pad64[0x70 - 0x64];
    void *p70;
    char pad74[0x974 - 0x74];
    char *vtbl;
};

struct Run {
    char pad0[0x64];
    char *vtbl;
    char pad68[4];
    Course *u6C;
    char pad70[0xCF44 - 0x70];
    f32 fCF44;
    char padCF48[0xE3AC - 0xCF48];
    char fE3AC[4];
};

struct Hud {
    s32 f0;
    char pad4[0x46C - 4];
    s32 f46C;
    char pad470[0x480 - 0x470];
    s32 f480;
};

struct Stats { char pad[0x70]; s64 f70; s64 f78; };
struct Game {
    char pad0[0xD4];
    s32 fD4;
    char padD8[0x348 - 0xD8];
    Stats f348;
    char pad3C8[0x3D0 - 0x3C8];
    u8 f3D0;
    char pad3D1[0x13938 - 0x3D1];
    char f13938[0x3A368 - 0x13938];
    char f3A368[4];
};

struct Info { char b[0x2B0]; };

extern Game *D_00622F4C;

extern "C" void func_0010AF40(int);
extern "C" void func_0010F770(Course *);
extern "C" void func_0010F848(Course *);
extern "C" void func_0010F948(Course *);
extern "C" void func_0010FA58(Course *, u32 *, u32 *);
extern "C" void func_0010FE40(const char *);
extern "C" void func_001103C8(void *);
extern "C" void func_001103E0(void *, s32);
extern "C" void func_00110460(void *);
extern "C" void func_00110938(Course *);
extern "C" f32 func_00110A80(char *);
extern "C" void func_00110AE8(Course *, const Mat4 *);
extern "C" void func_00110D18(Course *);
extern "C" void func_001140C0(Info *);
extern "C" void func_001141C8(Run *);
extern "C" void func_00114250(Hud *, Run *);
extern "C" void func_00114498(Hud *, Run *, u8 *);
extern "C" void gamedata__writeWordAtGlobal0x6187A8(Hud *);
extern "C" void func_00127E60(Hud *);
extern "C" void gamedata__destroyAndDeleteIfOwned(Hud *, int);
extern "C" Rec *func_001D3A60(void);
extern "C" s16 Automobile__GetImplicitCurrentLap(void *);
extern "C" void func_00387EF0(Run *, int, int);
extern "C" Course *func_003B7850(Info *);
extern "C" void func_003BFFE8(Course *);
extern "C" void func_003C0008(Course *);
extern "C" void RaceGTmodeInformation__structor_0(Info *);
extern "C" void RaceGTmodeInformation__dtor(Info *, s32);
extern "C" void RaceGTmode__structor_0(Run *);
extern "C" void func_0042FC98(char *, const char *);
extern "C" char *func_004472A0(void *);
extern "C" void func_0044CA98(int, int, int, int);
extern "C" void func_0044CB10(void);
extern "C" void func_00468710(Mat4 *, char *, f32);
extern "C" s32 func_00468AF0(void *, char *, f32);
extern "C" void *exception__structor_0(u32);

struct Guard {
    char pad[4];
    u32 a;
    u32 b;
    Guard() { func_001103C8(this); a = 0; b = 0; }
    ~Guard() { func_001103E0(this, 2); }
};

struct InfoObj {
    Info i;
    InfoObj() { RaceGTmodeInformation__structor_0(&i); }
    ~InfoObj() { RaceGTmodeInformation__dtor(&i, 2); }
};

#define CAR(c) ((c)->p60->p8->p0)

#define VCALL(r, off) { VEntry *e = (VEntry *)((r)->vtbl + (off)); e->fn((char *)(r) + e->delta); }
#define VCALLI(r, off, arg) { VEntryI *e = (VEntryI *)((r)->vtbl + (off)); e->fn((char *)(r) + e->delta, (arg)); }

extern "C" void func_00113B48(void) {
    func_0010AF40(0);
    Guard guard;
    func_0044CA98(0x30000, 2, 6, 0xBC8000);
    InfoObj info;
    func_001140C0(&info.i);
    Hud *hud = (Hud *)exception__structor_0(0x4F8);
    func_00127E60(hud);
    gamedata__writeWordAtGlobal0x6187A8(hud);
    Hud *mode = hud;
    Course *course = func_003B7850(&info.i);
    CAR(course)->f345C = D_00622F4C->f3D0;
    Run *run = (Run *)exception__structor_0(0x24100);
    RaceGTmode__structor_0(run);
    run->u6C = course;
    run->fCF44 = 0.5f;
    if (D_00622F4C->fD4 > 0) {
        func_00110938(course);
    }
    func_00387EF0(run, 0, 1);
    VCALL(run, 0x2C0)
    func_00114250(hud, run);
    char *view = func_004472A0(course->p70);
    f32 dt = func_00110A80(D_00622F4C->f13938);
    func_00110D18(course);
    Mat4 m;
    u8 byte = 0xF;
    s32 flag = 0;
    s32 running = 1;
    do {
        func_001141C8(run);
        switch (mode->f0) {
        case 1:
            if (hud->f480 == 1) {
                func_00114250(hud, run);
                hud->f480 = 0;
                break;
            }
            func_0010F948(course);
            func_0010F770(course);
            func_0010F848(course);
            func_00468710(&m, view, dt);
            func_00110AE8(course, &m);
            if (flag) {
                flag = 0;
                VCALL(run, 0x168)
            }
            VCALLI(run, 0x328, 0)
            func_00114498(hud, run, &byte);
            func_00468AF0(CAR(course)->f18, view, dt);
            func_0010FA58(course, &guard.a, &guard.b);
            if (Automobile__GetImplicitCurrentLap(CAR(run->u6C)->f18) >= 2) {
                VCALLI(run, 0x328, 2)
            }
            hud->f46C = 1;
            hud->f480 = 1;
            break;
        case 14:
            func_0010F948(course);
            func_0010F770(course);
            func_0010F848(course);
            func_00468710(&m, view, dt);
            func_00110AE8(course, &m);
            if (flag) {
                flag = 0;
                VCALL(run, 0x168)
            }
            VCALLI(run, 0x328, 1)
            func_00114498(hud, run, &byte);
            func_00468AF0(CAR(course)->f18, view, dt);
            func_0010FA58(course, &guard.a, &guard.b);
            hud->f46C = 2;
            hud->f480 = 1;
            break;
        case 3:
            if (hud->f46C == 1) {
                VCALLI(run, 0x328, 2)
            } else {
                VCALLI(run, 0x328, 3)
            }
            break;
        case 15:
            flag = 1;
            func_003C0008(course);
            func_0010FE40("setting");
            func_003BFFE8(course);
            break;
        case 9: {
            Rec *r = func_001D3A60();
            r->u1C = run->fE3AC;
            func_0042FC98(D_00622F4C->f3A368, "MODE_SAVE_FULL_REPLAY");
            func_003C0008(course);
            func_0010FE40("labomode");
            func_003BFFE8(course);
            break;
        }
        case 22:
            func_003C0008(course);
            func_0010FE40("option");
            func_003BFFE8(course);
            func_00110460(&guard);
            break;
        case 2:
            running = 0;
            break;
        default:
            running = 1;
            break;
        }
    } while (running);
    if (course) {
        VEntryI *e = (VEntryI *)(course->vtbl + 8);
        e->fn((char *)course + e->delta, 3);
    }
    if (run) {
        VCALLI(run, 8, 3)
    }
    gamedata__writeWordAtGlobal0x6187A8(0);
    if (hud) {
        gamedata__destroyAndDeleteIfOwned(hud, 3);
    }
    func_0044CB10();
    {
        Stats *s = &D_00622F4C->f348;
        s->f70 += guard.a;
    }
    {
        Stats *s = &D_00622F4C->f348;
        s->f78 += guard.b;
    }
}
