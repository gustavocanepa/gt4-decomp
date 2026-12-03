/* compiler: ee-gcc2.96-no-strict-aliasing */
#define GT4_CXX
#include "gt4/RaceBase.h"
struct Packet {                  /* 0x20 bytes, filled by the controller */
    unsigned char m0;
    unsigned char mode;          /* 0x01 */
    char pad2[2];
    short steer;                 /* 0x04 */
    char pad6;
    unsigned char boost;         /* 0x07 */
    char pad8[8];
    unsigned char event;         /* 0x10 */
    char pad11[3];
    unsigned char msg;           /* 0x14 */
    unsigned char msgArg;        /* 0x15 */
    char pad16[10];
};

struct Control {                 /* AutomobileControl packet */
    char pad0[3];
    unsigned char kind;          /* 0x03 */
    char pad4[0xC];
    unsigned char keys[4];       /* 0x10 */
    unsigned char extra[2];      /* 0x14 */
    char pad16[10];
};

struct SteerParam { char pad[0xB]; unsigned char order; unsigned char gain; char pad1C[19]; };
struct SteerTable { char pad[0x7F]; SteerParam p[3]; };
extern SteerTable D_00622110;
extern float D_006207B4;
static inline SteerTable *settings() { return &D_00622110; }
static inline SteerParam *steerParam(int i) { return &settings()->p[i]; }

struct World { char pad[0x84]; RaceBase *race; };
struct Config {
    char pad[0x32];
    unsigned char mode;          /* 0x32 */
    char pad33[0x10D3 - 0x33];
    unsigned char m10D3;
    float m10D4;
};

struct W {
    char pad0[0x440];
    unsigned char player;        /* 0x440 */
    unsigned char m441;
    char pad442[0x454 - 0x442];
    short steer0;                /* 0x454 */
    short steer1;                /* 0x456 */
    char pad458[0x45C - 0x458];
    float m45C;
    char pad460;
    unsigned char m461;
    char pad462[4];
    unsigned char state;         /* 0x466 */
    unsigned char m467;
    float m468;
    char pad46C[0x488 - 0x46C];
    float m488;
    float m48C;
    char pad490[0x4E0 - 0x490];
    float m4E0;
    unsigned char m4E4;
    char pad4E5[3];
    float m4E8;
    char pad4EC[0x522 - 0x4EC];
    unsigned char m522;
};

/* RaceInput (include/gt4/RaceInput.h) with the control getter returning nothing. */
class Input {
    char pad[0xD0];
public:
    virtual ~Input();
    virtual int fetch();
    virtual int feedback();
    virtual int getAutomobileConfig(void *);
    virtual void getAutomobileControl(Packet &, Control *);
};

/* DynamicsConductor's virtual functions up to slot 24 (include/gt4/DynamicsConductor.h lists them;
   it has no C++ class yet). */
class Conductor {
    char pad[0x10140];
public:
    virtual void ReportTimeDifference();
    virtual void InitializeStandings();
    virtual void ComputeStandings();
    virtual void ControlEnemySpeed(void *, void *, float);
    virtual ~Conductor();
    virtual int isDataLoggerSupported();
    virtual int isDataLoggerStandingStart();
    virtual int isDataLoggerMultiLap();
    virtual int getDataLoggerSection(void *, int);
    virtual int getStartingFormat();
    virtual int SetTireWearParameters(void *);
    virtual int SetSlowCarBoostParameters(void *);
    virtual void processCollision_();
    virtual void ProcessLapTimeCommonPre();
    virtual void ProcessLapTimeCommonPost();
    virtual int GetLapTimeCorrection(int);
    virtual void SetLapTimeCorrection(int, int);
    virtual void IssuePassingGate(int, int, int, unsigned int, unsigned int);
    virtual void ProcessCheckPoint(int, int, int, unsigned int, unsigned int, unsigned int);
    virtual void ProcessLap0ControlLine(int, float, unsigned int, unsigned int);
    virtual void ProcessControlLine(int, int, unsigned int, unsigned int, unsigned int, float, unsigned int);
    virtual void ProcessStartLine(int, float, unsigned int, unsigned int);
    virtual void ProcessGoalLine(int, int, unsigned int, unsigned int, unsigned int);
    virtual void RunTimeJudgement(int, int);
    virtual void recordOneLapGhostControl(Input *, Packet &);
};
struct Self {
    World *world;                /* 0x00 */
    Conductor *conductor;        /* 0x04 */
    char pad8[4];
    Input *input;            /* 0x0C */
    Config *config;              /* 0x10 */
    char sub[0x104 - 0x14];      /* 0x14 */
    W w;                         /* 0x104 */
};

