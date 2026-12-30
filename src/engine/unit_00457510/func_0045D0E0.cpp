/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Moves each active course-contact vertex along its polyline: for the 8 vertices (0x44 bytes at obj+8, active when flag bit 0 is set)
 * it steps the node back to the previous point when the offset's projection on the direction is negative, or forward
 * when the segment is shorter than that projection, re-normalising the direction and recomputing the offset after a
 * move. When the velocity is not moving away from the edge and the offset is on the inside, it corrects the position
 * at +0x390, projects the velocity (+0x3C4) onto the direction and updates the spin (+0x3D0); otherwise the edge is
 * released (flag bit 0 cleared). */
#include "car_collision.h"
using namespace CarCollision;

static inline float fsqrt(float x) { float r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }
static inline float dot2(const Vec2 &a, const Vec2 &b) { return a.x * b.x + a.y * b.y; }
static inline float cross2(const Vec2 &a, const Vec2 &b) { return a.x * b.y - a.y * b.x; }
static inline void normalize(Vec2 &v) {
    float len = fsqrt(v.x * v.x + v.y * v.y);
    if (len != 0.0f) {
        float inv = 1.0f / len;
        v.x *= inv;
        v.y *= inv;
    } else {
        v.x = 1.0f;
        v.y = 0.0f;
    }
}
extern "C" void func_0045D0E0(Body *p) {
    for (int i = 0; i < 8; i++) {
        if (!(p->vertices[i].flags & 1)) continue;
        RunwayVertex *n = p->vertices[i].segment;
        RunwayVertex *next = n + 1;
        if (n->index < 0) next += n->index;
        Vec2 &dir = p->vertices[i].tangent;
        Vec2 d(p->vertices[i].world.x - n->x, p->vertices[i].world.y + n->z);
        float dot = dot2(d, dir);
        if (dot < 0.0f) {
            // A wrapped first vertex has no valid n-1 pointer; adjust the EE address
            // before forming the final pointer into the runway vertex array.
            unsigned int prevAddress = (unsigned int)n - sizeof(RunwayVertex);
            if (n->index > 0) prevAddress += n->index * sizeof(RunwayVertex);
            RunwayVertex *prev = (RunwayVertex *)prevAddress;
            Vec2 nrm(n->x - prev->x, prev->z - n->z);
            normalize(nrm);
            p->vertices[i].tangent = nrm;
            p->vertices[i].segment = prev;
            n = prev;
            d.set(p->vertices[i].world.x - n->x, p->vertices[i].world.y + n->z);
            dot = dot2(d, nrm);
        } else if ((next->x - n->x) * dir.x - (next->z - n->z) * dir.y < dot) {
            RunwayVertex *nn = next + 1;
            if (next->index < 0) nn += next->index;
            Vec2 nrm(nn->x - next->x, next->z - nn->z);
            normalize(nrm);
            p->vertices[i].tangent = nrm;
            p->vertices[i].segment = next;
            n = next;
            d.set(p->vertices[i].world.x - n->x, p->vertices[i].world.y + n->z);
            dot = dot2(d, nrm);
        }
        if (cross2(p->velocity, dir) >= 0.0f) {
            if (cross2(d, dir) > 0.0f) {
                Vec2 corr(n->x + dir.x * dot - p->vertices[i].world.x, dir.y * dot - n->z - p->vertices[i].world.y);
                p->position += corr;
                Vec2 old = p->velocity;
                float proj = dot2(dir, p->velocity);
                p->velocity.x = proj * dir.x;
                p->velocity.y = proj * dir.y;
                old -= p->velocity;
                Vec2 r = p->vertices[i].world;
                r -= p->position;
                p->angularVelocity -= cross2(r, old) * p->mass * p->inverseInertia;
            } else {
                p->maskFlags(i, ~1);
            }
        } else {
            p->maskFlags(i, ~1);
        }
    }
}
