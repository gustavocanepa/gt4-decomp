/* compiler: ee-gcc2.96-no-strict-aliasing */
/* 2D rigid-body collision impulse (called from func_0045F340). With the other body self->objects[self->other],
 * the contact normal taken from self's edge array at +0x228 and restitution e = func_0045C0B8(), it computes the
 * contact-point velocities of both bodies, the effective-mass denominator
 *   1/m1 + 1/m2 + n . (k1 * arm1 + k2 * arm2),  k = -(r x n_local) / I,
 * and returns j = -(e + 1) * dot(v1 - v2, n) / denom (0 when denom is 0), writing impulse = j * n. */
struct V2 { float x, y; };
struct Mat2 { float m00, m01, m10, m11; };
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
    V2 vel;                 /* 0x3C4 */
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

/* local -> world */
static inline void rotate(V2 *out, const Mat2 *m, const V2 *v)
{
    out->x = m->m00 * v->x + m->m01 * v->y;
    out->y = m->m10 * v->x + m->m11 * v->y;
}
/* world -> local (transpose) */
static inline void rotateT(V2 *out, const Mat2 *m, const V2 *v)
{
    out->x = m->m00 * v->x + m->m10 * v->y;
    out->y = m->m01 * v->x + m->m11 * v->y;
}
/* lever arm r turned a quarter turn, in world space */
static inline void perp(V2 *out, const Mat2 *m, const V2 *r)
{
    out->x = m->m00 * r->y + m->m01 * -r->x;
    out->y = m->m10 * r->y + m->m11 * -r->x;
}
static inline float cross(const V2 *a, const V2 *b) { return a->x * b->y - a->y * b->x; }
static inline float dot(const V2 *a, const V2 *b) { return a->x * b->x + a->y * b->y; }

extern "C" float func_0045F5F8(Obj *self, V2 *impulse, const Mat2 *m1, const Mat2 *m2)
{
    Obj *other = &self->objects[self->other];
    float e = func_0045C0B8();
    const V2 *r1 = &self->contact;
    const V2 *nrm = &self->edges[self->edge].normal;
    const V2 *r2 = &other->edges[self->otherEdge].pos;
    V2 n, v1, v2, perp1, perp2, arm1, n2, arm2, sum, dv;

    /* contact normal in world space and the velocity of each body at the contact */
    rotate(&n, m1, nrm);
    perp(&perp1, m1, r1);
    v1.x = self->vel.x - self->angVel * perp1.x;
    v1.y = self->vel.y - self->angVel * perp1.y;
    perp(&perp2, m2, r2);
    v2.x = other->vel.x - other->angVel * perp2.x;
    v2.y = other->vel.y - other->angVel * perp2.y;

    /* rotational terms of the effective mass, each in its body's local frame */
    float k1 = -cross(r1, nrm) * self->invInertia;
    perp(&arm1, m1, r1);
    rotateT(&n2, m2, &n);
    float k2 = -cross(r2, &n2) * other->invInertia;
    perp(&arm2, m2, r2);
    sum.x = k1 * arm1.x + k2 * arm2.x;
    sum.y = k1 * arm1.y + k2 * arm2.y;
    float denom = self->invMass + other->invMass + dot(&sum, &n);

    dv.x = v1.x - v2.x;
    dv.y = v1.y - v2.y;
    float j;
    if (denom != 0.0f)
        j = -(e + 1.0f) * dot(&dv, &n) / denom;
    else
        j = 0.0f;
    impulse->x = j * n.x;
    impulse->y = j * n.y;
    return j;
}
