/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Pitmen::update (GT HD name): per-frame update of one team's pit crew
 * (inferred from the code).
 *
 * Steps the crew controller, and while the car is in the pit (mode 1)
 * starts or restarts the crew jobs the car reports. Then, for each of the
 * six crew members:
 * - picks the motion job (a negative job resets the member);
 * - for the jack man, ends the jack motion early once the car is ready to
 *   leave;
 * - for the tire men, derives the raise/drop weights from the motion time;
 * - advances the motion and reads the force curves and sound cues it
 *   carries, playing the cues for the team in view.
 */
struct Owner;
struct Car;
struct Motion;

struct Info { const char *name; float start, end; int count, extra; short *types; };
struct Msg { float v[4]; int flag; int val; };

struct MotionChannel {
    float time;
    char pad4[0x16C - 0x4];
    int flags;
    int playing;
    int queued;
};
struct CrewChannels { MotionChannel members[6]; char pad8D0[0x8D0 - 6 * 0x178]; };
struct MotionSlot { int id; char pad4[0xAA4 - 0x4]; };
struct CrewSpeed { float speed; char pad4[0xA0 - 0x4]; };
struct Latch { int now, prev; };
struct PrevSlot { int prev, pad; };

/* At self + 4. */
struct PitHead {
    char pad0[0x50];
    int entered[4];
    char pad60[0x9680 - 0x60];
    int mode[4];
};
/* At self + 8. */
struct CrewState {
    char pad0[0x9270];
    int jackState[4];
    char pad9280[0x96D0 - 0x9280];
    float forceX[24][2];
    float forceY[24][2];
    char pad9850[0x98B0 - 0x9850];
    Latch lowered[4];
};
/* At self + 0xC. */
struct LatchView {
    char pad0[0x60];
    int restarted[4];
    char pad70[0x98B0 - 0x70];
    PrevSlot lowered[4];  /* CrewState::lowered[].prev */
};

struct Pitmen {
    char pad0[0x2C4];
    char control[4][0x30];
    char pad384[0x3E4 - 0x384];
    CrewChannels crews[4];
    char pad2724[0x9140 - 0x2724];
    float blend[4][4];
    char pad9180[0x9260 - 0x9180];
    int jacked[4];
    char pad9270[0x94C0 - 0x9270];
    float raiseStart[4], raiseEnd[4], raiseRate[4];
    float dropStart[4], dropEnd[4], dropRate[4];
    float raise[6][4];
    float drop[4][4];
    char pad95C0[0x9640 - 0x95C0];
    float jackBias[4];
    char pad9650[0x9678 - 0x9650];
    int viewTeam;
    int pad967C;
    int effectsOn;
};

static inline PitHead *pitHead(Pitmen *p) { return (PitHead *)((char *)p + 4); }
static inline CrewState *crewState(Pitmen *p) { return (CrewState *)((char *)p + 8); }
static inline LatchView *latches(Pitmen *p) { return (LatchView *)((char *)p + 0xC); }

