/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;
typedef long s64;
typedef float f32;

struct Mat4 { f32 m[16]; };
struct Flags { s32 w[10]; };
struct Rec { s64 u0; s64 u8; s32 u10; s32 u14; s32 u18; void *u1C; };

struct VEntry { short delta; short index; void (*fn)(void *); };
struct VEntryI { short delta; short index; void (*fn)(void *, s32); };
struct VEntryR { short delta; short index; s32 (*fn)(void *); };
struct VEntryRI { short delta; short index; s32 (*fn)(void *, s32); };

struct Car { char pad0[0x18]; void *f18; char pad1C[0x345C - 0x1C]; s32 f345C; };
struct P8 { Car *p0; };
struct P60 { char pad[8]; P8 *p8; };
struct Course {
    char pad0[0x60];
    P60 *p60;
    char pad64[0x70 - 0x64];
    void *p70;
    char pad74[0x88 - 0x74];
    Flags f88;
    char padB0[0x974 - 0xB0];
    char *vtbl;
};

struct Run {
    char pad0[0x64];
    char *vtbl;
    char pad68[4];
    Course *u6C;
    char pad70[0xD60 - 0x70];
    s32 fD60;
    s32 fD64;
    char padD68[0xCF44 - 0xD68];
    f32 fCF44;
    char padCF48[0xE3AC - 0xCF48];
    char fE3AC[0xF050 - 0xE3AC];
    s32 fF050;
};

struct Hud {
    s32 f0;
    char pad4[0x46C - 4];
    s32 f46C;
    char pad470[4];
    s32 f474;
    char pad478[0x498 - 0x478];
    u32 f498;
    char pad49C[0x4B0 - 0x49C];
    s32 f4B0;
};

struct Game {
    char pad0[4];
    char f4[0x3A368 - 4];
    char f3A368[0x3A43C - 0x3A368];
    u32 f3A43C;
};

struct Info { char b[0x2C0]; };

extern Game *D_00622F4C;

extern "C" void GranTurismo4__LoadingMode(const char *);
extern "C" void func_0010AF40(int);
extern "C" void func_0010F770(Course *);
extern "C" void func_0010F7D8(Course *);
extern "C" void func_0010FE40(const char *);
extern "C" void func_0010FEE8(Hud *, Run *);
extern "C" void func_001103C8(void *);
extern "C" void func_001103E0(void *, s32);
extern "C" void func_00110460(void *);
extern "C" f32 func_00110A18(Course *);
extern "C" void func_00110AE8(Course *, const Mat4 *);
extern "C" void func_00112CD8(Info *);
extern "C" void func_00112DC0(Run *);
extern "C" void func_00112E78(Hud *, Run *);
extern "C" void func_00112FE8(Hud *, Run *);
extern "C" void func_00113248(Hud *, Run *);
extern "C" void func_00113320(Run *, u32 *);
extern "C" void gamedata__writeWordAtGlobal0x6187A8(Hud *);
extern "C" void func_00127E60(Hud *);
extern "C" void gamedata__destroyAndDeleteIfOwned(Hud *, int);
extern "C" Rec *func_001D3A60(void);
extern "C" void func_001D3AD0(Rec *);
extern "C" u32 race__readWordAt0x71C(void *);
extern "C" void func_00387EF0(Run *, int, int);
extern "C" void RaceEntryBase__sortByRank(P60 *);
extern "C" Course *func_003B7850(Info *);
extern "C" void RaceFreeRunInformation__construct(Info *);
extern "C" void RaceFreeRunInformation__dtor(Info *, s32);
extern "C" void RaceFreeRun__structor_0(Run *, s32);
extern "C" void func_003BFFE8(Course *);
extern "C" void func_003C0008(Course *);
extern "C" void func_003C08C0(Course *, int, int);
extern "C" void func_003C0B30(Course *);
extern "C" void func_0042FC98(char *, const char *);
extern "C" s64 race__readDoublewordAt0x0(char *);
extern "C" s64 SPEC_DATABASE__RaceSpec__getCourseCode(void *);
extern "C" void func_0044CA98(int, int, int, int);
extern "C" void func_0044CB10(void);
extern "C" void func_00468710(Mat4 *, char *, f32);
extern "C" void *exception__structor_0(u32);

struct Guard {
    char pad[4];
    u32 best;
    char pad8[8];
    Guard() { func_001103C8(this); }
    ~Guard() { func_001103E0(this, 2); }
};

struct InfoObj {
    Info i;
    InfoObj() { RaceFreeRunInformation__construct(&i); }
    ~InfoObj() { RaceFreeRunInformation__dtor(&i, 2); }
};

#define CAR(c) ((c)->p60->p8->p0)

#define VCALL(r, off) { VEntry *e = (VEntry *)((r)->vtbl + (off)); e->fn((char *)(r) + e->delta); }
#define VCALLI(r, off, arg) { VEntryI *e = (VEntryI *)((r)->vtbl + (off)); e->fn((char *)(r) + e->delta, (arg)); }

