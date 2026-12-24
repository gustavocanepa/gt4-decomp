/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Pitmen::computeLight (GT HD name, low confidence): samples the course lighting for one team's pit area
 * at init time.
 *
 * Reads the pit placement (position, rotation, area id) from the conductor. For each of the team's tire
 * entities and both of their sample points, rotates the point by the pit heading, moves it into course
 * space and asks the course for the surface under it; the two light values found (or 1, 1 when nothing is
 * hit) are stored in the entity. Then probes the light at the pit origin for the team. For each of the six
 * crew members it takes the root position of the member's motion (the origin when the node is missing),
 * turns it by the member's angle, adds the member's position, brings the result into course space and
 * probes the light there; when the probe hits and the member is number 5 (func_003CC970), the member's y
 * is set from the probe, keeping its x and z. Names are inferred.
 */
static inline void add(float &a, float b) { a += b; }

struct Vec3 {
    float x, y, z;
    float &X() { return x; }
    float &Y() { return y; }
    float &Z() { return z; }
    const float &X() const { return x; }
    const float &Y() const { return y; }
    const float &Z() const { return z; }
    void set(float a, float b, float c) { X() = a; Y() = b; Z() = c; }
    Vec3 &operator+=(const Vec3 &o) { add(X(), o.X()); add(Y(), o.Y()); add(Z(), o.Z()); return *this; }
};
struct Quat { float x, y, z, w; };
struct Matrix { float m[3][4]; Vec3 trans; float w; };

struct CourseView;

/* Course surface query record (func_00395760). */
struct SurfaceHit {
    Vec3 position;
    int id;
    float pad10;
    float lightA, lightB;
    char pad1C[0x30 - 0x1C];
    unsigned char missed;
    char pad31[0x40 - 0x31];
};

/* Lighting probe result (func_00409B68). */
struct LightProbe {
    float height, light;
    float plane[4];
    int id;
    void clear() { height = 0.0f; light = 0.0f; id = 0; plane[3] = 0.0f; plane[2] = 0.0f; plane[1] = 0.0f; plane[0] = 0.0f; }
};

struct MotionPlayer { int data[4]; };
struct Motion;

struct TinyEntity { char pad0[0x74]; };
struct TinyTeam {
    TinyEntity entity[4];
    char light[0x14C];
    int countField;
    TinyEntity &getEntity(int i) { return entity[i]; }
    int count() const { return 4; }
};
struct PitmenTiny {
    TinyTeam team[6];
    TinyTeam &getTeam(int t) { return team[t]; }
    int count(int t) const { return team[t].count(); }
    TinyEntity &getEntity(int t, int i) { return getTeam(t).getEntity(i); }
};

struct CrewMember {
    int state;
    Vec3 position;
    float angle;
    char pad14[0x1C - 0x14];
    char light[0x178 - 0x1C];
};
struct Crew { CrewMember member[6]; char pad[0x8D0 - 6 * 0x178]; };
struct MotionSlot { int id; char pad4[0xAA4 - 0x4]; };

struct Pitmen {
    char pad0[0x3E4];
    Crew crews[6];
    MotionSlot motions[6];
    char pad789C[0x7C5C - 0x789C];
    PitmenTiny tiny;
};

extern "C" char D_006A2F70[];
extern "C" void func_0046BEC0(void *, int, Vec3 *, Vec3 *, int *);
extern "C" void func_003D4A58(TinyEntity *, int, float *, float *);
extern "C" void func_003D4A88(TinyEntity *, int, float, float);
extern "C" void func_0048AF20(Quat *, float);
extern "C" void func_0048A3B8(Quat *, Vec3 *, Vec3 *);
extern "C" void func_00395760(CourseView *, SurfaceHit *);
extern "C" int func_00409B68(char *, CourseView *, LightProbe *, float, float, float);
extern "C" void func_00427820(MotionPlayer *);
extern "C" Motion *Pitmen__getMotion(Pitmen *);
extern "C" void GT4_Motion__MotionSetPlayer__set(MotionPlayer *, int, Motion *);
extern "C" int func_00428F88(MotionPlayer *, int, float, const char *, void *, float *, float);
extern "C" int func_003CC970(int);

extern "C" void func_003CCC28(Pitmen *self, int team, char *conductor, CourseView *course)
{
    int i;
    int area;
    Vec3 base;
    Vec3 rot;
    Matrix mat;
    Quat q;
    Vec3 local;
    Vec3 world;
    func_0046BEC0(conductor + 0xDA50, team, &base, &rot, &area);
    for (i = 0; i < self->tiny.count(team); i++) {
        TinyEntity &e = self->tiny.getEntity(team, i);
        for (int k = 0; k < 2; k++) {
            func_003D4A58(&e, k, &local.X(), &local.Z());
            local.Y() = 0.0f;
            func_0048AF20(&q, rot.z);
            func_0048A3B8(&q, &world, &local);
            world.set(world.X() + base.x, world.Y() + base.z, world.Z() - base.y);
            SurfaceHit hit;
            hit.id = area;
            hit.position.x = world.X();
            hit.position.y = world.Y();
            hit.position.z = world.Z();
            func_00395760(course, &hit);
            if (!hit.missed)
                func_003D4A88(&e, k, hit.lightA, hit.lightB);
            else
                func_003D4A88(&e, k, 1.0f, 1.0f);
        }
    }
    {
        LightProbe probe;
        probe.clear();
        func_00409B68(self->tiny.getTeam(team).light, course, &probe, base.x, base.z, -base.y);
    }
    for (i = 0; i < 6; i++) {
        CrewMember &m = self->crews[team].member[i];
        MotionSlot &slot = self->motions[i];
        MotionPlayer player;
        func_00427820(&player);
        GT4_Motion__MotionSetPlayer__set(&player, 0, Pitmen__getMotion(self));
        if (func_00428F88(&player, slot.id, 0.0f, D_006A2F70, &mat, 0, 0.0f)) {
            local.X() = mat.trans.X();
            local.Y() = 0.0f;
            local.Z() = mat.trans.Z();
        } else {
            local.X() = 0.0f;
            local.Y() = 0.0f;
            local.Z() = 0.0f;
        }
        func_0048AF20(&q, m.angle);
        func_0048A3B8(&q, &world, &local);
        world += m.position;
        func_0048AF20(&q, rot.z);
        func_0048A3B8(&q, &local, &world);
        local.X() += base.x;
        local.Y() += base.z;
        local.Z() -= base.y;
        LightProbe probe;
        probe.clear();
        if (func_00409B68(m.light, course, &probe, local.X(), local.Y(), local.Z()) && func_003CC970(i)) {
            m.position.set(m.position.X(), probe.light - base.z, m.position.Z());
        }
    }
}
