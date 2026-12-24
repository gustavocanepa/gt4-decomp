/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 7 of 144 instructions differ. Not part of the build. */
/* D359 (prototype sweep): func_00430A58 returns int and takes a u8 value, func_0042F270's fourth parameter is u8, as their matched definitions declare; equal count. */
/*
 * Race result entry for one car: looks up the driver's name and the car's name slots
 * (func_00430D20 on the table at game+0x13E28), then either clears the lap index
 * (func_003EF1E8, no index) or reads the finishing index and count (func_00110570,
 * func_004475A8), adds count plus a 100 * points bonus to the 64-bit total at game+0x348+0x48,
 * calls func_0042F270 with the index clamped (15 when none) and stores count/bonus/result in
 * self+0x4A4..0x4AC.
 *
 * What decides the shape: the five values that live on the stack in retail (name@0, slot1@4,
 * slot2@8, obj568@C, cnt@10) are declared first in that order; table, stats and obj->name get
 * their own locals (s0, s3, s1); the early mode flag and the later icon value (14 / 0) are two
 * variables (one variable puts slot2 in a register and spills ctx); the clamped lap is its own
 * variable (written inline, fold moves the (u8) inside the ?:); stats is set before obj568.
 *
 * Left (7 rows): sched1 issues the lw of slot2 (a0) after li a1,2 before the second
 * func_00430A58, and loads obj568 (a0) last, in the jal slot of func_0042F270, where retail
 * loads it before the sd of the total and puts name (a1) in the slot.
 */
#include "types.h"

struct Car { char pad[0x5B6]; u8 f5B6; };
struct Ent { char pad[0x18]; Car *car; };
struct List { Ent *first; };
struct Grp { char pad[0x8]; List *list; };
struct Info { char pad[0x2C]; s16 f2C; };
struct Rec { char pad[0x60]; Grp *f60; char pad64[0xC]; Info *f70; };
struct Ctx { char pad[0x6C]; Rec *f6C; char pad70[0xCC8 - 0x70]; s32 fCC8; };
struct Self { char pad[0x4A4]; s32 f4A4; s32 f4A8; s32 f4AC; };
struct Obj { char pad[0x130]; char name[1]; };
struct Stats { char pad[0x48]; s64 f48; };

extern "C" char *D_00622F4C;
extern "C" s32 func_00447280(Info *);
extern "C" s32 func_00430D20(void *, s32);
extern "C" void func_003B6FD0(Grp *);
extern "C" void func_003EF1E8(Obj *, Rec *);
extern "C" void func_003EEFE0(Obj *, Rec *);
extern "C" void func_0043AFF0(void *, s32);
extern "C" s32 func_00110570(Rec *, s32);
extern "C" s32 func_004475A8(Info *, s32);
extern "C" s32 func_003C0FF0(Rec *, s32);
extern "C" void func_00430A20(s32, s32);
extern "C" s32 func_0035E3F0(Car *);
extern "C" s32 func_003EF298(Obj *);
extern "C" int func_00430A58(s32, s32, u8);
extern "C" void func_0042F270(void *, s32, u8, u8, s32);
extern "C" s32 func_003EF2D8(Obj *);
extern "C" void func_0011A168(Self *, Obj *, Ctx *);

extern "C" void func_00119F28(Self *self, Obj *obj, Ctx *ctx)
{
    s32 name;
    s32 slot1;
    s32 slot2;
    void *obj568;
    s32 cnt;
    s32 flag, idx, bonus, car, lap;
    Rec *rec;
    char *table, *nm;
    Stats *stats;

    flag = 0;
    if (ctx->fCC8 == 0 || ctx->fCC8 == 2) flag = 1;
    rec = ctx->f6C;
    nm = obj->name;
    cnt = 0;
    idx = -1;
    name = func_00447280(rec->f70);
    table = D_00622F4C + 0x13E28;
    stats = (Stats *)(D_00622F4C + 0x348);
    obj568 = D_00622F4C + 0x568;
    slot1 = func_00430D20(table, name);
    slot2 = func_00430D20(table, (s32)nm);
    func_003B6FD0(rec->f60);
    if (rec->f60->list->first->car->f5B6 == 0) {
        func_003EF1E8(obj, rec);
        func_0043AFF0(stats, 0);
    } else {
        func_003EEFE0(obj, rec);
        idx = func_00110570(rec, 0);
        cnt = func_004475A8(rec->f70, idx);
        func_0043AFF0(stats, idx + 1);
        if (flag) func_00430A20(slot1, func_003C0FF0(rec, 0));
    }
    s32 icon = 14;
    bonus = 0;
    car = func_0035E3F0(rec->f60->list->first->car);
    if (func_003EF298(obj)) {
        icon = 0;
        bonus = rec->f70->f2C * 100;
        func_00430A58(slot2, 2, 0);
    }
    stats->f48 += cnt + bonus;
    lap = idx < 0 ? 15 : idx;
    func_0042F270(obj568, name, lap, icon, car);
    func_00430A58(slot1, 2, (u8)idx);
    self->f4A4 = cnt;
    self->f4A8 = bonus;
    self->f4AC = func_003EF2D8(obj);
    func_0011A168(self, obj, ctx);
}
