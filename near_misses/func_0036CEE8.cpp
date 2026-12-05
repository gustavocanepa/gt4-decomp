/* NOT MATCHING: 2 of 199 instructions differ. Not part of the build. */
struct Info { unsigned char b0, count; char pad[0x3a]; signed char active[16]; };
struct Elem { char p0[0x38]; float speed; char p3c[0xc]; float slip; char p4c[0x24]; float lat; float lon; char p78[0x28]; float load; char pa4[0xec - 0xa4 - 0x0]; };
struct Sub { char p0[0x466]; unsigned char mode; unsigned char off; char p468[0x4bc - 0x468]; unsigned char skip; char p4bd[0x53c - 0x4bd]; float scale; char p540[0x610 - 0x540]; float shake; };
struct Obj { char p0[0x10]; int id; char p14[0x104 - 0x14]; Sub sub; };
struct Rumble { signed char small, big; };
extern "C" Info *func_00359510(int);
extern "C" Rumble *func_00353EB8(Obj *);
static inline bool is_active(Info *info, int i, int n) { return i < n && info->active[i] > 0; }
extern "C" void func_0036CEE8(Obj *self) {
 Sub *sub = &self->sub;
 Info *info = func_00359510(self->id);
 Elem *e;
 if ((unsigned)(sub->mode - 1) < 2 || sub->off) {
  func_00353EB8(self)->big = 0;
  func_00353EB8(self)->small = 0;
  return;
 }
 int count = 0;
 float sx = 0;
 int i = 0;
 unsigned char n = info->count;
 float a = 0;
 float b = 0;
 float c = 0;
 float sl = 0;
 float sq = 0;
 for (; i < n; i++) {
  e = (Elem *)((char *)self + 0x164) + i;
  if (info->active[i] > 0) {
   count++;
   sq += e->speed * e->speed;
   sx += e->lat;
   sl += e->lon;
  }
 }
 if (count) sx *= sq / (float)count + 0x1.999998p-4f;
 if (sx < 0) sx = -sx;
 sx *= 0x1.54fdf2p-11f;
 if (sx > 0x1.54fdf2p-2f) sx = 0x1.54fdf2p-2f;
 sl /= 0x1.323ffep+14f;
 sl *= sl;
 if (sl > 0x1.54fdf2p-2f) sl = 0x1.54fdf2p-2f;
 float base = sx + sl;
 if (sub->shake > 0.01f) { c = sub->shake * 8.0f; c += 0.25f; }
 int j = 0;
 if (n) { do {
  e = (Elem *)((char *)self + 0x164) + j;
  if (sub->skip) continue;
  if (e->load > 0) {
   float t = e->load / 0x1.323ffep+14f;
   if (t > 1.0f) t = 1.0f;
   a += t;
  }
  if (!is_active(info, j, n)) continue;
  int k = ((unsigned char *)e)[0x89];
  if (k == 1 || k == 10 || k == 11 || k == 21) {
   float t = e->slip / 0x1.6f7ffep+11f * (sub->scale * 0.015625f);
   if (t < 0) t = -t;
   if (t > 0.25f) t = 0.25f;
   b += t;
  }
  } while (++j < n); }
 float r = a + b;
 if (r < base) r = base;
 if (r < c) r = c;
 int v = (int)(r * 256.0f);
 if (v >= 0x80) v = 0x7f;
 func_00353EB8(self)->big = v;
}
