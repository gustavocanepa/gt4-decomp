/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 7 of 144 instructions differ. Not part of the build. */
/* D359/D366: func_00430A58 returns int, as its matched definition declares (re-applied on the upstream PR #174 typed form); equal 7. */
/*
 * Records the result of one championship race. Looks up the race label of the session's race
 * spec and the per-race records of that label and of the championship name (obj+0x130) in the
 * record table of the global game block. After the entries are sorted by rank: when the
 * championship's config byte at +0x5B6 is clear the championship is updated with
 * func_003EF1E8 and the rank count is reset; otherwise func_003EEFE0 updates it, the player's
 * rank and the prize for it (func_004475A8) are read, the rank count is set to rank + 1 and,
 * in session modes 0 and 2, the race record keeps the score from RaceOrganization::getScore.
 * When func_003EF298 reports the championship complete, a bonus of 100 per point (+0x2C of
 * the race spec) is added and the championship record gets state 2. The prize plus bonus is
 * added to the 64-bit money total, the result is posted to the queue at +0x568 (rank 15 when
 * there is none, icon 0 when complete, else 14, and the car's value from func_0035E3F0), the
 * race record gets state 2 with the rank, and prize, bonus and func_003EF2D8's count are stored
 * at +0x4A4..+0x4AC of the screen before func_0011A168 continues. Field meanings beyond the
 * callee names are inferred.
 */
#include "types.h"

struct Slot;
struct RecordTable { char data[1]; };
struct Queue { char data[1]; };
struct Car { char pad[0x5B6]; u8 configured; };
struct Entry { char pad[0x18]; Car *car; };
struct EntryList { Entry *first; };
struct RaceEntries { char pad[0x8]; EntryList *list; };
struct RaceSpec { char pad[0x2C]; s16 points; };
struct RaceState { char pad[0x60]; RaceEntries *entries; char pad64[0xC]; RaceSpec *spec; };
struct Session { char pad[0x6C]; RaceState *state; char pad70[0xCC8 - 0x70]; s32 mode; };
struct Screen { char pad[0x4A4]; s32 prize; s32 bonus; s32 count; };
struct Championship { char pad[0x130]; char name[1]; };
struct Stats { char pad[0x48]; s64 money; };
struct Game {
    char pad0[0x348];
    Stats stats;
    char pad398[0x568 - 0x398];
    Queue queue;
    char pad569[0x13E28 - 0x569];
    RecordTable records;
};

extern "C" Game *D_00622F4C;

extern "C" const char *SPEC_DATABASE__RaceSpec__getRaceLabel(RaceSpec *);
extern "C" Slot *func_00430D20(RecordTable *, const char *);
extern "C" void RaceEntryBase__sortByRank(RaceEntries *);
extern "C" void func_003EF1E8(Championship *, RaceState *);
extern "C" void func_003EEFE0(Championship *, RaceState *);
extern "C" void func_0043AFF0(Stats *, u32);
extern "C" s32 func_00110570(RaceState *, s32);
extern "C" s32 func_004475A8(RaceSpec *, u32);
extern "C" u8 RaceOrganization__getScore(RaceState *, s32);
extern "C" s32 func_00430A20(Slot *, s32);
extern "C" s32 func_0035E3F0(Car *);
extern "C" s32 func_003EF298(Championship *);
extern "C" int func_00430A58(Slot *, s32, u8);
extern "C" void func_0042F270(Queue *, const char *, u8, u8, s32);
extern "C" s32 func_003EF2D8(Championship *);
extern "C" void func_0011A168(Screen *, Championship *, Session *);

extern "C" void func_00119F28(Screen *screen, Championship *champ, Session *session)
{
    const char *label;
    Slot *raceRecord;
    Slot *champRecord;
    Queue *queue;
    s32 prize;
    s32 scored, rank, bonus, value, lap;
    RaceState *state;
    RecordTable *table;
    const char *champName;
    Stats *stats;

    scored = 0;
    if (session->mode == 0 || session->mode == 2) scored = 1;
    state = session->state;
    champName = champ->name;
    prize = 0;
    rank = -1;
    label = SPEC_DATABASE__RaceSpec__getRaceLabel(state->spec);
    Game *game = D_00622F4C;
    table = &game->records;
    stats = &game->stats;
    queue = &game->queue;
    raceRecord = func_00430D20(table, label);
    champRecord = func_00430D20(table, champName);
    RaceEntryBase__sortByRank(state->entries);
    if (state->entries->list->first->car->configured == 0) {
        func_003EF1E8(champ, state);
        func_0043AFF0(stats, 0);
    } else {
        func_003EEFE0(champ, state);
        rank = func_00110570(state, 0);
        prize = func_004475A8(state->spec, rank);
        func_0043AFF0(stats, rank + 1);
        if (scored) func_00430A20(raceRecord, RaceOrganization__getScore(state, 0));
    }
    u8 icon = 14;
    bonus = 0;
    value = func_0035E3F0(state->entries->list->first->car);
    if (func_003EF298(champ)) {
        icon = 0;
        bonus = state->spec->points * 100;
        func_00430A58(champRecord, 2, 0);
    }
    stats->money += prize + bonus;
    lap = rank < 0 ? 15 : rank;
    func_0042F270(queue, label, lap, icon, value);
    func_00430A58(raceRecord, 2, rank);
    screen->prize = prize;
    screen->bonus = bonus;
    screen->count = func_003EF2D8(champ);
    func_0011A168(screen, champ, session);
}
