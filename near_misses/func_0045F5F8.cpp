/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (statement order chosen for register allocation (k1 *= invInertia split, velocity lines interleaved); rotT through a pointer to force reloads). Rewritten naturally it is 165 of 204 instructions off. Not part of the build. */
/* 2D rigid-body collision impulse (called from func_0045F340). With the other body self->objects[self->other], the
 * contact normal from the edge array at +0x228 and restitution e = func_0045C0B8(), it returns
 * j = -(e + 1) * dot(dv, n) / denom (0 when denom is 0) and writes impulse = j * n. The helpers write through output
 * pointers; rotT() going through a pointer forces the original's reloads, and the first block's statement order
 * (rotated normal, perp, k1, then the velocity lines) reproduces its register allocation. */
struct Vec { float x, y; float spare[2]; };
struct V2 { float x, y; };
struct Edge {
    V2 pos;          /* 0x00 */
    V2 unk8;         /* 0x08 */
    V2 normal;       /* 0x10 */
    char pad18[0x2C - 0x18];
};
struct Obj {
    float invMass;          /* 0x000 */
    float invInertia;       /* 0x004 */
    char pad8[0x228 - 0x8];
    Edge edges[8];          /* 0x228 */
    char pad388[0x3C4 - 0x388];
    float vx, vy;           /* 0x3C4 */
    float pad3cc;
    float angVel;           /* 0x3D0 */
    char pad3d4[0x408 - 0x3D4];
    int edge;               /* 0x408 */
    int other;              /* 0x40C */
    int otherEdge;          /* 0x410 */
    V2 contact;             /* 0x414 */
    char pad41c[0x4A8 - 0x41C];
    Obj *objects;           /* 0x4A8 */
    char pad4ac[0x4F0 - 0x4AC];
};
float func_0045C0B8(void);

static inline void rotV(Vec *out, const float *m, const V2 *v)
{
    out->x = m[0] * v->x + m[1] * v->y;
    out->y = m[2] * v->x + m[3] * v->y;
}
static inline void perp(Vec *out, const float *m, const V2 *r)
{
    out->x = m[0] * r->y + m[1] * -r->x;
    out->y = m[2] * r->y + m[3] * -r->x;
}
static inline void rotT(Vec *out, const float *m, const Vec *v)
{
    out->x = m[0] * v->x + m[2] * v->y;
    out->y = m[1] * v->x + m[3] * v->y;
}
static inline float cross(const V2 *a, const Vec *b) { return a->x * b->y - a->y * b->x; }
static inline float dot(const Vec *a, const Vec *b) { return a->x * b->x + a->y * b->y; }

extern "C" float func_0045F5F8(Obj *self, Vec *impulse, float *m1, float *m2)
{
    Obj *other = &self->objects[self->other];
    float e = func_0045C0B8();
    V2 *r1 = &self->contact;
    Vec n, v1, v2, perp1, perp2, arm1, n2, arm2, sum, dv;
    V2 *nrm = &self->edges[self->edge].normal;
    rotV(&n, m1, nrm);
    perp(&perp1, m1, r1);
    float k1 = -(r1->x * nrm->y - r1->y * nrm->x);
    v1.x = self->vx - self->angVel * perp1.x;
    v1.y = self->vy - self->angVel * perp1.y;
    V2 *r2 = &other->edges[self->otherEdge].pos;
    perp(&perp2, m2, r2);
    v2.x = other->vx - other->angVel * perp2.x;
    v2.y = other->vy - other->angVel * perp2.y;
    perp(&arm1, m1, r1);
    rotT(&n2, m2, &n);
    k1 *= self->invInertia;
    float k2 = -cross(r2, &n2) * other->invInertia;
    perp(&arm2, m2, r2);
    sum.x = k1 * arm1.x + k2 * arm2.x;
    sum.y = k1 * arm1.y + k2 * arm2.y;
    float denom = self->invMass + other->invMass + dot(&sum, &n);
    dv.x = v1.x - v2.x;
    dv.y = v1.y - v2.y;
    float j;
    if (denom != 0.0f) j = -(e + 1.0f) * dot(&dv, &n) / denom;
    else j = 0.0f;
    impulse->x = j * n.x;
    impulse->y = j * n.y;
    return j;
}
