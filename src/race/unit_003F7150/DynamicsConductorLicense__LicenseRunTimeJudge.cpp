/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Per-frame check of a licence test for one car. Nothing happens once the car has finished. The
 * car's state flags end the run through func_003F8980 (flag 2 -> kind 3, flag 4 -> 5, flag 1 -> 4).
 * In course mode 1, once func_003F91F0 reports the run complete, its result scaled by 50 is added
 * to the clock and the run finishes with that time (func_003F8AB0); conductors whose virtual 5
 * returns true first pass the time to func_00359C10 when the owner asks for it. In mode 6 a car
 * whose position is 1 ends the run with kind 6. Otherwise the run finishes once every pylon has
 * been touched, or, for car 0 while func_003FA228 is set, when func_003FA2B0 returns 0.
 */
typedef unsigned char u8;
typedef unsigned int u32;

struct Owner {
    char pad0[0xE0];
    int unkE0;
    int unkE4;
};
struct CarState {
    char pad0[0x440];
    u8 index;
    char pad441[0x4AF - 0x441];
    signed char position;
    char pad4B0[2];
    u8 finished;
    u8 flags;
    char pad4B4[0x614 - 0x4B4];
    int startTime;
};
struct Car {
    char pad0[0x104];
    CarState state;
};
struct CourseConfig {
    char pad0[2];
    u8 mode;
};
struct ConductorData {
    Owner *owner;
    char pad4[0xF818 - 4];
    CourseConfig config;
    char padF81B[0xF898 - 0xF81B];
    int clock;
    char padF89C[0x10140 - 0xF89C];
};
class Conductor : public ConductorData {
public:
    virtual void virtual_00();
    virtual void virtual_01();
    virtual void virtual_02();
    virtual void virtual_03();
    virtual void virtual_04();
    virtual int virtual_05();
    virtual void virtual_06();
    virtual void virtual_07();
    virtual int virtual_08(Car *car, int which);
};

extern "C" void func_003F8980(Conductor *self, Car *car, int kind) throw();
extern "C" void func_003F8AB0(Conductor *self, Car *car, u32 time);
extern "C" int func_003F91F0(Car *car, float *out);
extern "C" u8 DynamicsConductor__GetNumberOfPylonsToBeTouched(Conductor *self);
extern "C" short DynamicsConductor__GetNumberOfPylonsTouched(Conductor *self);
extern "C" void func_00359C10(Car *car, int lap, u32 time, int value);
extern "C" int func_003FA228(Conductor *self);
extern "C" void func_003FA238(Conductor *self);
extern "C" void func_003FA248(Conductor *self);
extern "C" int func_003FA2B0(Conductor *self);

/* clock value converted to run time, measured from the car's start time */
static inline u32 elapsed(u32 clock, int start)
{
    return clock / 3 - start;
}

extern "C" void DynamicsConductorLicense__LicenseRunTimeJudge(Conductor *self, Car *car)
{
    float extra;
    CarState *state = &car->state;
    if (state->finished) return;
    u8 flags = state->flags;
    if (flags & 2) { func_003F8980(self, car, 3); return; }
    if (flags & 4) { func_003F8980(self, car, 5); return; }
    if (flags & 1) { func_003F8980(self, car, 4); return; }
    switch (self->config.mode) {
    case 1:
        if (func_003F91F0(car, &extra)) {
            u32 time = elapsed(self->clock + (int)(extra * 50.0f), state->startTime);
            if (self->virtual_05() && self->owner->unkE0)
                func_00359C10(car, self->virtual_08(car, 1), time, self->owner->unkE4);
            func_003F8AB0(self, car, time);
            return;
        }
        break;
    case 6:
        if (car->state.position == 1) func_003F8980(self, car, 6);
        break;
    }
    int n = DynamicsConductor__GetNumberOfPylonsToBeTouched(self);
    if (n > 0 && DynamicsConductor__GetNumberOfPylonsTouched(self) == n)
        func_003F8AB0(self, car, elapsed(self->clock + 50, state->startTime));
    if (func_003FA228(self) && !state->index) {
        if (state->position == 1) func_003FA248(self);
        else func_003FA238(self);
        if (!func_003FA2B0(self))
            func_003F8AB0(self, car, elapsed(self->clock + 50, state->startTime));
    }
}
