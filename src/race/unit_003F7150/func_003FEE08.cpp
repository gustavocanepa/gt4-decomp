/* compiler: ee-gcc2.96-no-strict-aliasing */

struct Vec3 { float x, y, z; };

static inline void setPosition(Vec3 *out, float x, float y, float z) {
    out->z = z;
    out->y = y;
    out->x = x;
}

struct Point { float x, z; };

// Caller-owned state persists across queries. The polygon routines also
// update the feature indices used to continue a previous contact.
struct Contact {
    int kind;
    Point position;
    int hits, polygonIndex, edge, vertex;
    float distance;
    float angle;
};

// Provisional course layouts based on the region lookup in 003FECB0.
struct Polygon;
struct PolygonSet {
    unsigned short unknown, count;
    Polygon **polygons;
    char pad[8];
};
struct Region {
    unsigned flags;
    unsigned short polygonSet;
    char pad[0x3a];
};
struct Course {
    char pad[0x1c];
    Region *regions;
    char gap[4];
    PolygonSet *sets;
};
struct Owner { char pad[0xcc]; Course *course; };
struct Context { char pad[4]; Owner *owner; };

// Only the two XZ pairs are passed to the polygon query.
// The purpose of the other stack space is unknown.
struct Sweep {
    char unknown[0x20];
    Point from;
    char gap[8];
    Point to;
    char tail[8];
};

extern "C" void func_005F5040(const Vec3 *source, Vec3 *destination);
extern "C" Vec3 *func_005F5230(Vec3 *destination, const Vec3 *offset);
extern "C" float func_003C9A38(PolygonSet *, const Point *, const Point *, Contact *);

// Resolve horizontal movement in the region selected by 00371530.
// The caller keeps the original position in case validation fails.
extern "C" void func_003FEE08(Vec3 *position, const Vec3 *offset, Context *context,
                              int regionIndex, Contact *contact) {
    float component;
    Vec3 start, end;
    Sweep sweep;
    Vec3 *target = &end;
    Course *course = context->owner->course;
    Region *region = course->regions + regionIndex;
    PolygonSet *set = course->sets + region->polygonSet;

    func_005F5040(position, &start);
    func_005F5040(position, target);
    func_005F5230(target, offset);
    sweep.from.x = start.x;
    sweep.from.z = start.z;
    sweep.to.x = target->x;
    sweep.to.z = target->z;

    // Continue from the resolved contact while the query returns a positive scale.
    for (int i = 0; i < 4; ++i) {
        Point *from = &sweep.from;
        float scale = func_003C9A38(set, from, &sweep.to, contact);
        if (scale <= 0.0f)
            break;
        float dx = sweep.to.x - sweep.from.x;
        float dz = sweep.to.z - sweep.from.z;
        *from = contact->position;
        component = dx * scale;
        sweep.to.x = sweep.from.x + component;
        sweep.to.z = sweep.from.z + dz * scale;
    }

    // Preserve height when projecting the resolved point back into 3D.
    float x = contact->position.x;
    component = contact->position.z;
    setPosition(position, x, position->y, component);
}
