/* NOT MATCHING: 2 of 86 instructions differ. Not part of the build. */
typedef float f32; typedef int s32; typedef unsigned short u16;
struct Vec2 { f32 x, y; };
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct State { s32 pad; Vec2 pos; };
struct Entry { char b[16]; };
struct Seg { s32 a; u16 id; char pad[0x3A]; };
struct Course { char pad[0x1C]; Seg *segs; s32 p20; Entry *entries; };
struct Owner { char pad[0xCC]; Course *course; };
struct Obj { s32 p0; Owner *owner; };
struct PQ { char pad[0x20]; Vec2 from; char p1[8]; Vec2 to; char p2[8]; };
extern "C" void func_005F5040(Vec4 *, Vec4 *);
extern "C" void func_005F5230(Vec4 *, void *);
extern "C" float func_003C9A38(Entry *self, const Vec2 *from, const Vec2 *to, State *state);
extern "C" void func_003FEE08(Vec4 *pos, void *arg1, Obj *obj, s32 idx, State *st) {
    Vec4 a, b;
    PQ pq;
    Vec4 *c = &b;
    s32 i; f32 g;
    
    Course *co = obj->owner->course; Seg *s = co->segs + idx; Entry *e = co->entries + s->id;
    func_005F5040(pos, &a);
    func_005F5040(pos, c);
    func_005F5230(c, arg1);
    pq.from.x = a.x;
    pq.from.y = a.z;
    pq.to.x = c->x;
    pq.to.y = c->z;
    for (i = 0; i < 4; i++) {
        Vec2 *f = &pq.from;
        f32 t = func_003C9A38(e, f, &pq.to, st);
        if (t <= 0.0f) break;
        f32 dx = pq.to.x - pq.from.x; f32 dy = pq.to.y - pq.from.y;
        *f = st->pos;
        g = dx * t;
        pq.to.x = pq.from.x + g; pq.to.y = pq.from.y + dy * t;
    }
    g = st->pos.y; { f32 x = ((f32 *)&st->pos)[0]; pos->x = x; } pos->z = g;
}