extern "C" char D_006A3098[], D_006A30A0[], D_006A30B0[], D_006A30C0[], D_006A30D0[], D_006A30E0[], D_006A30F0[];
extern "C" Car *func_0034C190(Owner *, int);
extern "C" void func_0040C130(void *, Car *, int, float, float);
extern "C" int func_0035BD10(Car *, unsigned char *, unsigned char *, unsigned char *);
extern "C" void func_003D3278(Pitmen *, int);
extern "C" void func_003D32B0(Pitmen *, int);
extern "C" void func_003D32E8(Pitmen *, int);
extern "C" void func_003D3320(Pitmen *, int);
extern "C" void func_003D5610(char *, int, Owner *, int, float) throw();
extern "C" int func_003CF5C8(Pitmen *, int, Car *, int, int) throw();
extern "C" int Pitmen__is_tireman(int) throw();
extern "C" int func_003CC960(int) throw();
extern "C" void func_003CF868(Pitmen *, int, int, int, float *, int *, Car *) throw();
extern "C" int func_0035BEB0(Car *);
extern "C" void func_003CB028(MotionChannel *) throw();
extern "C" Motion *Pitmen__getMotion(Pitmen *) throw();
extern "C" int GT4_Motion__MotionSetPlayer__getPlayListElementInformation(Info *, Motion *, int, float);
extern "C" int func_0057F238(const char *, const char *);
extern "C" float func_003447F8(Car *, float);
extern "C" int func_00427800(float *, int, float, float);
extern "C" void func_00429BC0(Motion *, Msg *);
extern "C" void func_00427820(void *);
extern "C" void GT4_Motion__MotionSetPlayer__set(void *, int, Motion *);
extern "C" int func_00429360(void *, int, const char *, float, float *, float);
extern "C" void func_003CF938(Pitmen *, int, int, float, float, float) throw();
extern "C" float func_00429740(void *, int, const char *, float, float, float);
extern "C" void func_00393428(int, int, float, float);
extern "C" int func_0035BE38(Car *);

