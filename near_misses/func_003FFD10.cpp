/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 93 of 445 instructions differ. Not part of the build.
 * D132: in the third block, half = lo * 0.5f computed after the ang initialiser (independent):
 * 167 of 447 -> 93 of 445, now retail's length (tools/regsearch.py without its do-while recipes). */
/* Natural form. Reading the y components through Vec::operator[] (tmp[1], dir[1], anchor->pos[1])
 * gives retail's hoisted &tmp.y / &dir.y registers in the item loop (124 -> 56 aligned). With it,
 * the function matches once the last loop has two pointer locals, Vec *dp = &d and Vec *dirp = &dir
 * (and anchor->dir[1] for the anchor's heading): named pointers survive to the allocator, so the
 * last loop's &d stays the items pointer ($s4) and &dir gets $s6. Written as &d / &dir, gcse copies
 * the items pointer into a new pseudo and &dir gets none. Inline helpers with Vec * parameters do
 * not give it (integrate substitutes the constant address), nor do 55 placements of h, d and dir,
 * Vec::set or reference prototypes. The two pointer locals only steer addressing (PR #132 review),
 * so the draft stays in this form. See attempts.jsonl. */
/* Inferred: builds the list of up to 64 candidate points for a course object (0x1D00 bytes of
 * 0x74-byte entries; count in self->count). Each entry holds a position, a direction, a distance
 * band from func_003FFC68 and a height range. The entries are: the optional anchor first; then the
 * items func_003FDC50 finds near src (an item with flag 4 takes its height range from the ground
 * height func_003FE358 returns); then, when src has an object, points at random angles around it
 * that func_003FFA48 accepts, until the list is full. func_005F5268 subtracts in place and returns
 * its destination. */
