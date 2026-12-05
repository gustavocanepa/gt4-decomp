/* compiler: ee-gcc2.96-no-strict-aliasing */
/* RigidBody::Update: one integration step of a free rigid body (debris, cones).
   The orientation is advanced with the 4th-order Forest-Ruth splitting of the
   Euler equations, the position with explicit Euler; then the body is
   collided against the course. */
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;

struct Vec3 { f32 x, y, z; };

struct ShapeFlags {
    u8 bit0 : 1;
    u8 disabled : 1;
    u8 rest : 6;
};

struct Shape {
    u8 pad00[2];
    u8 flags;          /* 0x02: ShapeFlags */
    s8 contact_count;  /* 0x03 */
    Vec3 inertia;      /* 0x04 */
    u8 pad10[0x94 - 0x10];
    f32 mass;          /* 0x94 */
    u8 pad98[0xA0 - 0x98];
};

struct ShapeTable {
    u8 pad[0x20];
    Shape shapes[1];
};

struct RigidBody {
    u8 pad00[4];
    Vec3 rot;          /* 0x04: Euler angles */
    Vec3 pos;          /* 0x10 */
    Vec3 vel;          /* 0x1C */
    Vec3 angvel;       /* 0x28 */
    u8 pad34[0x44 - 0x34];
    u8 shape;          /* 0x44 */
    u8 fade;           /* 0x45 */
    u8 pad46[2];
    int course_area;   /* 0x48 */
    Vec3 *force;       /* 0x4C */
    Vec3 *torque;      /* 0x50 */
    int unknown54;     /* 0x54 */
    u8 contact[8];     /* 0x58 */
};

/* the argument block handed to the course query callback */
struct CollideArgs {
    Vec3 *old_pos;
    RigidBody *body;
    Vec3 *contacts;
    int hit;
};

extern ShapeTable *D_006D6054;
extern void *D_006D6060;
extern int D_00621D08;
extern f32 D_008456B0[4];
extern const f32 D_006A3960[3];
extern "C" int func_003E26D0(void *entry, CollideArgs *args);

extern "C" int func_003E2100(int frame);
extern "C" f32 func_005FE3A0(RigidBody *body);
extern "C" void func_0057D8A0(f32 angle, f32 *s, f32 *c);
extern "C" void func_003E3290(RigidBody *body);
extern "C" void func_003E3458(RigidBody *body, Vec3 *contacts);
extern "C" void func_00395A38(void *course, void *callback, CollideArgs *args, int area,
                              f32 x0, f32 z0, f32 x1, f32 z1);
extern "C" int func_003E29F8(RigidBody *body) throw();
extern "C" void func_003E3748(RigidBody *body, Vec3 *contacts, int count);
extern "C" void func_003E3C48(RigidBody *body, Vec3 *contacts, int count);

#define TWO_PI 0x1.921fb4p+2f