static inline void init(Info *p, float z) { p->name = 0; p->start = z; p->end = z; p->count = 0; p->extra = 0; p->types = 0; }
static inline float fmax(const float &a, const float &b) { float r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline float fmin(float a, float b) { float r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline bool isBusy(MotionChannel *c) { return c->playing || c->queued; }

extern "C" void Pitmen__update(Pitmen *self, int team, Owner *owner, float dt) {
    int event = 0;
    int inPit = 1;
    unsigned char keep[3];
    PitHead *head = pitHead(self);
    Car *car = func_0034C190(owner, team);
    int mode = head->mode[team];
    CrewSpeed *speeds = (CrewSpeed *)((char *)self + 0x78AC);
    float speed = speeds[team].speed;
    func_0040C130(self->control[team], car, (unsigned)(mode - 2) < 3, dt, speed);
    if (mode == inPit) {
        event = func_0035BD10(car, &keep[0], &keep[1], &keep[2]);
        switch (event) {
        case 1:
            func_003D3278(self, team);
            func_003D32B0(self, team);
            func_003D32E8(self, team);
            func_003D3320(self, team);
            head->entered[team] = mode;
            break;
        case 3:
            latches(self)->restarted[team] = mode;
        case 2:
            if (!keep[0])
                func_003D3278(self, team);
            if (!keep[1])
                func_003D32B0(self, team);
            if (!keep[2])
                func_003D32E8(self, team);
            break;
        }
    }
    if (self->effectsOn)
        func_003D5610((char *)self + 0x7C5C, team, owner, event, dt);
    latches(self)->lowered[team].prev = crewState(self)->lowered[team].now;
    CrewState *state = crewState(self);
    state->lowered[team].now = 0;
    int lastJack = state->jackState[team];
    for (int i = 0; i < 6; i++) {
        int advance = 1;
        int job = func_003CF5C8(self, i, car, mode, team);
        MotionChannel *chan = &self->crews[team].members[i];
        int *motion = &((MotionSlot *)((char *)self + 0x38C4))[i].id;
        if (Pitmen__is_tireman(i))
            func_003CF868(self, job, i, team, &chan->time, motion, car);
        if (func_003CC960(i) && func_0035BEB0(car) == 1)
            self->jacked[team] = 1;
        if (job < 0) {
            self->jacked[team] = 0;
            state->jackState[team] = 0;
            chan->time = 0.0f;
            chan->flags = 0;
            func_003CB028(chan);
            if (Pitmen__is_tireman(i)) {
                state->forceX[team * 4 + i][0] = 0.0f;
                state->forceX[team * 4 + i][1] = 0.0f;
                state->forceY[team * 4 + i][0] = 0.0f;
                state->forceY[team * 4 + i][1] = 0.0f;
            }
            continue;
        }
        if (func_003CC960(i)) {
            if (job == 1)
                state->jackState[team] = job;
            else
                state->jackState[team] = 0;
            Info info;
            init(&info, 0.0f);
            GT4_Motion__MotionSetPlayer__getPlayListElementInformation(&info, Pitmen__getMotion(self), *motion, chan->time);
            if (info.name && !func_0057F238(info.name, D_006A3098)) {
                float ready = func_003447F8(car, 0.0f) + self->jackBias[team];
                ready = fmin(fmax((ready - 0x1.39581p-1f) / 0x1.28f5cp-2f, 0x1.47ae14p-7f), 0x1.fae146p-1f);
                if (job < 2) {
                    if (info.start + (info.end - info.start) * ready < chan->time) {
                        advance = 0;
                        if (team == self->viewTeam)
                            state->lowered[team].now = 1;
                    }
                } else {
                    chan->time = chan->time + 2.0f * (info.end - chan->time) - dt;
                }
            }
        }
        if (Pitmen__is_tireman(i)) {
            float time = chan->time;
            if (time < self->raiseStart[i]) {
                self->raise[team][i] = 1.0f;
                self->drop[team][i] = 0.0f;
            } else if (time < self->raiseEnd[i]) {
                float weight = (self->raiseEnd[i] - time) * self->raiseRate[i];
                self->drop[team][i] = 0.0f;
                self->raise[team][i] = weight;
            } else if (time < self->dropStart[i]) {
                self->raise[team][i] = 0.0f;
                self->drop[team][i] = 0.0f;
            } else if (time < self->dropEnd[i]) {
                self->raise[team][i] = 0.0f;
                self->drop[team][i] = 1.0f - (self->dropEnd[i] - chan->time) * self->dropRate[i];
            } else {
                self->raise[team][i] = 0.0f;
                self->drop[team][i] = 1.0f;
            }
        }
        if (advance && !isBusy(chan)) {
            float from = chan->time;
            Msg msg;
            func_00427800(msg.v, *motion, from, dt);
            msg.val = job;
            msg.flag = 1;
            func_00429BC0(Pitmen__getMotion(self), &msg);
            float to = msg.v[0];
            chan->time = to;
            int player[4];
            func_00427820(player);
            GT4_Motion__MotionSetPlayer__set(player, 0, Pitmen__getMotion(self));
            if (Pitmen__is_tireman(i)) {
                float forceX = 0.0f;
                float forceY = 0.0f;
                float value;
                if (func_00429360(player, *motion, D_006A30A0, to, &value, self->blend[team][i]) &&
                    __builtin_fabsf(value) > 0x1.47ae14p-7f)
                    forceX += value;
                if (func_00429360(player, *motion, D_006A30B0, to, &value, self->blend[team][i]) &&
                    __builtin_fabsf(value) > 0x1.47ae14p-7f)
                    forceY += value;
                func_003CF938(self, team, i, dt, forceX, forceY);
            }
            if (team == self->viewTeam) {
                float cueA = func_00429740(player, *motion, D_006A30C0, from, to, dt);
                float cueB = func_00429740(player, *motion, D_006A30D0, from, to, dt);
                float cueC = func_00429740(player, *motion, D_006A30E0, from, to, dt);
                float cueD = func_00429740(player, *motion, D_006A30F0, from, to, dt);
                if (0.0f < cueA)
                    func_00393428(0x43, 0x40, 1.0f, 1.0f);
                if (0.0f < cueB)
                    func_00393428(0x3F, 0x40, 1.0f, 1.0f);
                if (0.0f < cueC)
                    func_00393428(0x40, 0x40, 1.0f, 1.0f);
                if (0.0f < cueD)
                    func_00393428(0x42, 0x40, 1.0f, 1.0f);
            }
        }
        if (!isBusy(chan) && team == self->viewTeam && func_003CC960(i) && lastJack != state->jackState[team])
            func_00393428(0x45, 0x40, 1.0f, 1.0f);
    }
    if (team == self->viewTeam && func_0035BE38(car))
        func_00393428(0x41, 0x40, 1.0f, 1.0f);
}
