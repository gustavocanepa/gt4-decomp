/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 66 of 78 instructions differ (local isolated check). Not part of the build.
 * Uniform member assignment/alpha/update calls; no isolated total-time local. */
/* Called from RaceDisplay::update(float) with the player's entry: refreshes the race-time
 * value displays. The car's lap time (+0x15F8) and the conductor's total race time (+0x1438)
 * are set, faded with the display's fader (+0xBC) and updated; the lap time is then switched
 * to the inverse of the flag at +0x34 when it is shown together with the lap-times list
 * (+0x13F0) or the entry's time (+0x1588). The display at +0x14A8 takes the value of virtual
 * slot 51 for the entry, the entry-time display takes the entry's time (+0x11DC); both are
 * faded and updated, and the lap-times list takes the fader's alpha. Field names are inferred
 * from the code. */
#include "types.h"

struct Fader { f32 value; };
class RaceValueDisplay;
extern "C" void RaceValueDisplayBase__update(RaceValueDisplay *);

union Flags {
    u32 word;
    u8 byte[4];
};

class RaceDisplayObject {
public:
    Flags flags;
    char pad4[8];
    f32 alpha;

    bool visible() const { return flags.byte[0]; }
    void setVisible(s32 v) { flags.word = (flags.word & ~0xFF) | v; }
    void setAlpha(const Fader *fader) { alpha = fader->value; }
};

class RaceValueDisplay : public RaceDisplayObject {
public:
    char pad10[0x6C - 0x10];
    s32 value;

    void put(s32 v, const Fader *fader) {
        value = v;
        alpha = fader->value;
        RaceValueDisplayBase__update(this);
    }
};

struct Automobile;
struct Entry {
    char pad0[0x18];
    Automobile *car;
    char pad1C[0x11DC - 0x1C];
    s32 time;
};

class RaceDisplayVBase {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual s32 v51(Entry *entry);
};

class RaceDisplay : public RaceDisplayVBase {
public:
    char pad4[0x10 - 4];
    s32 conductor;
    char pad14[0x34 - 0x14];
    u8 m34;
    char pad35[0xBC - 0x35];
    Fader fader;
    char padC0[0x13F0 - 0xC0];
    RaceDisplayObject lapTimes;
    char pad13F0[0x1438 - 0x13F0 - sizeof(RaceDisplayObject)];
    RaceValueDisplay totalTime;
    char pad1438[0x14A8 - 0x1438 - sizeof(RaceValueDisplay)];
    RaceValueDisplay display14A8;
    char pad14A8[0x1588 - 0x14A8 - sizeof(RaceValueDisplay)];
    RaceValueDisplay entryTime;
    char pad1588[0x15F8 - 0x1588 - sizeof(RaceValueDisplay)];
    RaceValueDisplay lapTime;
};

extern "C" {
s32 func_003445F0(Automobile *);
s32 DynamicsConductor__CurrentTotalTime(s32);
}

extern "C" void func_0039ECD0(RaceDisplay *self, Entry *entry) {
    Fader *fader = &self->fader;

    self->lapTime.value = func_003445F0(entry->car);
    self->lapTime.setAlpha(fader);
    RaceValueDisplayBase__update(&self->lapTime);
    self->totalTime.value = DynamicsConductor__CurrentTotalTime(self->conductor);
    self->totalTime.setAlpha(fader);
    RaceValueDisplayBase__update(&self->totalTime);

    if (self->lapTime.visible() && (self->lapTimes.visible() || self->entryTime.visible())) {
        self->lapTime.setVisible(self->m34 ^ 1);
    }

    self->display14A8.value = self->v51(entry);
    self->display14A8.setAlpha(fader);
    RaceValueDisplayBase__update(&self->display14A8);
    self->entryTime.value = entry->time;
    self->entryTime.setAlpha(fader);
    RaceValueDisplayBase__update(&self->entryTime);
    self->lapTimes.setAlpha(fader);
}
