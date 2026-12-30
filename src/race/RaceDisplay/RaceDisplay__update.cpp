/* compiler: ee-gcc2.96-no-strict-aliasing */
/* RaceDisplay::update(float) (GT HD name; vtable slot 1). The in-race HUD's per-frame update:
 * initialises the display on first use, fades the tooltip with the race monitor (+0xC), rebuilds
 * the information message when the monitor's message changes, refreshes the time/lap/rank
 * elements and the race events queued on the organisation (events 10 and 9), feeds the meter
 * panel at +0x14 (speed, temperature, rpm, gear, boost, odometer, tire-wear colours by drive
 * layout, and the energyMonitor energy/charge values of the Toyota Prius panel), the energy monitor at
 * +0x3B4C (func_00368420's flag byte, see func_00368628) and updates the message, icon, logo,
 * tooltip and music elements. Field names other than the GT HD ones are inferred from the code.
 * The panel's byte fields are written through small inline setters taking an int, as retail's
 * word loads of the colour tables show; tooltip's address is formed in several places and gcse
 * merges it into the spilled pointer retail keeps at sp+0x20. */
#include "types.h"

#include "race/race_display_update.h"

extern Global *D_00622F4C;
extern char PDISTD__UNIT_MANAGER[];
extern const s32 D_006A0690[];
extern const s32 D_006A06A0[];

extern "C" {
void func_0039BBE0();
void func_0039BCA8(RaceDisplay *);
void func_0039BD50(RaceDisplay *);
void func_0039CDA8(RaceDisplay *, s32, f32);
void func_0039E9B0(RaceDisplay *);
void func_0039EC40(RaceDisplay *);
void func_0039ECD0(RaceDisplay *, Entry *);
void func_0039EE78(RaceDisplay *);
s8 func_0039F0C0(RaceDisplay *, s32);
void RaceDisplayGeneralTimeEvent__structor_2(RaceDisplay *, Organization *, s32);
void RaceDisplayGeneralTimeEvent__structor_3(RaceDisplay *, Organization *, s32);
void RaceDisplayLapDiffEvent__structor_1(RaceDisplay *, Organization *, s32);
void RaceDisplayTimeDiffEvent__structor_1(RaceDisplay *, Organization *, s32);
void func_003A0600(RaceDisplay *, Organization *, s32);
void func_003A06B0(RaceDisplay *, Organization *);
void func_003A0900(RaceDisplay *, Organization *);
void func_003A1330(RaceDisplay *);
s32 RaceDisplay__is_play_mode(RaceDisplay *);
void GTMiniLogo__update(void *);
void RaceMessageDisplay__update(void *, f32);
void RaceMessageDisplay__setMessage(void *, s32, f32, f32);
void RaceEventDisplay__clear(void *, f32);
void RaceEventDisplay__update(void *, f32);
void RaceCarIconDisplay__update(void *, f32);
void AutomaticFader__update(Fader *, f32);
void func_003AA850(Hybrid *, s32);
void func_003AA8D0(Hybrid *, s32);
void func_003AA9B8(Hybrid *, s32);
void func_003AAA38(Hybrid *, s32);
void RaceRichCountDisplay__setCount(void *, s32);
void RaceTooltipDisplay__update(Tip *, f32);
void RaceMusicDisplay__virtual_09(void *, f32);
s32 RaceEventQueue__get(Queue *, s32, void *, s32);
s32 RaceEventQueue__check(Queue *, s32, void *, s32);
void func_003BEE58(void *, f32);
s32 func_003D8B48(Monitor *);
void func_003DD7D8(f32 *, f32);
u32 func_003434C8(void *);
s32 Automobile__GetExplicitCurrentLap(Automobile *);
s32 func_00343BE0(Automobile *);
s32 func_00344630(Automobile *);
s32 func_00344638(Automobile *);
s32 func_00344640(Automobile *);
s32 func_00344658(Automobile *);
f32 func_00344680(Automobile *, void *);
f32 func_00344698(Automobile *);
f32 func_003446A0(Automobile *);
f32 func_003446B0(Automobile *);
void Automobile__GetTireWearGaugeColor(Automobile *, s32, u8 *, u8 *, u8 *);
f32 func_003451B0(Automobile *);
s32 func_003451D8(Automobile *);
s32 func_00350F30(Automobile *);
s32 func_00354E38(Automobile *);
f32 func_00354E58(Automobile *);
f32 func_00354E60(Automobile *);
s32 func_00354E68(Automobile *);
f32 func_00354E98(Automobile *);
f32 func_00354EA8(Automobile *);
u8 *func_00359538(Automobile *);
s32 func_0035BEB0(Automobile *);
s32 TireWearParameters__isAvailable(void *);
s32 func_003683A8(Automobile *);
void func_00368420(Automobile *, s8 *);
s32 func_00368498(Automobile *);
s32 func_003684E8(Automobile *);
f32 ToyotaPrius_GetGasConsumption(Automobile *);
s32 func_003F3758(Automobile *);
f32 func_00472940(char *, f32);
}

