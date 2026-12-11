/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int u32;
struct Vec { volatile float x, y, z; };
struct Self { char pad[0xc]; float alpha; char pad10[0x10]; u32 flags; };
extern "C" Vec *pglAllocatePacket(int);
extern "C" int func_003AFEC8(u32, float);
extern "C" void pgluTriangleStrip3fv(int, void *, void *, void *, int, int);
static inline float maxf(float a,float b) { float r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline float minf(float a,float b) { float r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
extern "C" void RaceSimpleBarMeter__render_bar(Self *self, u32 color, float x, float y, float w, float h, float a, float b) {
 Vec *v = pglAllocatePacket(5);
 volatile int *c = (volatile int *)pglAllocatePacket(2);
 u32 flags = self->flags;
 float lo, hi, mid;
 if (!(flags & 2)) {
  a = minf(maxf(a, 0.0f), 1.0f);
  b = minf(maxf(b, 0.0f), 1.0f);
  hi = maxf(a, b);
  lo = minf(a, b);
  mid = 0.0f;
 } else {
  a = minf(maxf(a * 0.5f + 0.5f, 0.0f), 1.0f);
  b = minf(maxf(b * 0.5f + 0.5f, 0.0f), 1.0f);
  hi = maxf(a, b);
  lo = minf(a, b);
  mid = 0.5f;
 }
 switch (flags & 1) {
 case 0: {
  float y1 = y + h, x1 = x + w;
  float d1 = h * mid, d2 = h * hi, d0 = h * lo;
  float p0 = y1 - d0, p1 = y1 - d1, p2 = y1 - d2;
  v[0].x = x; v[0].y = p2;
  v[1].x = x1; v[1].y = p2;
  v[2].x = x; v[2].y = p0;
  v[3].x = x1; v[3].y = p0;
  v[4].x = x; v[4].y = p1;
  v[5].x = x1; v[5].y = p1;
  break; }
 case 1: {
  float x1 = x + w, y1 = y + h;
  float d1 = w * mid, d2 = w * hi, d0 = w * lo;
  float p0 = x1 - d0, p1 = x1 - d1, p2 = x1 - d2;
  v[0].x = p2; v[0].y = y;
  v[1].x = p2; v[1].y = y1;
  v[2].x = p0; v[2].y = y;
  v[3].x = p0; v[3].y = y1;
  v[4].x = p1; v[4].y = y;
  v[5].x = p1; v[5].y = y1;
  break; }
 }
 v[0].z = 0; v[1].z = 0; v[2].z = 0; v[3].z = 0; v[4].z = 0; v[5].z = 0;
 color = func_003AFEC8(color, self->alpha);
 c[0] = 0; c[1] = 0; c[2] = color; c[3] = color; c[4] = color; c[5] = color;
 pgluTriangleStrip3fv(6, (void *)v, 0, (void *)c, 0, 0);
}
