/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (duplicated flag-clear arms; nz/nx temporaries with y stored before x in both arms; p->vel.y beside the vel alias). Rewritten naturally it is 281 of 291 instructions off. Not part of the build. */
/* Moves each active edge node along its polyline: for the 8 edges (0x44 bytes at obj+8, active when flag bit 0 is set)
 * it steps the node back to the previous point when the dot product is negative, or forward when the segment's
 * projection is shorter than it, re-normalising the direction after a move. When both cross-product tests pass it
 * corrects the position at +0x390, projects the velocity (+0x3C4) onto the direction and updates the spin (+0x3D0);
 * otherwise it clears flag bit 0. Writing the flag clear as separate statements hoists the -2 mask into s3, and the
 * cross2()/dot2() inlines put the stack pointers in the original's temporaries. */
struct V2 {
    float x, y;
    V2() {}
    V2(float ax, float ay) : x(ax), y(ay) {}
    V2 &operator+=(const V2 &o) { x += o.x; y += o.y; return *this; }
    V2 &operator-=(const V2 &o) { x -= o.x; y -= o.y; return *this; }
};
struct Node { float x, y, z; short index; unsigned short flags; };
struct Edge {
    char pad[0x10];
    V2 pos;
    float x2, y2;
    int flags;
    int hit;
    float t;
    Node *node;
    V2 dir;
    char tail[0xC];
};
struct Obj {
    int f0;
    float f4;
    Edge e[8];
    char pad1[0x390 - 0x228];
    V2 pos;
    char pad2[0x3c4 - 0x398];
    V2 vel;
    float f3cc;
    float spin;
    char pad3[0x498 - 0x3d4];
    float f498;
};
static inline float fsqrt(float x) { float r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }
static inline float dot2(const V2 &a, const V2 &b) { return a.x * b.x + a.y * b.y; }
static inline float cross2(const V2 &a, const V2 &b) { return a.x * b.y - a.y * b.x; }
static inline void normalize(V2 &v) {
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
extern "C" void func_0045D0E0(Obj *p) {
    for (int i = 0; i < 8; i++) {
        if (!(p->e[i].flags & 1)) continue;
        Node *n = p->e[i].node;
        Node *next = n + 1;
        if (n->index < 0) next += n->index;
        V2 &dir = p->e[i].dir;
        V2 d(p->e[i].pos.x - n->x, p->e[i].pos.y + n->z);
        float dot = d.x * dir.x + d.y * dir.y;
        if (dot < 0.0f) {
            Node *prev = n - 1;
            if (n->index > 0) prev += n->index;
            V2 nrm(n->x - prev->x, prev->z - n->z);
            normalize(nrm);
            p->e[i].dir = nrm;
            p->e[i].node = prev;
            n = prev;
            float nz = n->z;
            float nx = n->x;
            d.y = p->e[i].pos.y + nz;
            d.x = p->e[i].pos.x - nx;
            dot = dot2(d, nrm);
        } else if ((next->x - n->x) * dir.x - (next->z - n->z) * dir.y < dot) {
            Node *nn = next + 1;
            if (next->index < 0) nn += next->index;
            V2 nrm(nn->x - next->x, next->z - nn->z);
            normalize(nrm);
            p->e[i].dir = nrm;
            p->e[i].node = next;
            n = next;
            float nz = n->z;
            float nx = n->x;
            d.y = p->e[i].pos.y + nz;
            d.x = p->e[i].pos.x - nx;
            dot = dot2(d, nrm);
        }
        V2 &vel = p->vel;
        if (vel.x * dir.y - vel.y * dir.x >= 0.0f) {
            if (d.x * dir.y - d.y * dir.x > 0.0f) {
                V2 corr(n->x + dir.x * dot - p->e[i].pos.x, dir.y * dot - n->z - p->e[i].pos.y);
                p->pos += corr;
                V2 old = vel;
                float proj = dir.x * vel.x + dir.y * vel.y;
                vel.x = proj * dir.x;
                p->vel.y = proj * dir.y;
                old -= vel;
                V2 r = p->e[i].pos;
                r -= p->pos;
                p->spin -= cross2(r, old) * p->f498 * p->f4;
                continue;
            }
            p->e[i].flags &= ~1;
        } else {
            p->e[i].flags &= ~1;
        }
    }
}
