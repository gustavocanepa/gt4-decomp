/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Returns 1 when car `chaser` is closing in on car `leader`: in the logger section the chaser last passed and in the
 * section before it, both cars have a recorded passing time, the chaser is behind (positive time gap) in both, and the
 * gap in the later section is smaller than in the earlier one. Returns 0 before the chaser has passed its first
 * section (lap 0, or lap 1 section 0) or when any time is missing (0x157529FF). Section numbers wrap to the last
 * section through the conductor's virtual section count. Used by RaceMonitor__setCarGapState for the gap marker. */
struct Progress {
    short lap;
    unsigned char section;
};
struct CarState {
    int pad0[0x4AC / 4];
    Progress progress;
};
struct Car {
    char pad0[0x104];
    CarState state;
};
struct SectionLog {
    char pad0[0xCDE0];
    int time[64][6];
    char pad[0xD400 - 0xCDE0 - 64 * 6 * 4];
    signed char count[64];
    signed char current[64]; // distinct table, as in ReportTimeDifference_Race
    signed char car[64][6];
};
struct VEntry {
    short delta;
    short index;
    int (*fn)(void *);
};
struct Conductor {
    int pad0[3];
    SectionLog log;
    char padEnd[0x10140 - 0xC - sizeof(SectionLog)];
    char *vtbl;
    int numberOfSections() {
        VEntry *e = (VEntry *)(vtbl + 0x150);
        return e->fn((char *)this + e->delta);
    }
    int previousSection(int section) {
        int prev = section - 1;
        if (prev < 0) prev = numberOfSections() - 1;
        return prev;
    }
    int carCount(int s) { return log.count[s]; }
    int carId(int s, int i) { return log.car[s][i]; }
    int carTime(int s, int i) { return log.time[s][i]; }
};
extern "C" Car *func_0034C190(Conductor *, int);

extern "C" int func_003FA508(Conductor *self, int chaser, int leader) {
    CarState *state = &func_0034C190(self, chaser)->state;
    func_0034C190(self, leader);
    if (state->progress.lap == 0) return 0;
    if (state->progress.lap == 1 && state->progress.section == 0) return 0;
    int section = self->previousSection(state->progress.section);
    int i;
    int timeChaser = 0x157529FF;
    int timeLeader = 0x157529FF;
    for (i = 0; i < self->carCount(section); i++) {
        int id = self->carId(section, i);
        if (id == chaser) timeChaser = self->carTime(section, i);
        else if (id == leader) timeLeader = self->carTime(section, i);
    }
    if (timeChaser == 0x157529FF) return 0;
    if (timeLeader == 0x157529FF) return 0;
    int gap = timeChaser - timeLeader;
    if (gap <= 0) return 0;
    int previousSection = self->previousSection(section);
    timeChaser = 0x157529FF;
    timeLeader = 0x157529FF;
    for (i = 0; i < self->carCount(previousSection); i++) {
        int id = self->carId(previousSection, i);
        if (id == chaser) timeChaser = self->carTime(previousSection, i);
        else if (id == leader) timeLeader = self->carTime(previousSection, i);
    }
    if (timeChaser == 0x157529FF) return 0;
    if (timeLeader == 0x157529FF) return 0;
    int previousGap = timeChaser - timeLeader;
    return previousGap > 0 && gap < previousGap;
}
