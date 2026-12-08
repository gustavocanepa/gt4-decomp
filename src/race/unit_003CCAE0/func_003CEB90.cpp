/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"

/* Pitmen::init (GTHD name). Initializes team geometry, camera parameters,
 * the auxiliary pit crew, lighting and tire release/fix motion timing.
 * These are partial layout views inferred from retail accesses. */
struct Automobile;
extern "C" float func_003F3738(Automobile *);
extern "C" float func_003F3708(Automobile *);
struct PitmenData;
struct Pitmen;
struct RaceCourseData;
struct PitmenInitCourseView { char pad[4]; RaceCourseData *data; };
struct PitmenInitCameraTable {
    char pad[0x9658];
    int value[6];
};
struct PitmenInitHeaderTable {
    char unknown[0x9678];
    int mode[6];
    int value[6];
};
struct PitmenInitPosition { float x, y, z; };
struct PitmenInitEntity {
    int state;
    PitmenInitPosition position;
    float angle;
    char unknown[0x178 - 0x14];
};
struct PitmenInitPlacement {
    char pad0[8];
    int state;
    PitmenInitPosition position;
    int marker;
    float heading;
    int unknown20;
    float target[4];
    char pad34[0xA0 - 0x34];
};
struct Motion;
struct PitmenInitMotionInfo {
    const char *name;
    float start, end;
    int count, extra;
    short *types;
};
struct PitmenInitVirtual;
struct PitmenInitResult { char pad[0x50]; char *state; };
struct PitmenInitVtableEntry { short delta,pad; PitmenInitResult *(*fn)(PitmenInitVirtual *); };
struct PitmenInitVirtual { char pad[8]; PitmenInitVtableEntry *vt; };
struct PitmenInitCar { char pad[0x2880]; PitmenInitVirtual *obj; };
struct PitmenInitCarTable { char pad[8]; PitmenInitCar **cars; };
struct PitmenInitRoot { char pad[0x60]; PitmenInitCarTable *table; };
struct PitmenInitConductorView { PitmenInitRoot *root; char pad4[0xF8A0-4]; int count; };
extern "C" {
Automobile *func_0034C190(PitmenInitConductorView *,int);
bool func_0034C750(PitmenInitConductorView *);
struct Runway;
Runway *CourseData__getRunway(RaceCourseData *);
void func_003CB070(PitmenInitPlacement *,int,PitmenInitConductorView *,Runway *);
int func_003C9F38(Automobile *);
void PitmenTiny__init(char *,int,int,char *);
void func_003D55C0(char *,int,int,Automobile *,int);
int func_00429F98(PitmenInitMotionInfo *,Motion *,int,const char *);

}
extern "C" void Pitmen__clear(Pitmen *, PitmenData *);
extern "C" bool Pitmen__isValid(Pitmen *);
extern "C" void func_003CCAE0(Pitmen *);
extern "C" void PropNameSearcher__structor_0(Pitmen *);
extern "C" void func_003CD730(Pitmen *, int,Automobile &);
extern "C" void func_003CDB20(Pitmen *, int,PitmenInitConductorView *);
extern "C" void func_003CE178(Pitmen *, int,Automobile &);
extern "C" int func_003CE288(Pitmen *, int,PitmenInitConductorView *,bool &,bool &);
extern "C" void func_003CE930(Pitmen *, int,PitmenInitConductorView *);
extern "C" void Pitmen__initCamera(Pitmen *, int,Automobile &,int,float,bool,bool);
extern "C" void func_003CD430(Pitmen *, int,PitmenInitConductorView *);
extern "C" void func_003CCC28(Pitmen *, int,PitmenInitConductorView *,PitmenInitCourseView &);
/* Both callees need nonthrowing context for the retail delay slot. */
extern "C" void func_003CD920(Pitmen *, PitmenInitConductorView *) throw();
extern "C" Motion *Pitmen__getMotion(Pitmen *) throw();
extern "C" int func_003CC8E8(Pitmen *);
static inline int &word(char *p,int off) { return *(int *)(p+off); }
static inline float &scalar(char *p,int off) { return *(float *)(p+off); }
static inline void setPosition(PitmenInitEntity &entity, float x, float y, float z) {
    entity.position.x = x;
    entity.position.y = y;
    entity.position.z = z;
}
static inline void clearQuery(PitmenInitMotionInfo &q) {
    q.name = 0;
    q.start = 0.0f;
    q.end = 0.0f;
    q.count = 0;
    q.extra = 0;
    q.types = 0;
}
extern "C" void func_003CEB90(Pitmen *pitmen, PitmenData *spec, PitmenInitConductorView *owner, PitmenInitCourseView &course) {
    char *self = (char *)pitmen;
    Pitmen__clear(pitmen, spec);
    if (!Pitmen__isValid(pitmen)) return;
    if (!func_0034C750(owner)) return;
    /* The retail frame contains an unreferenced 16-byte automatic-storage region.
     * The precise original declaration is unknown; model it using the unused-array
     * convention documented in knowledge/gt4.md. No loads or stores use this slot.
     * Other game versions retain a separate 48-byte geometry-results array; its
     * presence does not establish the origin of this smaller unused region. */
    int spare[4];
    // Set up the geometry, camera and initial motion weights of each team.
    int team = 0;
    int wheel;
    func_003CCAE0(pitmen);
    PropNameSearcher__structor_0(pitmen);
    int teamCount = owner->count;
    if (teamCount > 0) {
        int *mode = (int *)(self + 0x9684);
        char *header = self + 0xC;
        int *flags = (int *)(self + 0x9290);
        PitmenInitPlacement *placement = (PitmenInitPlacement *)(self + 0x789C);
        char *blend = self;
        int wheelIndex = 0;
        do {
            Automobile *car = func_0034C190(owner, team);
            PitmenInitCarTable *table = owner->root->table;
            PitmenInitCar *model = table->cars[team];
            char *group = self + team * 0x8D0 + 0x3E4;
            func_003CB070(placement, team, owner, CourseData__getRunway(course.data));
            func_003CD730(pitmen, team, *car);
            func_003CDB20(pitmen, team, owner);
            func_003CE178(pitmen, team, *car);
            bool cameraFlag1 = true, cameraFlag2 = true;
            if (func_003CE288(pitmen, team, owner, cameraFlag1, cameraFlag2)) {
                PitmenInitVirtual *obj = model->obj;
                float cameraOffset = 0;
                PitmenInitVtableEntry *entry = &obj->vt[10];
                char *state = entry->fn((PitmenInitVirtual *)((char *)obj + entry->delta))->state;
                if (state) cameraOffset = scalar(state, 0xB4);
                func_003CE930(pitmen, team, owner);
                Pitmen__initCamera(pitmen, team, *car, ((PitmenInitCameraTable *)self)->value[team], cameraOffset, cameraFlag1, cameraFlag2);
            } else {
                func_003CE930(pitmen, team, owner);
                Pitmen__initCamera(pitmen, team, *car, 0, 0.0f, cameraFlag1, cameraFlag2);
            }
            float lateral = func_003F3738(car) * 0.5f;
            if (lateral < 0x1.b53f7cp+0f) lateral = 0x1.b53f7cp+0f;
            if (word(*(char **)self, 8) == 0) lateral = -lateral;
            PitmenInitEntity &attendant = ((PitmenInitEntity *)group)[5];
            float zero = 0.0f;
            float frontLength = func_003F3708(car);
            setPosition(attendant, lateral, zero, -1.0f - frontLength);
            attendant.angle = zero;
            wheel = 4;
            int m = func_003C9F38(car);
            ((PitmenInitHeaderTable *)header)->value[team] = m;
            *mode = m;
            func_003CD430(pitmen, team, owner);
            if (*mode == 0) *flags = 0;
            else *flags = 1;
            const int *current = &((PitmenInitHeaderTable *)header)->mode[wheelIndex];
            float *weights = (float *)(blend + 0x9580);
            do {
                if (*current < 4) {
                    weights[-24] = 1;
                    weights[0] = 0;
                }
                else {
                    weights[-24] = 0;
                    weights[0] = 1;
                }
                ++weights;
            } while (--wheel);
            ++flags;
            ++team;
            ++placement;
            ++mode;
            blend += 0x10;
            ++wheelIndex;
        } while (team < teamCount);
    }
    // Initialize the auxiliary crew and classify adjacent pit positions.
    char *tinyCrew = self + 0x7C5C;
    team = 0;
    int kind = word(*(char **)self, 8);
    PitmenTiny__init(tinyCrew, kind, func_003CC8E8(pitmen), self);
    if (teamCount > 0) {
        int *mode = (int *)(self + 0x9684);
        char *p = self;
        do {
            int flag = 0;
            if (team > 0) {
                float x = ((PitmenInitPlacement *)(p + 0x789C))->position.x - ((PitmenInitPlacement *)(p + 0x77FC))->position.x;
                float y = ((PitmenInitPlacement *)(p + 0x789C))->position.z - ((PitmenInitPlacement *)(p + 0x77FC))->position.z;
                float distanceSquared = x * x + y * y;
                if (distanceSquared <= 225.0f) flag = 2;
                else if (distanceSquared <= 625.0f) flag = 1;
            }
            Automobile *car = func_0034C190(owner, team);
            func_003D55C0(tinyCrew, team, *mode, car, flag);
            ++mode;
            ++team;
            p += 0xA0;
        } while (team < teamCount);
    }
    // Initialize per-team lighting and tire geometry scale.
    team = 0;
    if (teamCount > 0) do {
        func_003CCC28(pitmen, team++, owner, course);
    } while (team < teamCount);
    func_003CD920(pitmen, owner);
    // Derive tire release/fix blend intervals from named motion entries.
    struct MotionResource { int id; char pad[0xAA4 - 4]; };
    PitmenInitMotionInfo info;
    float blendDuration = 0.16666666f;
    float one = 1.0f;
    float unavailable = -1.0f;
    wheel = 0;
    do {
        clearQuery(info);
        {
            int releaseFound = func_00429F98(&info, Pitmen__getMotion(pitmen), ((MotionResource *)(self + 0x38C4))[wheel].id, "release");
            static const float times[4] = {0x1.6eeeee0000000p-1f, 0x1.4444440000000p+0f, 0x1.9999980000000p-2f, 0x1.eeeeee0000000p-2f};
            if (releaseFound) {
                float a = info.start + times[wheel];
                float *out = (float *)(self + 0x94F0) + wheel;
                float b = a + blendDuration;
                out[-12] = a;
                out[-8] = b;
                out[-4] = one / (b - a);
            } else {
                float *out = (float *)(self + 0x94F0) + wheel;
                out[-12] = unavailable;
                out[-8] = unavailable;
                out[-4] = one;
            }
        }
        {
            int fixFound = func_00429F98(&info, Pitmen__getMotion(pitmen), ((MotionResource *)(self + 0x38C4))[wheel].id, "fix");
            static const float times[4] = {0x1.e666660000000p+0f, 0x1.3777760000000p+1f, 0x1.1555540000000p+1f, 0x1.2ccccc0000000p+1f};
            if (fixFound) {
                float a = info.start + times[wheel];
                float *out = (float *)(self + 0x94F0) + wheel;
                float b = a + blendDuration;
                out[0] = a;
                out[4] = b;
                out[8] = one / (b - a);
            } else {
                struct Output { float a[4], b[4], c[4]; };
                Output *out = (Output *)(self + 0x94F0);
                out->a[wheel] = unavailable;
                out->b[wheel] = unavailable;
                out->c[wheel] = one;
            }
        }
    } while (++wheel < 4);
}
