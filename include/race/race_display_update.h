#ifndef GT4_RACE_DISPLAY_UPDATE_H
#define GT4_RACE_DISPLAY_UPDATE_H

#include "types.h"
struct DynamicsConductor;

/* Shared EE view for the per-frame HUD and time-display refresh. The remaining
 * fields are intentionally opaque; the identified virtual slots use the original ABI. */
union Flags {
    u32 word;
    u8 byte[4];
};

class PanelBase {
public:
    char pad0[0x14];
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void update(f32 dt);                    /* 9 */
    virtual void slot10();
    virtual void slot11();
    virtual void setTemperature(f32 v);             /* 12 */
    virtual void slot13();
    virtual void setSpeed(f32 v);                   /* 14 */
    virtual void slot15();
    virtual void slot16();
    virtual void setRpm(f32 v);                     /* 17 */
    virtual void setGear(s32 v);                    /* 18 */
    virtual void setShift(s32 v);                   /* 19 */
    virtual void slot20(s32 v);                     /* 20 */
    virtual void setLamp(s32 v);                    /* 21 */
    virtual void slot22();
    virtual void setMode(s32 v);                    /* 23 */
    virtual void setFlag(s32 v);                    /* 24 */
    virtual void slot25();
    virtual void setBoost(f32 v);                   /* 26 */
    virtual void setOdometer(u32 v);                /* 27 */
    virtual void setTireWearAvailable(s32 v);       /* 28 */
    virtual void setTireColor(s32 i, u8 r, u8 g, u8 b); /* 29 */
    virtual void setEnergy0(f32 v);                 /* 30 */
    virtual void setEnergy1(f32 v);                 /* 31 */
    virtual void setCharge1(f32 v);                 /* 32 */
    virtual void setCharge0(f32 v);                 /* 33 */
    virtual void setFuel(f32 v);                    /* 34 */
    virtual void setConsumption(f32 v);             /* 35 */
};

class Panel : public PanelBase {
public:
    Flags flags18;
    Flags flags1C;
    s8 b20;
    s8 b21;
    s8 b22;
    char pad23;
    f32 f24;
    f32 f28;

    void setF24(f32 v) { f24 = v; }
    void setF28(f32 v) { f28 = v; }
    void setTireMode(s32 v) { flags18.word = (flags18.word & 0xFFFF00FF) | (v << 8); }
    void setBoostCount(s32 v) { flags18.word = (flags18.word & 0xFFFFFF) | (v << 24); }
    void setCharging(s32 v) { flags1C.word = (flags1C.word & ~0xFF) | v; }
    void setWearColor(s32 c) { flags1C.byte[3] = c; }
    void setWearPeakColor(s32 c) { flags1C.byte[2] = c; }
    void setGauge20(s32 c) { b20 = c; }
    void setGauge21(s32 c) { b21 = c; }
    void setGauge22(s32 c) { b22 = c; }
};

struct Monitor {
    char pad0[0x28];
    s32 mode;
    char pad2C[4];
    s32 active;
    char pad34[0x84 - 0x34];
    f32 rate;
    char pad88[0xA8 - 0x88];
    Flags flagsA8;
};

struct Car14 { char pad0[0x40]; s8 b40; s8 b41; };

struct Automobile {
    char pad0[4]; DynamicsConductor *conductor; char pad8[0x14 - 8];
    Car14 c14;
    char pad56[0x624 - 0x56];
    u8 m624;
    char pad625[0x6C8 - 0x625];
    f32 m6C8;
    char pad6CC[0x6DC - 0x6CC];
    char odo[4];
};

struct Entry {
    char pad0[0x18]; Automobile *car;
    char pad1C[0x11DC - 0x1C]; s32 time;
};
struct EntryList { char pad0[8]; Entry **entries; };
struct Queue { char pad[4]; };

struct Organization {
    char pad0[0x60];
    EntryList *list;
    char pad64[0xC4 - 0x64];
    s32 mC4;
    f32 mC8;
    char padCC[0xF4 - 0xCC];
    Queue queue;
    char padF8[0x906 - 0xF8];
    u8 nEvents;
    char pad907[0x916 - 0x907];
    u8 m916;
    char pad917[0x920 - 0x917];
    f32 m920;
    char pad924[0x968 - 0x924];
    s32 m968;

