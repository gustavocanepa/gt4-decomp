/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "car_collision.h"

using namespace CarCollision;

extern "C" void func_0045CBB8(Body *, float, float) throw();

extern "C" void func_0045FAD0(Body *self, int index)
{
    if (!self->active) return;
    Body *other = &self->bodies[index];
    if (!other->active) return;
    if (__builtin_fabsf(self->height - other->height) > 4.0f) return;
    float dx = other->position.x - self->position.x, dy = other->position.y - self->position.y;
    if (self->combinedRadiusSq[index] < dx * dx + dy * dy) return;
    float by = 0.0f, bx = 0.0f, best = 0.0f;
    Vertex *p = other->vertices;
    for (int i = 0; i < 8; i++, p++) {
        float px = p->world.x, py = p->world.y;
        float ny = 0.0f, nx = 0.0f, depth = 0.0f;
        int hit = 0;
        Vertex *prev = &self->vertices[7];
        Vertex *cur = &self->vertices[0];
        int j;
        for (j = 0; j < 8; j++, prev = cur++) {
            float ex = cur->world.x - prev->world.x, ey = cur->world.y - prev->world.y;
            float ax = px - prev->world.x, ay = py - prev->world.y;
            if (ex * ay - ey * ax < 0.0f) break;
            if (hit) continue;
            float c1 = dx * ay - dy * ax;
            if (c1 < 0.0f) continue;
            float bx_ = px - cur->world.x, by_ = py - cur->world.y;
            float c2 = dx * by_ - dy * bx_;
            if (c2 > 0.0f) continue;
            float den = c1 - c2;
            float t = 0.0f;
            if (den != 0.0f) t = c1 / den;
            hit = 1;
            nx = t * ex - ax;
            ny = t * ey - ay;
            depth = nx * dx + ny * dy;
        }
        if (j == 8 && best < depth) {
            best = depth;
            bx = nx;
            by = ny;
        }
    }
    if (best > 0.0f) {
        bx *= 0.5f;
        by *= 0.5f;
        func_0045CBB8(other, bx, by);
        func_0045CBB8(self, -bx, -by);
    }
}