void RaceDisplay::update(f32 dt) {
    Organization *org;
    s32 index;
    Entry *entry;
    Automobile *car;

    if (!initialized) {
        initialize();
    } else if (m3F) {
        func_0039BBE0();
    }
    func_0039EC40(this);
    if (!flags40.byte[0]) {
        flags40.word = (flags40.word & ~0xFF) | 1;
        func_0039BD50(this);
    }
    Fader *fader = &this->fader;
    if (monitor) {
        monitor->rate = fader->value;
        s32 mode = monitor->mode;
        if (monitor->active) {
            switch (mode) {
            case 0:
                func_0039CDA8(this, 0, 0.25f);
                clear();
                break;
            case 1:
                break;
            case 2:
                func_0039CDA8(this, 1, 0.25f);
                clear();
                break;
            }
        }
        tooltip.setAlpha(monitor->mode == 1 ? 1.0f : monitor->rate);
    }

    if (flags44.byte[0]) {
        flags44.word &= ~0xFF;
        RaceEventDisplay__clear((char *)this + 0x2F2C, 0.1f);
        RaceMessageDisplay__setMessage((char *)this + 0x2DDC, m4C, 0.0f, 0.0f);
        if (!m4C && monitor) {
            RaceMessageDisplay__setMessage((char *)this + 0x2DDC, func_003D8B48(monitor), 0.0f, 0.0f);
        }
    } else if (!m4C && monitor) {
        s32 changed = 1;
        if (monitor->flagsA8.byte[1]) {
            monitor->flagsA8.word &= 0xFFFF00FF;
        } else {
            changed = 0;
        }
        if (changed) {
            RaceEventDisplay__clear((char *)this + 0x2F2C, 0.1f);
            RaceMessageDisplay__setMessage((char *)this + 0x2DDC, func_003D8B48(monitor), 0.0f, 0.0f);
        }
    }

    org = this->org;
    index = carIndex;
    RaceDisplayGeneralTimeEvent__structor_2(this, org, index);
    m1584 = org->m968;
    RaceDisplayGeneralTimeEvent__structor_3(this, org, index);
    if (RaceDisplay__is_play_mode(this)) {
        flags44.byte[3] <<= 1;
        if (org->activeCount() > 0) {
            flags44.byte[3] |= 1;
        }
        if (flags44.byte[3] == 1) {
            func_003A1330(this);
        }
    }
    RaceDisplayLapDiffEvent__structor_1(this, org, index);
    RaceDisplayTimeDiffEvent__structor_1(this, org, index);
    func_003A0600(this, org, index);
    func_003A06B0(this, org);
    func_003A0900(this, org);
    func_0039E9B0(this);
    {
        void *event;
        s32 i;
        s32 n = org->nEvents;
        for (i = 0; i < n; i++) {
            if (RaceEventQueue__check(&org->queue, 10, &event, i)) {
                onRaceEvent10(*org);
            }
        }
        if (RaceEventQueue__get(&org->queue, 9, 0, 0)) {
            onRaceEvent9(*org);
        }
    }
    if (m33 != D_00622F4C->m39DF4) {
        func_0039BCA8(this);
    }
    entry = org->list->entries[carIndex];
    car = entry->car;
    if (!org->mC4 || (s32)org->mC8 >= 60) {
        update_automobile_message(*car);
    }
    {
        Msg *m = &message;
        RaceMessageDisplay__update(m, dt);
        m->alpha = fader->value;
    }
    update_rank(dt, *org);
    RaceRichCountDisplay__setCount(lapCount, Automobile__GetExplicitCurrentLap(car));
    func_0039ECD0(this, entry);
    AutomaticFader__update(fader, dt);
    if (panel) {
        s32 wear;
        Car14 *c14 = &car->c14;
        panel->update(dt);
        panel->setSpeed((f32)func_00350F30(car));
        panel->setTemperature(func_00472940(PDISTD__UNIT_MANAGER, car->m6C8));
        panel->setRpm(func_003446B0(car));
        panel->setGear(car->m624);
        panel->setMode(c14->b40);
        panel->setShift(func_00343BE0(car));
        panel->setLamp(func_003F3758(car) != 0);
        { s32 f = c14->b41 != 0; panel->setFlag(f); }
        panel->setBoost(-func_003451B0(car) * 0x1.a1f58ep-4f);
        panel->setF24(func_00344698(car));
        panel->setF28(func_003446A0(car));
        {
            s32 odo = func_003434C8(car->odo) / 10;
            panel->setOdometer(odo > 999999 ? 999999 : odo);
        }
        func_00344658(car);
        wear = func_00344630(car);
        panel->setWearColor(D_006A0690[wear]);
        if (wear < func_00344638(car)) {
            wear = func_00344638(car);
        }
        panel->setWearPeakColor(D_006A0690[wear]);
        panel->setGauge20(D_006A06A0[func_00344640(car)]);
        panel->setGauge21(func_00354E68(car) ? 3 : 0);
        panel->setGauge22(D_006A06A0[func_00344658(car)]);
        if (func_003451D8(car)) {
            s32 tires;
            s32 boost;
            f32 charge;
            panel->setTireMode(1);
            tires = TireWearParameters__isAvailable((char *)conductor + 4);
            panel->setTireWearAvailable(tires);
            if (tires) {
                s32 i;
                switch (*func_00359538(car)) {
                case 0: {
                    u8 r, g, b;
                    for (i = 0; i < 4; i++) {
                        Automobile__GetTireWearGaugeColor(car, i, &r, &g, &b);
                        panel->setTireColor(i, r, g, b);
                    }
                    break;
                }
                case 2: {
                    u8 r, g, b;
                    for (i = 0; i < 4; i++) {
                        Automobile__GetTireWearGaugeColor(car, i < 2 ? 0 : i - 1, &r, &g, &b);
                        panel->setTireColor(i, r, g, b);
                    }
                    break;
                }
                case 3: {
                    u8 r, g, b;
                    for (i = 0; i < 4; i++) {
                        Automobile__GetTireWearGaugeColor(car, i < 3 ? i : 2, &r, &g, &b);
                        panel->setTireColor(i, r, g, b);
                    }
                    break;
                }
                case 1: {
                    u8 r, g, b;
                    for (i = 0; i < 4; i++) {
                        Automobile__GetTireWearGaugeColor(car, i >> 1, &r, &g, &b);
                        panel->setTireColor(i, r, g, b);
                    }
                    break;
                }
                }
            }
            boost = func_00354E38(car);
            panel->setBoostCount(boost);
            if (boost) {
                panel->setEnergy0(func_00354E60(car));
                panel->setEnergy1(func_00354E58(car));
            }
            charge = func_00354E98(car);
            {
                s32 on = 1;
                if (!(charge > 0.0f)) {
                    on = 0;
                }
                panel->setCharging(on);
                if (on) {
                    panel->setCharge0(charge);
                    panel->setCharge1(func_00354EA8(car));
                }
            }
        } else {
            panel->setTireMode(0);
            panel->setTireWearAvailable(0);
            panel->setBoostCount(0);
            panel->setCharging(0);
        }
        panel->setFuel((f32)func_003684E8(car) * 0.1f);
        panel->setConsumption(ToyotaPrius_GetGasConsumption(car));
    }
    {
        Lamp *lamp = &energyLamp;
        s32 on;
        func_003DD7D8(&m17B8, car->m6C8);
        m1740 = org->m920;
        m17B0 = m17B8;
        on = func_0035BEB0(car) == 1;
        lamp->flags.word = (lamp->flags.word & ~0xFF) | on;
        if (on) {
            lamp->a = func_00354E60(car);
            lamp->b = func_00354E58(car);
        }
    }
    {
        f32 slip = func_00344680(car, m48);
        if (slip != 0.0f) {
            flags44.word = (flags44.word & 0xFF00FFFF) | 0x10000;
        }
        Gauge *g = &slipGauge;
        g->angle = slip * -90.0f;
        g->alpha = fader->value;
    }
    if (func_003683A8(car)) {
        {
            Hybrid *h = &energyMonitor;
            s8 state[4];
            h->flags.word = (h->flags.word & ~0xFF) | 1;
            func_00368420(car, state);
            func_003AA850(h, state[0]);
            func_003AA8D0(h, state[1]);
            func_003AA9B8(h, state[2]);
            func_003AAA38(h, state[3]);
            h->level = (f32)func_00368498(car) * 0.125f;
        }
    }
    RaceMessageDisplay__update((char *)this + 0x23DC, dt);
    RaceMessageDisplay__update((char *)this + 0x291C, dt);
    func_003BEE58((char *)this + 0x1108, dt);
    if (dt > 0.0f) {
        RaceCarIconDisplay__update((char *)this + 0x2D14, dt);
        GTMiniLogo__update((char *)this + 0x1170);
        RaceEventDisplay__update((char *)this + 0x17BC, dt);
        RaceMessageDisplay__update((char *)this + 0x252C, dt);
        RaceMessageDisplay__update((char *)this + 0x267C, dt);
        RaceMessageDisplay__update((char *)this + 0x27CC, dt);
        RaceMessageDisplay__update((char *)this + 0x2A6C, dt);
        RaceMessageDisplay__update((char *)this + 0x2BBC, dt);
        RaceMessageDisplay__update((char *)this + 0x11B0, dt);
    }
    RaceTooltipDisplay__update(&tooltip, dt);
    RaceMusicDisplay__virtual_09((char *)this + 0x3EEC, dt);
    if (isReplay()) {
        func_0039EE78(this);
    }
    m30 = func_0039F0C0(this, 1);
}
