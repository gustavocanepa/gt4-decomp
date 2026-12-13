/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "car_collision.h"

using namespace CarCollision;

static inline float fsqrt(float x) { float r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

extern "C" float func_0045C0D8(void) throw();

extern "C" void func_0045C170(Body *self, int carIndex, Course *course, Car *car,
                              float frontExtent, float rearExtent, float width,
                              float frontChamfer, float rearChamfer, float mass, float inertia)
{
    self->carIndex = carIndex;
    self->frontExtent = frontExtent;
    self->rearExtent = rearExtent;
    self->frontChamfer = frontChamfer;
    self->rearChamfer = rearChamfer;
    self->halfWidth = width * 0.5f;
    self->mass = mass;
    float scale = func_0045C0D8();
    self->course = course;
    self->car = car;
    inertia *= scale;
    float h = self->halfWidth, l = self->frontExtent, r = self->rearExtent;
    float c = self->frontChamfer, d = self->rearChamfer;
    self->inverseMass = 1.0f / self->mass;
    self->inverseInertia = 1.0f / inertia;
    self->vertices[0].local.x = h;     self->vertices[0].local.y = l - c;
    self->vertices[1].local.x = h - c; self->vertices[1].local.y = l;
    self->vertices[2].local.x = c - h; self->vertices[2].local.y = l;
    self->vertices[3].local.x = -h;    self->vertices[3].local.y = l - c;
    self->vertices[4].local.x = -h;    self->vertices[4].local.y = d - r;
    self->vertices[5].local.x = d - h; self->vertices[5].local.y = -r;
    self->vertices[6].local.x = h - d; self->vertices[6].local.y = -r;
    self->vertices[7].local.x = h;     self->vertices[7].local.y = d - r;
    self->inertia = inertia;
    float maxsq = 0.0f;
    for (int i = 0; i < 8; i++) {
        Vec2 *p = &self->vertices[i].local;
        float x = p->x, y = p->y;
        float len = fsqrt(x * x + y * y);
        self->vertices[i].radial.x = x / len;
        self->vertices[i].radial.y = y / len;
        self->vertices[i].flags = 0;
        self->vertices[i].segment = 0;
        self->edges[i].state1C = 0;
        Vec2 *q = &self->vertices[(i + 1) & 7].local;
        self->edges[i].a = *p;
        self->edges[i].b = *q;
        x = q->y - p->y;
        y = -(q->x - p->x);
        len = fsqrt(x * x + y * y);
        self->edges[i].normal.x = x / len;
        self->edges[i].normal.y = y / len;
        self->edges[i].offset = -self->edges[i].normal.x * p->x - self->edges[i].normal.y * p->y;
        float sq = p->x * p->x + p->y * p->y;
        if (maxsq < sq) maxsq = sq;
    }
    self->radius = fsqrt(maxsq);
    self->active = 1;
    self->havePreviousStep = 0;
    self->peakTicks = 0;
    self->peakImpact = 0;
    self->eventTicks = 0;
    self->eventThreshold = 0;
}
