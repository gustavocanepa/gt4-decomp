/* compiler: ee-gcc2.96-nsa-nosib-as2004 */
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned long u64;
typedef float f32;

struct Vec3 { f32 x, y, z; };
struct Plane { f32 a, b, c, d; };
struct Mesh { char pad[0x30]; s32 count; Plane *verts; };
struct Car { char pad0[8]; void *course; char pad1[0x5AC - 0xC]; s32 id; char pad2[0x648 - 0x5B0]; Vec3 pos; };
struct Self;
struct VEntry { s16 delta; s16 index; void *fn; };
class Self { public: void *model; Car *car; virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual Mesh *mesh(); virtual void b10(); virtual void b11(); virtual void b12(); virtual void b13(); virtual void b14(); virtual void b15(); virtual void b16(); virtual void b17(); virtual void b18(); virtual void b19(); virtual void b20(); virtual void b21(); virtual void b22(); virtual void b23(); virtual void b24(); virtual void b25(); virtual void b26(); virtual void b27(); virtual void b28(); virtual void b29(); virtual void b30(); virtual void b31(); virtual void b32(); virtual void b33(); virtual void b34(); virtual void b35(); virtual void b36(); virtual void plane(Plane *out, f32 t); };
struct Shadow { char pad[0x98]; f32 radius; s32 lo; s32 hi; f32 scale; s32 always; };
extern "C" Shadow particle_param_;
typedef Mesh *(*MeshFn)(void *self);
typedef void (*PlaneFn)(void *self, Plane *out, f32 t);

extern "C" s32 Automobile__getDrawMode(Car *);
extern "C" void func_00395930(void *, Vec3 *, s32 *, s32 *, Plane *);
extern "C" void func_004595C8(void *, f32);
extern "C" void func_00459610(void *, f32);
extern "C" void func_004A53F8(void);
extern "C" void func_004A5400(void);
extern "C" void func_004A7454(void);
extern "C" void func_004A7844(f32, f32, f32);
extern "C" void func_003C24A8(void *, Vec3 *, Vec3 *, Plane *, s32);

static inline void store_row31(Vec3 *v) {
    u64 lo;
    u32 hi;
    __asm__ volatile("qmfc2.ni %0, $vf31" : "=r"(lo));
    __asm__("pcpyud %0, %1, %1" : "=r"(hi) : "r"(lo));
    __asm__ volatile("usd %1, %0" : "=m"(*(u64 *)&v->x) : "r"(lo));
    __asm__ volatile("usw %1, %0" : "=m"(*(u32 *)&v->z) : "r"(hi));
}

extern "C" void RaceCarModel__virtual_33(Self *self, void *out, f32 t) {
    Vec3 m;
    Plane ground;
    Plane plane;
    Vec3 q;
    s32 id;
    s32 kind;
    Car *car = self->car;
    Mesh *mesh = self->mesh();
    void *course = car->course;
    s32 n;
    s32 i;
    Shadow *sh;
    Vec3 *pos;
    Vec3 *qp;

    if (Automobile__getDrawMode(car) < 2)
        return;
    n = mesh->count;
    if (n == 0)
        return;
    self->plane(&plane, t);
    sh = &particle_param_;
    pos = &car->pos;
    qp = &q;
    qp->x = pos->x;
    q.y = pos->z;
    q.z = -pos->y;
    if (q.x * q.x + q.y * q.y + q.z * q.z < sh->radius * sh->radius * 0.07716049477458001f)
        return;

    func_004A53F8();
    func_004A7454();
    func_004595C8(self->model, t);
    __asm__ volatile("vnop");
    store_row31(&m);
    func_00459610(self->model, t);
    id = car->id;
    kind = 0;
    func_00395930(course, &m, &id, &kind, &ground);
    if (id < 0) {
    fail:
        func_004A5400();
        return;
    }
    switch (kind) {
    case 0: case 1: case 7: case 9: case 10: case 11: case 12:
        for (i = 0; i < n; i++) {
            Plane *v;
            f32 h;
            func_004A53F8();
            v = &mesh->verts[i];
            func_004A7844(v->a, v->b, v->c);
            store_row31(&m);
            h = -(ground.a * m.x + ground.c * m.z + ground.d) / ground.b;
            if (m.y < h || sh->always) {
                s32 k = (s32)((h - m.y) * sh->scale);
                if (k < sh->lo)
                    k = sh->lo;
                if (sh->hi < k)
                    k = sh->hi;
                m.y = -(plane.a * m.x + plane.c * m.z + plane.d) / plane.b + 0.049999998137354854f;
                func_003C24A8(out, &m, &q, &plane, k);
            }
            func_004A5400();
        }
        func_004A5400();
        return;
    default:
        goto fail;
    }
}