static inline float fsqrt(float x) {
    float r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

struct Vec {
    float x, y, z;
    float &operator[](int i) { return (&x)[i]; }
    const float &operator[](int i) const { return (&x)[i]; }
};
struct Item { int flags; Vec pos; };
struct Anchor { Vec pos; Vec dir; float f18; };
struct Entry {
    Item *item;
    Vec pos;
    Vec dir;
    float range;
    float dist;
    float angle;
    float half;
    float bottom;
    float top;
    Vec off;
    float limit;
    float dist2;
    int a, b, c, d;
    float f58;
    char pad5C[0x10];
    union { int i; unsigned short h; } f6C;
    char pad70[4];
};
struct Self { int id; int count; Entry *list; int pad; void *buf; };
struct Ctx { char pad[0x80]; int id; };
struct Info { char pad[0x18]; void *obj; };
struct Src { char pad[0x10]; Info *info; };

extern "C" void func_003FF9A0(Self *);
extern "C" void *func_00575DC8(unsigned);
extern "C" void func_003FC618(Src *, Vec *);
extern "C" void *func_005A48D8(void *, int, unsigned);
extern "C" void func_005F5040(const Vec *, Vec *);
extern "C" Vec *func_005F5268(Vec *, const Vec *);
extern "C" float func_005F5010(const Vec *);
extern "C" void func_003FFC68(float *, float *, float);
extern "C" float func_0036EAD8(float);
extern "C" float func_0036EB98(float, float);
extern "C" float func_0036EA50(const Vec *);
extern "C" float func_0036EA98(const Vec *);
extern "C" float func_0036EBE8(float, float, float);
extern "C" int func_003FDC50(Ctx *, Src *, Item **, int);
extern "C" float func_003FE358(int, Vec *, int *);
extern "C" float func_00578598(int);
extern "C" unsigned func_003FFA48(float, int, void *, int, Vec *, float *);

extern "C" void func_003FFD10(Self *self, Ctx *ctx, Src *src, int seed, Anchor *anchor)
{
    int idx = -1;
    int id = ctx->id;
    func_003FF9A0(self);
    self->id = ctx->id;
    self->list = (Entry *)func_00575DC8(0x1D00);
    self->buf = func_00575DC8(0x20);
    Entry *e = self->list;
    Vec pos;
    func_003FC618(src, &pos);
    Vec zero;
    func_005A48D8(&zero, 0, sizeof(Vec));
    Vec tmp;
    float lo, hi;
    if (anchor != 0) {
        func_005F5040(&pos, &tmp);
        func_005F5268(&tmp, &anchor->pos);
        float dist = fsqrt(func_005F5010(&tmp));
        if (dist < 0.1f) dist = 0.1f;
        func_003FFC68(&lo, &hi, dist);
        lo = anchor->f18;
        if (hi < anchor->f18) lo = hi;
        float half = hi * 0.5f;
        float ang = func_0036EB98(0.0f, func_0036EAD8(anchor->dir[1])) + -90.0f;
        if (hi <= ang) ang = -hi * 0.5f;
        e->item = 0;
        func_005F5040(&anchor->pos, &e->pos);
        func_005F5040(&anchor->dir, &e->dir);
        e->range = hi;
        e->dist = dist;
        e->bottom = anchor->pos[1];
        e->top = anchor->pos[1];
        e->angle = ang;
        e->half = half;
        func_005F5040(&zero, &e->off);
        e->limit = lo;
        e->dist2 = dist;
        e->a = 5;
        e->b = 3;
        e->c = 10;
        e->d = 6;
        e->f58 = 0.0f;
        e->f6C.i = e->f6C.h;
        e++;
        self->count++;
    }
    {
        Item *items[63];
        int n = func_003FDC50(ctx, src, items, 63);
        for (int i = 0; i < n; i++) {
            Item *p = items[i];
            float px = p->pos.x, py = p->pos.y, pz = p->pos.z;
            tmp.x = px;
            tmp[1] = py;
            tmp.z = pz;
            Vec d;
            func_005F5040(&pos, &d);
            func_005F5268(&d, &tmp);
            float dist = fsqrt(func_005F5010(&d));
            if (dist < 0.1f) dist = 0.1f;
            func_003FFC68(&hi, &lo, dist);
            Vec dir;
            dir[1] = func_0036EBE8(func_0036EA50(&d), hi, 0x1.cccccap-2f);
            dir.x = func_0036EA98(&d);
            dir.z = 0.0f;
            float half = lo * 0.5f;
            float ang = func_0036EB98(0.0f, func_0036EAD8(dir[1])) + -90.0f;
            if (lo <= ang) ang = -lo * 0.5f;
            idx = -1;
            float top = tmp[1];
            float h = func_003FE358(id, &tmp, &idx);
            float bottom = top;
            if (idx >= 0 && (items[i]->flags & 4)) {
                top = h + 3.0f;
                bottom = h + 0.4f;
                if (top < tmp[1]) top = tmp[1];
            }
            e->item = items[i];
            func_005F5040(&tmp, &e->pos);
            func_005F5040(&dir, &e->dir);
            e->range = lo;
            e->dist = dist;
            e->bottom = bottom;
            e->top = top;
            e->angle = ang;
            e->half = half;
            func_005F5040(&zero, &e->off);
            e->limit = hi;
            e->dist2 = dist;
            e->a = 5;
            e->b = 3;
            e->c = 10;
            e->d = 6;
            e->f6C.i = e->f6C.h;
            e->f58 = 0.0f;
            e++;
            self->count++;
        }
    }
    Info *info = src->info;
    int rem = 64 - self->count;
    if (info != 0) {
        int i = 0;
        void *obj = info->obj;
        float base = func_00578598(seed) * 360.0f;
        if (rem > 0) {
            float step = 360.0f / rem;
            float h;
            Vec d;
            Vec dir;
            do {
              float a = i;
              a = step * (a + func_00578598(seed) * 0.7f) + base;
              if (func_003FFA48(func_0036EAD8(a), id, obj, seed, &tmp, &h) != 0) {
                  func_005F5040(&pos, &d);
                  func_005F5268(&d, &tmp);
                  float dist = fsqrt(func_005F5010(&d));
                  if (dist < 0.1f) dist = 0.1f;
                  func_003FFC68(&hi, &lo, dist);
                  dir[1] = func_0036EBE8(func_0036EA50(&d), hi, 0x1.cccccap-2f);
                  dir.x = func_0036EA98(&d);
                  dir.z = 0.0f;
                  float ang = func_0036EB98(0.0f, func_0036EAD8(dir[1])) + -90.0f;
                  float half = lo * 0.5f;
                  if (lo <= ang) ang = -lo * 0.5f;
                  float top = h + 3.0f;
                  h += 0.4f;
                  if (top < tmp[1]) tmp[1] = top;
                  e->item = 0;
                  func_005F5040(&tmp, &e->pos);
                  func_005F5040(&dir, &e->dir);
                  e->range = lo;
                  e->dist = dist;
                  e->bottom = h;
                  e->top = top;
                  e->angle = ang;
                  e->half = half;
                  func_005F5040(&zero, &e->off);
                  e->limit = hi;
                  e->dist2 = dist;
                  e->a = 5;
                  e->b = 3;
                  e->c = 10;
                  e->d = 6;
                  e->f6C.i = e->f6C.h;
                  e->f58 = 0.0f;
                  e++;
                  self->count++;
              }
              i++;
            } while (i < rem);
        }
    }
}
