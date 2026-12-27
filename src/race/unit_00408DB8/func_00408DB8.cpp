/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "race/concourse_lighting.h"
struct V3 {
    f32 x, y, z;
    V3() {}
    V3(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    V3 &operator=(const V3 &o) { x = o[0]; y = o[1]; z = o[2]; return *this; }
    const f32 &operator[](int n) const { return *(const f32 *)((const char *)this + n * 4); }
};
struct V4 { f32 x, y, z, w; };
struct Info : LightProbe { Info() { clear(); } };
struct Self { char pad[0x2C]; V3 pos; f32 h; };
extern "C" {
void func_00395380(CourseScene *, V4 *, int);
void func_00408B08(Self *, int, CourseScene *, void *);
}
extern "C" void func_00408DB8(Self *self, int a1, CourseScene *scene, void *o2) {
    V4 v;
    Info info;
    func_00395380(scene, &v, a1);
    if (func_00409B48(scene, &info, v.x, v.y, v.z)) v.y = info.height;
    self->pos = V3(v.x, v.y, v.z);
    self->h = v.w + 0x1.91eb84p+1f;
    func_00408B08(self, 0, scene, o2);
    func_00408B08(self, 1, scene, o2);
    func_00408B08(self, 2, scene, o2);
}