extern "C" void func_00112620(void) {
    func_0010AF40(0);
    Guard guard;
    D_00622F4C->f3A43C = 0x157529FF;
    guard.best = 0x157529FF;
    func_0044CA98(0x30000, 2, 6, 0xBC8000);
    s64 carCode;
    s64 courseCode;
    InfoObj info;
    func_00112CD8(&info.i);
    Hud *hud = (Hud *)exception__structor_0(0x4F8);
    func_00127E60(hud);
    gamedata__writeWordAtGlobal0x6187A8(hud);
    Hud *mode = hud;
    Course *course = func_003B7850(&info.i);
    CAR(course)->f345C = 2;
    Run *run = (Run *)exception__structor_0(0x246C0);
    RaceFreeRun__structor_0(run, 0);
    {
        VEntryRI *e = (VEntryRI *)(run->vtbl + 0x2F0);
        e->fn((char *)run + e->delta, 2);
    }
    run->u6C = course;
    run->fD60 = 0x1D;
    run->fCF44 = 0.5f;
    run->fD64 = 0x1E;
    func_00112E78(hud, run);
    func_00112FE8(hud, run);
    char *view = D_00622F4C->f4;
    carCode = race__readDoublewordAt0x0((char *)CAR(course) + 0x20);
    courseCode = SPEC_DATABASE__RaceSpec__getCourseCode(course->p70);
    f32 dt = func_00110A18(course);
    func_00387EF0(run, 0, 1);
    VCALL(run, 0x2C0)
    run->fF050 = 1;
    Mat4 m;
    Flags fl;
    s32 running = 1;
    do {
        func_00112DC0(run);
        switch (mode->f0) {
        case 1: {
            func_0010F770(course);
            func_0010F7D8(course);
            func_00113248(hud, run);
            func_00468710(&m, view, dt);
            func_00110AE8(course, &m);
            VCALLI(run, 0x328, 0)
            RaceEntryBase__sortByRank(run->u6C->p60);
            fl = run->u6C->f88;
            if (fl.w[4]) {
                func_003C0B30(course);
                hud->f474 = 1;
                hud->f4B0 = 1;
            }
            if (fl.w[3]) {
                func_003C08C0(run->u6C, 0, 0);
            }
            u32 t = race__readWordAt0x71C(CAR(course)->f18);
            if (t < guard.best) {
                guard.best = t;
                func_00113320(run, &guard.best);
                hud->f498 = guard.best;
            }
            hud->f46C = 1;
            break;
        }
        case 14: {
            func_0010F770(course);
            func_0010F7D8(course);
            func_00113248(hud, run);
            func_00468710(&m, view, dt);
            func_00110AE8(course, &m);
            VCALLI(run, 0x328, 1)
            RaceEntryBase__sortByRank(run->u6C->p60);
            fl = run->u6C->f88;
            if (fl.w[4]) {
                func_003C0B30(course);
                hud->f474 = 1;
                hud->f4B0 = 1;
            }
            if (fl.w[3]) {
                func_003C08C0(run->u6C, 0, 0);
            }
            hud->f46C = 2;
            break;
        }
        case 9: {
            Rec *r = func_001D3A60();
            r->u1C = run->fE3AC;
            func_0042FC98(D_00622F4C->f3A368, "MODE_SAVE_FULL_REPLAY");
            func_003C0008(course);
            func_0010FE40("labomode");
            func_003BFFE8(course);
            break;
        }
        case 4: {
            func_0010F770(course);
            func_00113248(hud, run);
            s32 saved = run->fF050;
            run->fF050 = 0;
            VCALLI(run, 0x328, 4)
            run->fF050 = saved;
            break;
        }
        case 21:
            func_0010FEE8(hud, run);
            break;
        case 10: {
            func_0042FC98(D_00622F4C->f3A368, "MODE_LOAD_BESTLAP_REPLAY");
            Rec *r = func_001D3A60();
            func_001D3AD0(r);
            r->u0 = carCode;
            r->u8 = courseCode;
            VEntryR *e = (VEntryR *)(run->vtbl + 0x2F8);
            s32 id = e->fn((char *)run + e->delta);
            r->u10 = id;
            r->u14 = -1;
            r->u1C = run;
            r->u18 = -1;
            func_003C0008(course);
            func_0010FE40("labomode");
            func_003BFFE8(course);
            break;
        }
        case 11: {
            Rec *r = func_001D3A60();
            r->u1C = run->fE3AC;
            func_0042FC98(D_00622F4C->f3A368, "MODE_SAVE_BESTLAP_REPLAY");
            func_003C0008(course);
            func_0010FE40("labomode");
            func_003BFFE8(course);
            break;
        }
        case 3:
            if (hud->f46C == 1) {
                VCALLI(run, 0x328, 2)
            } else {
                VCALLI(run, 0x328, 3)
            }
            break;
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
            running = 0;
            break;
        }
    } while (running);
    if (course) {
        VEntryI *e = (VEntryI *)(course->vtbl + 8);
        e->fn((char *)course + e->delta, 3);
    }
    GranTurismo4__LoadingMode("race-end");
    if (run) {
        VCALLI(run, 8, 3)
    }
    gamedata__writeWordAtGlobal0x6187A8(0);
    if (hud) {
        gamedata__destroyAndDeleteIfOwned(hud, 3);
    }
    func_0044CB10();
}