extern "C" int RigidBody__Update(RigidBody *self, f32 dt)
{
    Vec3 contacts[8];
    Vec3 force;
    Vec3 torque;
    Vec3 old_pos;
    f32 sx, cx, sz, cz;
    CollideArgs args;
    Shape *shape;
    int n, i, resting, asleep, f;

    self->unknown54 = 0;
    if (self->fade != 0) {
        self->fade++;
        if (func_003E2100(self->fade) != 0)
            return 0;
    }
    shape = &D_006D6054->shapes[self->shape];
    n = shape->contact_count;
    f = shape->flags >> 1;
    if (f & 1)
        return 1;

    force.x = 0.0f;
    force.y = -shape->mass * 9.81f;
    force.z = 0.0f;
    torque.x = 0.0f;
    torque.y = 0.0f;
    torque.z = 0.0f;
    if (self->force != 0) {
        force.x += self->force->x;
        force.y += self->force->y;
        force.z += self->force->z;
    }
    if (self->torque != 0) {
        torque.x += self->torque->x;
        torque.y += self->torque->y;
        torque.z += self->torque->z;
    }
    old_pos.x = self->pos.x;
    old_pos.y = self->pos.y;
    old_pos.z = self->pos.z;
    func_005FE3A0(self);

    resting = 0;
    if (self->force == 0 && self->torque == 0) {
        for (i = 0; i < n; i++) {
            if (self->contact[i] == 2)
                resting++;
        }
    }
    asleep = resting >= 3;

    if (!asleep) {
        f32 wx = self->angvel.x;
        f32 wy = self->angvel.y;
        f32 wz = self->angvel.z;
        f32 ix = shape->inertia.x;
        f32 iy = shape->inertia.y;
        f32 iz = shape->inertia.z;
        func_0057D8A0(self->rot.x, &sx, &cx);
        func_0057D8A0(self->rot.z, &sz, &cz);
        f32 inv = 1.0f / cx;
        if (D_00621D08 == 0) {
            /* Forest-Ruth coefficients */
            f32 w = 0x1.59e8b6p-1f;
            f32 v = -0x1.67a2d8p-3f;
            int one = 1;
            D_008456B0[3] = w;
            D_008456B0[0] = w;
            /* The do-while is only here to stop the scheduler moving the guard store; the original
               source was likely written differently. */
            do { D_00621D08 = one; D_008456B0[1] = v; D_008456B0[2] = v; } while (0);
        }
        f32 h = dt * D_008456B0[0];
        f32 t = (wx * sz - wy * cz) * inv;
        self->rot.x += -(wx * cz + wy * sz) * h;
        self->rot.y += t * h;
        self->rot.z += -(t * sx + wz) * h;
        for (i = 0; i < 3; i++) {
            f32 k = dt * D_006A3960[i];
            self->angvel.x += (torque.x + (iy - iz) * wy * wz) * k / ix;
            self->angvel.y += (torque.y + (iz - ix) * wz * wx) * k / iy;
            self->angvel.z += (torque.z + (ix - iy) * wx * wy) * k / iz;
            func_0057D8A0(self->rot.x, &sx, &cx);
            func_0057D8A0(self->rot.z, &sz, &cz);
            inv = 1.0f / cx;
            wx = self->angvel.x;
            wy = self->angvel.y;
            wz = self->angvel.z;
            h = dt * D_008456B0[i + 1];
            t = (wx * sz - wy * cz) * inv;
            self->rot.x += -(wx * cz + wy * sz) * h;
            self->rot.y += t * h;
            self->rot.z += -(t * sx + wz) * h;
        }
        if (self->rot.x < 0.0f)
            self->rot.x += TWO_PI;
        if (TWO_PI <= self->rot.x)
            self->rot.x -= TWO_PI;
        if (self->rot.y < 0.0f)
            self->rot.y += TWO_PI;
        if (TWO_PI <= self->rot.y)
            self->rot.y -= TWO_PI;
        if (self->rot.z < 0.0f)
            self->rot.z += TWO_PI;
        if (TWO_PI <= self->rot.z)
            self->rot.z -= TWO_PI;

        f32 inv_mass = 1.0f / shape->mass;
        self->pos.x += self->vel.x * dt;
        self->pos.y += self->vel.y * dt;
        self->pos.z += self->vel.z * dt;
        self->vel.x += force.x * inv_mass * dt;
        self->vel.y += force.y * inv_mass * dt;
        self->vel.z += force.z * inv_mass * dt;
    }
    func_005FE3A0(self);
    func_003E3290(self);
    func_003E3458(self, contacts);
    if (!asleep) {
        f32 x0, x1, z0, z1;
        if (old_pos.x < self->pos.x) {
            x0 = old_pos.x;
            x1 = self->pos.x;
        } else {
            x1 = old_pos.x;
            x0 = self->pos.x;
        }
        if (old_pos.z < self->pos.z) {
            z0 = old_pos.z;
            z1 = self->pos.z;
        } else {
            z1 = old_pos.z;
            z0 = self->pos.z;
        }
        CollideArgs *a = &args;
        a->old_pos = &old_pos;
        a->body = self;
        a->contacts = contacts;
        a->hit = 0;
        func_00395A38(D_006D6060, (void *)func_003E26D0, a, self->course_area, x0, z0, x1, z1);
    }
    if (!asleep) {
        if (!func_003E29F8(self))
            return 0;
        func_003E3748(self, contacts, n);
    }
    func_003E3C48(self, contacts, n);
    return 1;
}