extern "C" {
void AutomobileControl__clearPacket(Control *);
void func_005A48D8(void *, int, int);
void func_0035BFE8(Self *, unsigned char *);
void func_003F19E0(Self *, int, int, int);
void func_003484D0(W *, Packet *);
void func_003F3400(Self *, Packet *);
void func_00465078(void *);
void func_00469E58(void *);
void func_00349F48(Self *, Packet *);
void func_00349F80(Self *);
void func_00343CF8(Self *, float);
void func_00350C20(Self *);
float func_0035A540(Self *, int);
void func_0035A618(Self *, int, float);
float func_00348800(float);
}

extern "C" void func_00349FD0(Self *self)
{
    Packet pkt;
    Control ctl;
    W *w = &self->w;
    unsigned char *k = ((unsigned char *)self->conductor + w->player * 4) + 0xF910;
    int update;

    AutomobileControl__clearPacket(&ctl);
    func_005A48D8(ctl.keys, 0, 0x10);
    if (k[0] != 0) {
        ctl.keys[0] = k[0];
        ctl.keys[1] = k[1];
        ctl.keys[2] = k[2];
        ctl.keys[3] = k[3];
        k[0] = 0;
        k[1] = 0;
        k[2] = 0;
        k[3] = 0;
    }
    ctl.kind = 4;
    if (w->state < 2) {
        k = ((unsigned char *)self->conductor + w->player * 4) + 0xF8F8;
        if (k[0] != 0) {
            ctl.extra[0] = k[0];
            ctl.extra[1] = k[1];
            k[0] = 0;
            k[1] = 0;
        }
        ctl.kind = 6;
    }
    {
        self->input->getAutomobileControl(pkt, &ctl);
    }
    if (pkt.event != 0)
        func_0035BFE8(self, &pkt.event);
    if (w->state < 2 && pkt.msg != 0)
        func_003F19E0(self, w->player, pkt.msg, pkt.msgArg);
    if (w->m441 == 0) {
        self->conductor->recordOneLapGhostControl(self->input, pkt);
    }
    float boost = self->config->m10D4;
    if (pkt.boost != 0 && w->m467 == 0 && boost > 0.0f && w->m4E0 > 0.0f) {
        w->m4E4 = 6;
        w->m4E8 *= boost + 1.0f;
    }
    w->m461 = 1;
    update = 0;

    int idx;
    if (pkt.mode == 6)
        idx = self->config->m10D3 != 0 ? 2 : 1;
    else
        idx = 0;
    SteerTable *t = &D_00622110;
    int d0 = 0;
    int order = t->p[idx].order;
    int d1 = 0;
    int gain = t->p[idx].gain;
    if (self->world->race->virtual_81())
        gain += 2;
    if (order != 0) {
        d0 = pkt.steer - w->steer0;
        d1 = w->steer0 - w->steer1;
        if (self->world->race->getConsoleInputInterval() > 0) {
            int mid = (pkt.steer + w->steer1) / 2;
            d0 = pkt.steer - mid;
            d1 = mid - w->steer1;
        }
    }
    w->steer1 = w->steer0;
    w->steer0 = pkt.steer;
    if (order != 0) {
        int s = pkt.steer + gain * d0;
        if (order >= 2)
            s += gain * gain * (d0 - d1);
        if (s > 0x1000)
            s = 0x1000;
        else if (s < -0x1000)
            s = -0x1000;
        pkt.steer = s;
    }

    switch ((signed char)w->state) {
    case 0:
        func_003484D0(w, &pkt);
        if (w->m467 == 0) {
            func_00465078(self->sub);
            func_00349F48(self, &pkt);
            func_00469E58(self->sub);
        } else {
            func_003F3400(self, &pkt);
            func_00469E58(self->sub);
            func_00349F80(self);
            update = 1;
        }
        break;
    case 1:
        func_003484D0(w, &pkt);
        func_003F3400(self, &pkt);
        update = 1;
        func_00349F80(self);
        break;
    case 2:
        func_003F3400(self, &pkt);
        update = 1;
        func_00349F80(self);
        break;
    }
    if (self->config->mode == 4 && w->m522 == 3) {
        w->m488 = 0.0f;
        w->m48C = 0.0f;
        func_00343CF8(self, w->m488);
    }
    func_00350C20(self);
    if (self->config->mode == 6) {
        float r = func_0035A540(self, 1);
        float k2 = D_006207B4;
        func_0035A618(self, 1, r * (1.0f - k2) + w->m468 * k2);
    }
    if (update)
        w->m45C = func_00348800(w->m468) * 0x1.5559b2p-1f;
}
