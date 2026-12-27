/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Collects up to 64 spots for a camera around a car: first the given placement, if any; then the
 * course nodes func_003FDC50 finds near the car (one with flag 4 takes its height range from the
 * ground below it); then, when the car has a body, random points at regular angles around it that
 * func_003FFA48 accepts, until the list is full. Names are inferred.
 * The original keeps the address of `dir` in a register through the last loop, which `dirp` gives;
 * that `d` had such a pointer too is inferred.
 * The list comes from malloc, which does not clear it, and only the high half of a spot's flags is
 * cleared here. The low half keeps whatever was in that memory, as in the original. */
#include "camera_spot.h"

static inline float fsqrt(float x) {
    float r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

struct CourseNode { int flags; float x, y, z; };
struct Body;
struct Race { char pad[0x80]; CourseScene *course; };
struct CarInfo { char pad[0x18]; Body *body; };
struct Car { char pad[0x10]; CarInfo *info; };

extern "C" void *func_00575DC8(unsigned);
extern "C" void func_003FC618(Car *, SpotVec *);
extern "C" void *func_005A48D8(void *, int, unsigned);
extern "C" void func_005F5040(const SpotVec *, SpotVec *);
extern "C" SpotVec *func_005F5268(SpotVec *, const SpotVec *);
extern "C" float func_005F5010(const SpotVec *);
extern "C" void func_003FFC68(float *, float *, float);
extern "C" float func_0036EAD8(float);
extern "C" float func_0036EB98(float, float);
extern "C" float func_0036EA50(const SpotVec *);
extern "C" float func_0036EA98(const SpotVec *);
extern "C" float func_0036EBE8(float, float, float);
extern "C" int func_003FDC50(Race *, Car *, CourseNode **, int);
extern "C" float func_003FE358(CourseScene *, SpotVec *, int *);
extern "C" float func_00578598(void *);
extern "C" unsigned func_003FFA48(float, CourseScene *, Body *, void *, SpotVec *, float *);

extern "C" void func_003FFD10(CameraSpotList *self, Race *race, Car *car, void *rng, CameraPlacement *current)
{
    int idx = -1;
    CourseScene *course = race->course;
    func_003FF9A0(self);
    self->course = race->course;
    self->spots = (CameraSpot *)func_00575DC8(0x1D00);
    self->buffer = func_00575DC8(0x20);
    CameraSpot *e = self->spots;
    SpotVec pos;
    func_003FC618(car, &pos);
    SpotVec zero;
    func_005A48D8(&zero, 0, sizeof(SpotVec));
    SpotVec tmp;
    float lo, hi;   /* the widest and the wanted field of view; the first block has them the other way round */
    if (current != 0) {
        func_005F5040(&pos, &tmp);
        func_005F5268(&tmp, &current->pos);
        float dist = fsqrt(func_005F5010(&tmp));
        if (dist < 0.1f) dist = 0.1f;
        func_003FFC68(&lo, &hi, dist);
        lo = current->fov;
        if (hi < current->fov) lo = hi;
        float half = hi * 0.5f;
        float ang = func_0036EB98(0.0f, func_0036EAD8(current->dir[1])) + -90.0f;
        if (hi <= ang) ang = -hi * 0.5f;
        e->node = 0;
        func_005F5040(&current->pos, &e->pos);
        func_005F5040(&current->dir, &e->dir);
        e->maxFov = hi;
        e->dist = dist;
        e->bottom = current->pos[1];
        e->top = current->pos[1];
        e->angle = ang;
        e->halfFov = half;
        func_005F5040(&zero, &e->offset);
        e->fov = lo;
        e->dist2 = dist;
        e->unk48 = 5;
        e->unk4C = 3;
        e->unk50 = 10;
        e->unk54 = 6;
        e->unk58 = 0.0f;
        e->flags &= 0xFFFF;
        e++;
        self->count++;
    }
    {
        CourseNode *nodes[63];
        int n = func_003FDC50(race, car, nodes, 63);
        for (int i = 0; i < n; i++) {
            CourseNode *p = nodes[i];
            float px = p->x, py = p->y, pz = p->z;
            tmp[0] = px;
            tmp[1] = py;
            tmp[2] = pz;
            SpotVec d;
            func_005F5040(&pos, &d);
            func_005F5268(&d, &tmp);
            float dist = fsqrt(func_005F5010(&d));
            if (dist < 0.1f) dist = 0.1f;
            func_003FFC68(&hi, &lo, dist);
            SpotVec dir;
            dir[1] = func_0036EBE8(func_0036EA50(&d), hi, 0x1.cccccap-2f);
            dir[0] = func_0036EA98(&d);
            dir[2] = 0.0f;
            float half = lo * 0.5f;
            float ang = func_0036EB98(0.0f, func_0036EAD8(dir[1])) + -90.0f;
            if (lo <= ang) ang = -lo * 0.5f;
            idx = -1;
            float top = tmp[1];
            float h = func_003FE358(course, &tmp, &idx);
            float bottom = top;
            if (idx >= 0 && (nodes[i]->flags & 4)) {
                top = h + 3.0f;
                bottom = h + 0.4f;
                if (top < tmp[1]) top = tmp[1];
            }
            e->node = nodes[i];
            func_005F5040(&tmp, &e->pos);
            func_005F5040(&dir, &e->dir);
            e->maxFov = lo;
            e->dist = dist;
            e->bottom = bottom;
            e->top = top;
            e->angle = ang;
            e->halfFov = half;
            func_005F5040(&zero, &e->offset);
            e->fov = hi;
            e->dist2 = dist;
            e->unk48 = 5;
            e->unk4C = 3;
            e->unk50 = 10;
            e->unk54 = 6;
            e->flags &= 0xFFFF;
            e->unk58 = 0.0f;
            e++;
            self->count++;
        }
    }
    CarInfo *info = car->info;
    int rem = 64 - self->count;
    if (info != 0) {
        int i = 0;
        Body *body = info->body;
        float base = func_00578598(rng) * 360.0f;
        if (rem > 0) {
            float step = 360.0f / rem;
            float h;
            SpotVec d;
            SpotVec dir;
            SpotVec *dp = &d;
            SpotVec *dirp = &dir;
            do {
              float a = i;
              a = step * (a + func_00578598(rng) * 0.7f) + base;
              if (func_003FFA48(func_0036EAD8(a), course, body, rng, &tmp, &h) != 0) {
                  func_005F5040(&pos, dp);
                  func_005F5268(dp, &tmp);
                  float dist = fsqrt(func_005F5010(dp));
                  if (dist < 0.1f) dist = 0.1f;
                  func_003FFC68(&hi, &lo, dist);
                  dir[1] = func_0036EBE8(func_0036EA50(dp), hi, 0x1.cccccap-2f);
                  (*dirp)[0] = func_0036EA98(dp);
                  dir[2] = 0.0f;
                  float half = lo * 0.5f;
                  float ang = func_0036EB98(0.0f, func_0036EAD8(dir[1])) + -90.0f;
                  if (lo <= ang) ang = -lo * 0.5f;
                  float top = h + 3.0f;
                  h += 0.4f;
                  if (top < tmp[1]) tmp[1] = top;
                  e->node = 0;
                  func_005F5040(&tmp, &e->pos);
                  func_005F5040(dirp, &e->dir);
                  e->maxFov = lo;
                  e->dist = dist;
                  e->bottom = h;
                  e->top = top;
                  e->angle = ang;
                  e->halfFov = half;
                  func_005F5040(&zero, &e->offset);
                  e->fov = hi;
                  e->dist2 = dist;
                  e->unk48 = 5;
                  e->unk4C = 3;
                  e->unk50 = 10;
                  e->unk54 = 6;
                  e->flags &= 0xFFFF;
                  e->unk58 = 0.0f;
                  e++;
                  self->count++;
              }
              i++;
            } while (i < rem);
        }
    }
}
