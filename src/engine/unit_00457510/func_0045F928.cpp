/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Separates two overlapping bodies (called from func_0045F340): the other body's contact point (edge pos at +0x228,
 * rotated by m2) is offset by the position difference, projected on this body's rotated edge normal (m1) plus the
 * edge's plane distance; when that penetration is positive, each body's position (+0x390) is pushed half the depth
 * along the normal in opposite directions. Computing the relative vector before rotating the normal reproduces the
 * original's schedule (normal stores after the relative vector, only a.x reloaded). */
struct Vec { float x, y; float spare[2]; };
struct V2 { float x, y; };
struct Edge {
    V2 pos;          /* 0x00 */
    V2 unk8;         /* 0x08 */
    V2 normal;       /* 0x10 */
    float dist;      /* 0x18 */
    char pad1c[0x2C - 0x1C];
};
struct Obj {
    float invMass;          /* 0x000 */
    float invInertia;       /* 0x004 */
    char pad8[0x228 - 0x8];
    Edge edges[8];          /* 0x228 */
    char pad388[0x390 - 0x388];
    V2 pos;                 /* 0x390 */
    char pad398[0x408 - 0x398];
    int edge;               /* 0x408 */
    int other;              /* 0x40C */
    int otherEdge;          /* 0x410 */
    V2 contact;             /* 0x414 */
    char pad41c[0x4A8 - 0x41C];
    Obj *objects;           /* 0x4A8 */
    char pad4ac[0x4F0 - 0x4AC];
};

static inline void rotV(Vec *out, const float *m, const V2 *v)
{
    out->x = m[0] * v->x + m[1] * v->y;
    out->y = m[2] * v->x + m[3] * v->y;
}

extern "C" void func_0045F928(Obj *self, float *m1, float *m2)
{
    Obj *other = &self->objects[self->other];
    V2 *r2 = &other->edges[self->otherEdge].pos;
    Vec d, n, a, push;
    rotV(&a, m2, r2);
    d.x = other->pos.x - self->pos.x + a.x;
    d.y = other->pos.y - self->pos.y + a.y;
    V2 *nrm = &self->edges[self->edge].normal;
    rotV(&n, m1, nrm);
    float dist = n.x * d.x + n.y * d.y + self->edges[self->edge].dist;
    if (dist <= 0.0f) return;
    dist = -dist;
    push.x = dist * n.x * 0.5f;
    push.y = dist * n.y * 0.5f;
    other->pos.x += push.x;
    other->pos.y += push.y;
    self->pos.x -= push.x;
    self->pos.y -= push.y;
}