    s32 activeCount() const { return m916; }
};

struct Fader { f32 value; };
class RaceDisplayObject {
public:
    Flags flags;
    char pad4[8];
    f32 alpha;

    bool visible() const { return flags.byte[0]; }
    void setVisible(s32 v) { flags.word = (flags.word & ~0xFF) | v; }
    void setAlpha(const Fader *fader) { alpha = fader->value; }
};

class RaceTimeValueDisplay : public RaceDisplayObject {
public:
    char pad10[0x6C - 0x10];
    s32 value;

};


struct Msg { char pad[0xC]; f32 alpha; char pad10[0x150 - 0x10]; };
struct Tip {
    char pad[0xC];
    f32 alpha;
    void setAlpha(f32 a) { alpha = a; }
};
struct Gauge { char pad0[0xC]; f32 alpha; char pad10[0xC]; f32 angle; };
struct Hybrid { char pad0[0x20]; f32 level; Flags flags; };
struct Lamp { Flags flags; char pad4[0x1C]; f32 a; f32 b; };
struct Global { char pad[0x39DF4]; s32 m39DF4; };

class RaceDisplayVBase {
public:
    virtual void cleanup();
    virtual void update(f32 dt);
    virtual void render(void *);
    virtual void DMAsafe();
    virtual void setOrganization(void *);
    virtual void setRaceMonitor(void *);
    virtual void setRaceMode(s32);
    virtual void setRunMode(s32);
    virtual void initialize();                                  /* 8 */
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void update_rank(f32 dt, Organization &org);        /* 25 */
    virtual void update_automobile_message(Automobile &car);    /* 26 */
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35();
    virtual void onRaceEvent10(Organization &org);                  /* 36 */
    virtual void onRaceEvent9(Organization &org);                   /* 37 */
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual s32 get_session_best_time(Entry &entry) const; virtual void v52();
    virtual void clear();                                       /* 53 */
};

class RaceDisplay : public RaceDisplayVBase {
public:
    virtual void cleanup();     /* defined elsewhere: the vtable is the original's data */
    virtual void update(f32 dt);
    bool isReplay() const { return m20 >= 2; }

    Organization *org;
    char pad8[4];
    Monitor *monitor;
    DynamicsConductor *conductor;
    Panel *panel;
    char pad18[8];
    u32 m20;
    char pad24[0x2E - 0x24];
    s8 carIndex;
    char pad2F;
    s8 m30;
    char pad31[2];
    u8 m33;
    u8 m34;
    char pad35[0x3E - 0x35];
    u8 initialized;
    u8 m3F;
    Flags flags40;
    Flags flags44;
    char m48[4];
    s32 m4C;
    char pad50[0xBC - 0x50];
    Fader fader;
    char padC0[0x10E4 - 0xC0];
    Gauge slipGauge;
    char pad1104[0x1300 - 0x1104];
    char lapCount[0x13F0 - 0x1300];
    RaceDisplayObject lapTimes;
    char pad1400[0x1438 - 0x13F0 - sizeof(RaceDisplayObject)];
    RaceTimeValueDisplay totalTime;
    char pad14A8[0x14A8 - 0x1438 - sizeof(RaceTimeValueDisplay)];
    RaceTimeValueDisplay display14A8;
    char pad1518[0x1584 - 0x14A8 - sizeof(RaceTimeValueDisplay)];
    s32 m1584;
    RaceTimeValueDisplay entryTime;
    RaceTimeValueDisplay lapTime;
    char pad1668[0x1740 - 0x15F8 - sizeof(RaceTimeValueDisplay)];
    f32 m1740;
    char pad1744[0x17B0 - 0x1744];
    f32 m17B0;
    char pad17B4[4];
    f32 m17B8;
    char pad17BC[0x228C - 0x17BC];
    Msg message;
    char pad23DC[0x2D78 - 0x23DC];
    Lamp energyLamp;
    char pad2DA0[0x2DA0 - 0x2D78 - sizeof(Lamp)];
    Tip tooltip;
    char pad2DB0[0x3B4C - 0x2DB0];
    Hybrid energyMonitor;
};

#endif
