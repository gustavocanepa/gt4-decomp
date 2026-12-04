/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef float f32;
struct V3 {
    f32 x, y, z;
    V3() {}
    V3(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    V3 &operator=(const V3 &o) { x = o[0]; y = o[1]; z = o[2]; return *this; }
    const f32 &operator[](int n) const { return *(const f32 *)((const char *)this + n * 4); }
};
struct V4 { f32 x, y, z, w; };
struct Info { f32 a, b, c, d, e, f; int g; Info() { a = 0.0f; b = 0.0f; g = 0; f = 0.0f; e = 0.0f; d = 0.0f; c = 0.0f; } };
struct Self { char pad[0x2C]; V3 pos; f32 h; };
extern "C" {
void func_00395380(void *, V4 *, int);
int func_00409B48(void *, Info *, f32, f32, f32);
void func_00408B08(Self *, int, void *, void *);
}
extern "C" void func_00408DB8(Self *self, int a1, void *obj, void *o2) {
    V4 v;
    Info info;
    func_00395380(obj, &v, a1);
    if (func_00409B48(obj, &info, v.x, v.y, v.z)) v.y = info.a;
    self->pos = V3(v.x, v.y, v.z);
    self->h = v.w + 0x1.91eb84p+1f;
    func_00408B08(self, 0, obj, o2);
    func_00408B08(self, 1, obj, o2);
    func_00408B08(self, 2, obj, o2);
}
