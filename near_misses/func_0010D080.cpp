/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 9 of 152 instructions differ. Not part of the build. */
/*
 * LAN battle start: checks the LAN state (D_00645570), builds a RaceLanBattleInformation on the
 * stack (ctor/dtor called directly), copies the 24-byte LAN race setup (unaligned ldl/ldr copy)
 * into its fB0..fCC fields, fills one entry per player through a temporary per-iteration object,
 * then creates the race object (0x239C0 bytes), runs it, and deletes it and the object
 * func_003B7850 returned.
 *
 * What decides the shape: the two deletes are real `delete` of classes with a virtual
 * destructor (vptr at 0x64 needs a base class holding the padding: g++ 2.x places the vptr after
 * the fields of the class that declares the first virtual); the fB0 -> fBC copy goes through a
 * `Trio &` reference (keeps &info.fB0 in $a2 as retail); `on` is computed after the
 * setEntryCars call, which loads setup.e straight into $a2.
 *
 * Left (9 rows): retail stores fB0.a sp-relative while the copy still reads through $a2 (here
 * the first store goes through $a2); retail computes `on` (sltu s4, a2) in the call's delay slot
 * from the a2 argument, where this draft reloads setup.e after the call (written before the call
 * the argument becomes a copy, daddu a2, v1); the D_00622F4C lui lands in $v0 instead of $v1.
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
};
struct Entry { char pad[0x70]; };
struct VEntry { short delta; short pad; void (*fn)(void *self, s32 arg); };
struct RaceBase { char pad0[0x64]; virtual ~RaceBase(); };
struct Race : RaceBase { s32 f68; s32 f6C; char pad70[0xE44C - 0x70]; s32 fE44C; };
struct Other { char pad0[0x974]; virtual ~Other(); };
struct Game { char pad[0x3A344]; s16 f3A344; };

extern "C" Lan D_00645570;
extern "C" Game *D_00622F4C;
extern "C" void func_0035F3D8(void);
extern "C" s32 func_004FAEE8(Lan *);
extern "C" void func_0044CA98(s32, s32, s32, s32);
extern "C" void func_004F83E8(Lan *);
extern "C" void RaceLanBattleInformation__structor_0(Info *);
extern "C" void func_003BB440(Info *, void *);
extern "C" s32 func_00447C78(void *);
extern "C" void RaceLanBattleInformation__virtual_03(Info *, s32);
extern "C" void RaceInformation__setEntryCars(Info *, s32, s32);
extern "C" void *func_004FA1A8(Lan *, s32);
extern "C" void func_00430750(Entry *);
extern "C" void func_0010CFB8(Entry *, void *);
extern "C" void func_005C2A10(Info *, s32, Entry *);
extern "C" void func_004307A0(Entry *, s32);
extern "C" Other *func_003B7850(Info *);
extern "C" void *func_005C1498(u32);
extern "C" void RaceLanBattle__structor_0(Race *);
extern "C" void func_0010CF08(Race *);
extern "C" void func_0010AF40(s32);
extern "C" void func_004F8770(Lan *);
extern "C" void RaceLanBattleInformation__virtual_00(Info *, s32);
extern "C" void func_0044CB10(void);

extern "C" void func_0010D080(void)
{
    Info info;
    Setup setup;
    Entry entry;
    Lan *lan;
    s32 count, i, on;
    Other *other;
    Race *race;
    VEntry *e;

    func_0035F3D8();
    lan = &D_00645570;
    if (!func_004FAEE8(lan)) return;
    func_0044CA98(0x30000, 2, 6, 0xBC8000);
    func_004F83E8(lan);
    RaceLanBattleInformation__structor_0(&info);
    func_003BB440(&info, (char *)D_00622F4C + 0x44);
    RaceLanBattleInformation__virtual_03(&info, func_00447C78((char *)D_00622F4C + 4));
    count = lan->count;
    setup = lan->setup;
    Trio &t = info.fB0;
    t.a = setup.a;
    t.c = setup.d;
    t.b = setup.f;
    info.fBC = t;
    info.fC8 = setup.b;
    info.fCC = setup.c;
    RaceInformation__setEntryCars(&info, count, setup.e);
    on = setup.e != 0;
    if (lan->count < 2) info.f120 = D_00622F4C->f3A344;
    for (i = 0; i < count; i++) {
        void *src = func_004FA1A8(&D_00645570, i);
        func_00430750(&entry);
        func_0010CFB8(&entry, src);
        func_005C2A10(&info, i, &entry);
        func_004307A0(&entry, 2);
    }
    other = func_003B7850(&info);
    race = (Race *)func_005C1498(0x239C0);
    RaceLanBattle__structor_0(race);
    race->fE44C = on;
    race->f6C = (s32)other;
    func_0010CF08(race);
    delete race;
    func_0010AF40(0);
    delete other;
    func_004F8770(&D_00645570);
    RaceLanBattleInformation__virtual_00(&info, 2);
    func_0044CB10();
}
