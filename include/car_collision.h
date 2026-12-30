#ifndef GT4_CAR_COLLISION_H
#define GT4_CAR_COLLISION_H

// Reconstructed EE layout, 32-bit pointers. Names are descriptive.
// See knowledge/car-collision.md for evidence, including the distinction between 8 vertices and 6 cars.
namespace CarCollision {

struct Car;
struct Course;
struct Conductor;
// 16-byte runway records; signed connection offset and flags at +0xC/+0xE.
struct RunwayVertex { float x, y, z; short index; unsigned short flags; };

struct Vec2 {
    float x, y;
    Vec2() {}
    Vec2(float ax, float ay) : x(ax), y(ay) {}
    void set(float ax, float ay) { x = ax; y = ay; }
    Vec2 &operator+=(const Vec2 &o) { x += o.x; y += o.y; return *this; }
    Vec2 &operator-=(const Vec2 &o) { x -= o.x; y -= o.y; return *this; }
};

struct Vertex {
    Vec2 local;                 // 0x00
    Vec2 radial;                // 0x08  unit vector from body origin
    Vec2 world;                 // 0x10
    Vec2 predicted;             // 0x18
    int flags;                  // 0x20  bit 0 course contact, bit 1 car contact
    int courseHit;              // 0x24
    float fraction;             // 0x28
    RunwayVertex *segment;      // 0x2C  first vertex of course segment
    Vec2 tangent;               // 0x30
    unsigned char unknown38[4]; // 0x38
    int carIndex;               // 0x3C  partner for persistent contact
    int edgeIndex;              // 0x40  edge on that partner
};

struct Edge {
    Vec2 a;                     // 0x00  local vertex i
    Vec2 b;                     // 0x08  local vertex (i + 1) mod 8
    Vec2 normal;                // 0x10
    float offset;               // 0x18  -dot(normal, a)
    int state1C;                // 0x1C  cleared at setup, tested by 0045CA60
    int courseHit;              // 0x20
    float fraction;             // 0x24
    RunwayVertex *coursePoint;  // 0x28
};

struct Body {
    float inverseMass;          // 0x000
    float inverseInertia;       // 0x004
    Vertex vertices[8];         // 0x008
    Edge edges[8];              // 0x228
    float radius;               // 0x388

    // Normalized time within one step. The collision plane uses (world X, -world Z).
    float startTime;            // 0x38C
    Vec2 position;              // 0x390
    float height;               // 0x398
    float angle;                // 0x39C
    float endTime;              // 0x3A0
    Vec2 predictedPosition;     // 0x3A4
    float predictedHeight;      // 0x3AC
    float predictedAngle;       // 0x3B0
    Vec2 delta;                 // 0x3B4
    float heightDelta;          // 0x3BC
    float angleDelta;           // 0x3C0
    Vec2 velocity;              // 0x3C4
    float verticalVelocity;     // 0x3CC
    float angularVelocity;      // 0x3D0
    Vec2 boundsMin;             // 0x3D4
    Vec2 boundsMax;             // 0x3DC
    Vec2 boundsSize;            // 0x3E4
    int havePreviousStep;       // 0x3EC

    // Contact candidates for this pass. The course and car tests share hitTime.
    int carHit;                 // 0x3F0
    int vertexHit;              // 0x3F4
    int edgeHit;                // 0x3F8
    float hitTime;              // 0x3FC
    int specialHit;             // 0x400  runway flags & 2
    float specialFraction;      // 0x404
    int edgeIndex;              // 0x408
    int otherIndex;             // 0x40C
    int otherVertexIndex;       // 0x410  also the start of the partner edge
    Vec2 localContact;          // 0x414
    int courseVertexIndex;      // 0x41C  our vertex against a course segment
    Vec2 courseTangent;         // 0x420
    RunwayVertex *segment;      // 0x428
    int courseEdgeIndex;        // 0x42C  our edge against a course point

    int active;                 // 0x430
    int frontContact;           // 0x434
    int rearContact;            // 0x438
    int courseContact;          // 0x43C
    int carContact;             // 0x440
    int crossedSpecial;         // 0x444
    float impact;               // 0x448
    int carIndex;               // 0x44C
    Car *car;                   // 0x450

    // State exchanged with the race simulation. Only the last component of
    // each angular triple is updated by the planar solver.
    float savedPosition[3];     // 0x454
    float savedVelocity[3];     // 0x460
    float savedAngles[3];       // 0x46C
    float savedRates[3];        // 0x478
    int courseArea;             // 0x484
    Course *course;             // 0x488
    float frontExtent;          // 0x48C
    float rearExtent;           // 0x490
    float halfWidth;            // 0x494
    float mass;                 // 0x498
    float inertia;              // 0x49C  scaled during setup
    float frontChamfer;         // 0x4A0
    float rearChamfer;          // 0x4A4
    Body *bodies;               // 0x4A8  borrowed from the enclosing group
    float combinedRadius[6];    // 0x4AC
    float combinedRadiusSq[6];  // 0x4C4
    float stepDuration;         // 0x4DC
    int peakTicks;              // 0x4E0
    float peakImpact;           // 0x4E4
    int eventTicks;             // 0x4E8
    float eventThreshold;       // 0x4EC
    void maskFlags(int i, int mask) { vertices[i].flags &= mask; }
};

typedef char RunwayVertexSizeCheck[sizeof(RunwayVertex) == 0x10 ? 1 : -1];
typedef char BodySizeCheck[sizeof(Body) == 0x4F0 ? 1 : -1];
typedef char VertexSizeCheck[sizeof(Vertex) == 0x44 ? 1 : -1];

struct Group {
    Conductor *conductor;       // 0x00
    int count;                  // 0x04
    Course *course;             // 0x08
    Body bodies[6];             // 0x0C
};

} // namespace CarCollision
#endif
