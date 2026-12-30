/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Called from RaceDisplay::update(float) with the player's entry: refreshes the race-time
 * value displays. The car's lap time (+0x15F8) and the conductor's total race time (+0x1438)
 * are set, faded with the display's fader (+0xBC) and updated; the lap time is then switched
 * to the inverse of the flag at +0x34 when it is shown together with the lap-times list
 * (+0x13F0) or the entry's time (+0x1588). The display at +0x14A8 takes the value of virtual
 * slot 51 for the entry, the entry-time display takes the entry's time (+0x11DC); both are
 * faded and updated, and the lap-times list takes the fader's alpha. Field names are inferred
 * from the code. */
#include "race/race_display_update.h"

extern "C" {
void RaceValueDisplayBase__update(void *);
s32 func_003445F0(Automobile *);
u32 DynamicsConductor__CurrentTotalTime(DynamicsConductor *);
}

extern "C" void func_0039ECD0(RaceDisplay *self, Entry *entry) {
    RaceTimeValueDisplay *lap = &self->lapTime;
    lap->value = func_003445F0(entry->car);

    Fader *fader = &self->fader;
    lap->setAlpha(fader);
    RaceValueDisplayBase__update(lap);
    s32 now = DynamicsConductor__CurrentTotalTime(self->conductor);
    RaceTimeValueDisplay *total = &self->totalTime;
    total->value = now;
    total->setAlpha(fader);
    RaceValueDisplayBase__update(total);

    if (lap->visible() && (self->lapTimes.visible() || self->entryTime.visible())) {
        lap->setVisible(self->m34 ^ 1);
    }

    RaceTimeValueDisplay *disp = &self->display14A8;
    disp->value = self->get_session_best_time(*entry);
    disp->setAlpha(fader);
    RaceValueDisplayBase__update(disp);
    RaceTimeValueDisplay *time = &self->entryTime;
    time->value = entry->time;
    time->setAlpha(fader);
    RaceValueDisplayBase__update(time);
    self->lapTimes.setAlpha(fader);
}
