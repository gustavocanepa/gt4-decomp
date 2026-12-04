typedef float f32;
struct Q { char pad[8]; f32 x, y, z, w; };
static inline f32 sqrtf_(f32 x) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }
extern "C" f32 func_0040A338(Q *a, Q *b) {
 f32 ax = a->x, ay = a->y, az = a->z, aw = a->w, bx = b->x, by = b->y, bz = b->z, bw = b->w;
 if (ax == bx && ay == by && az == bz && aw == bw) return 1.0f;
 f32 px = ax * aw, py = ay * aw, pz = az * aw;
 f32 qx = bx * bw, qy = by * bw, qz = bz * bw;
 f32 cx = px - qx;
 f32 cy = py - qy;
 f32 cz = pz - qz;
 f32 d = ax * bx + ay * by + az * bz;
 f32 r = (0x1.bb67aep+0f - sqrtf_(cx * cx + cy * cy + cz * cz)) / 0x1.bb67aep+0f * d;
 if (r < 0.0f) return 0.0f;
 if (1.0f < r) return 1.0f;
 return r;
}
