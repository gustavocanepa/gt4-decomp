/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 2 of 152 instructions differ. Not part of the build. */
/*
 * LAN battle start: checks the LAN state (D_00645570), builds a RaceLanBattleInformation on the
 * stack (real C++ ctor/dtor; the dtor gets the in-charge argument 2), copies the 24-byte LAN race
 * setup, fills the course trio at +0xB0 and its copy at +0xBC, sets the entry count, adds one car
 * per player, creates the race object (0x239C0 bytes), runs it, and deletes it and the object
 * func_003B7850 returned.
 *
 * What decides the shape: RaceInformation::setEntryCars takes two arguments (its body is
 * `sw a1, 0x118(a0)`), so the $a2 loaded before that call is `on = setup.e != 0` itself, computed
 * before the call (sltu in the call's delay slot); declaring the information object with a real
 * constructor/destructor makes the D_00622F4C lui land in $v1 as retail; the course trio goes
 * through an inline accessor returning Trio &, which keeps &info.fB0 in $a2 for the 12-byte copy.
 *
 * Left (2 rows): retail stores fB0.a sp-relative (sw v0, 0xB0(sp)) while the copy still reads
 * through $a2; here the first store goes through $a2. With plain `info.fB0.x = ...; info.fBC =
 * info.fB0;` combine folds the single-use copy pointer and the addiu disappears (33 rows).
 */
#include "types.h"

struct Trio { s32 a, b, c; };
struct Setup { s32 a, b, c, d, e, f; };
struct Lan { char pad0[0xF98]; Setup setup; char pad1[0x3F44 - 0xFB0]; s32 count; };
struct Info {
    char pad0[0xB0];
    Trio fB0;
    Trio fBC;
    s32 fC8;
    s32 fCC;
    char padD0[0x120 - 0xD0];
    s32 f120;
    char pad124[0xAD0 - 0x124];
    Trio &course() { return fB0; }
    Info() __asm__("RaceLanBattleInformation__structor_0");
    ~Info() __asm__("RaceLanBattleInformation__virtual_00");
};
struct Car { char pad[0x70]; };
extern "C" void func_00430750(Car *);
extern "C" void func_004307A0(Car *, s32);
struct RaceBase { char pad0[0x64]; virtual ~RaceBase(); };
struct Race : RaceBase {
    s32 f68; s32 f6C; char pad70[0xE44C - 0x70]; s32 fE44C;
};
struct Other { char pad0[0x974]; virtual ~Other(); };
struct Game { char pad[0x3A344]; s16 f3A344; };

extern "C" Lan D_00645570;
extern "C" Game *D_00622F4C;
extern "C" void func_0035F3D8(void);
extern "C" s32 func_004FAEE8(Lan *);
extern "C" void func_0044CA98(s32, s32, s32, s32);
extern "C" void func_004F83E8(Lan *);
extern "C" void func_003BB440(Info *, void *);
extern "C" s32 func_00447C78(void *);
extern "C" void RaceLanBattleInformation__virtual_03(Info *, s32);
extern "C" void RaceInformation__setEntryCars(Info *, s32);
extern "C" void *func_004FA1A8(Lan *, s32);
extern "C" void func_0010CFB8(Car *, void *);
extern "C" void func_005C2A10(Info *, s32, Car *);
extern "C" Other *func_003B7850(Info *);
extern "C" void *func_005C1498(u32);
extern "C" void func_0010CF08(Race *);
extern "C" void func_0010AF40(s32);
extern "C" void func_004F8770(Lan *);
extern "C" void func_0044CB10(void);
extern "C" void RaceLanBattle__structor_0(Race *);

extern "C" void func_0010D080(void)
{
    Lan *lan;

    func_0035F3D8();
    lan = &D_00645570;
    if (!func_004FAEE8(lan)) return;
    func_0044CA98(0x30000, 2, 6, 0xBC8000);
    func_004F83E8(lan);
    {
        Info info;
        func_003BB440(&info, (char *)D_00622F4C + 0x44);
        RaceLanBattleInformation__virtual_03(&info, func_00447C78((char *)D_00622F4C + 4));
        s32 count = lan->count;
        Setup setup = lan->setup;
        info.course().a = setup.a;
        info.course().c = setup.d;
        info.course().b = setup.f;
        info.fBC = info.course();
        info.fC8 = setup.b;
        info.fCC = setup.c;
        s32 on = setup.e != 0;
        RaceInformation__setEntryCars(&info, count);
        if (lan->count < 2) info.f120 = D_00622F4C->f3A344;
        for (s32 i = 0; i < count; i++) {
            void *src = func_004FA1A8(&D_00645570, i);
            Car car;
            func_00430750(&car);
            func_0010CFB8(&car, src);
            func_005C2A10(&info, i, &car);
            func_004307A0(&car, 2);
        }
        Other *other = func_003B7850(&info);
        Race *race = (Race *)func_005C1498(0x239C0);
        RaceLanBattle__structor_0(race);
        race->fE44C = on;
        race->f6C = (s32)other;
        func_0010CF08(race);
        delete race;
        func_0010AF40(0);
        delete other;
        func_004F8770(&D_00645570);
    }
    func_0044CB10();
}
