/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Called from RigidBody::Update: if the body sits inside a car collision zone (all five planes) and one
   of its contact points does too, push it out (func_003E3ED0), play the zone's sound, and fade it if
   its shape says so. */
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;

struct Vec3 { f32 x, y, z; };
struct V4 { f32 x, y, z, w; };

struct Shape {
    u8 pad00[2];
    s8 flags;
    s8 contact_count;
    u8 pad04[0x90 - 0x04];
    f32 limit;
    u8 pad94[0xA0 - 0x94];
};

struct ShapeTable {
    u8 pad[0x20];
    Shape shapes[1];
};

struct RigidBody {
    u8 pad00[0x10];
    Vec3 pos;
    u8 pad1C[0x44 - 0x1C];
    u8 shape;
    u8 fade;
    u8 pad46[0x54 - 0x46];
    f32 push;

    f32 distance(const V4 *p) const
    {
        return p->x * pos.x + p->y * pos.y + p->z * pos.z + p->w;
    }
};

struct CarCollision {
    u8 pad0[0x450];
    int sound;
    u8 pad454[0x4F0 - 0x454];
};

struct CarCollisionTable {
    int pad0;
    int count;
    int pad8;
    CarCollision cars[1];
};

extern CarCollisionTable *RigidBodyManager__carCollision_;
extern ShapeTable *D_006D6054;
extern V4 D_00621D28[];
extern "C" int func_00343BF0(int);
extern "C" f32 func_003E3ED0(RigidBody *, int, int, Vec3 *, CarCollision *);
extern "C" void func_003E29C8(RigidBody *);
extern "C" void func_00350530(int, f32, int, int);

static inline f32 distance(const V4 *p, const Vec3 *v)
{
    return p->x * v->x + p->y * v->y + p->z * v->z + p->w;
}

extern "C" void func_003E3C48(RigidBody *body, Vec3 *contacts, int n)
{
    if (body->fade != 0)
        return;
    CarCollisionTable *table = RigidBodyManager__carCollision_;
    Shape *shape = &D_006D6054->shapes[body->shape];
    int count = table->count;
    for (int i = 0; i < count; i++) {
        CarCollision *car = &table->cars[i];
        if (func_00343BF0(car->sound) != 0)
            continue;
        int j = 0;
        while (j < 5 && !(shape->limit < body->distance(&D_00621D28[i * 5 + j])))
            j++;
        if (j != 5)
            continue;
        for (int k = 0; k < n; k++) {
            for (j = 0; j < 5; j++) {
                if (0.0f < distance(&D_00621D28[i * 5 + j], &contacts[k]))
                    break;
            }
            if (j != 5)
                continue;
            f32 push = func_003E3ED0(body, k, i, &contacts[k], car);
            body->push += push;
            func_003E29C8(body);
            func_00350530(car->sound, push, 2, 9);
            if (shape->flags & 1)
                body->fade = 1;
            return;
        }
    }
}
