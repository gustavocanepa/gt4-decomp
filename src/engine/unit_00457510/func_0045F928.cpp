/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Vec2 { float x, y; };

struct Edge {
    Vec2 a, b, normal;
    float offset;
    char pad1c[0x10];
};

// Partial collision layout shared with 0045E028 and 0045FAD0.
// Each body borrows the array containing its collision partners.
struct Body {
    char pad0[0x228];
    Edge edges[8];
    char pad388[8];
    Vec2 position;
    char pad398[0x408 - 0x398];
    int edgeIndex, otherIndex, otherEdgeIndex;
    char pad414[0x4a8 - 0x414];
    Body *bodies;
    char pad4ac[0x4f0 - 0x4ac];
};

static inline void rotate(Vec2 &out, const float *m, const Vec2 &v)
{
    out.x = m[0] * v.x + m[1] * v.y;
    out.y = m[2] * v.x + m[3] * v.y;
}

extern "C" void func_0045F928(Body *self, const float *rotation, const float *otherRotation)
{
    Vec2 delta, normal, point, push;
    Body *other = &self->bodies[self->otherIndex];
    int index = self->edgeIndex;

    // Express the other endpoint relative to our origin, in world axes.
    rotate(point, otherRotation, other->edges[self->otherEdgeIndex].a);
    delta.x = (other->position.x - self->position.x) + point.x;
    delta.y = (other->position.y - self->position.y) + point.y;

    rotate(normal, rotation, self->edges[index].normal);
    float depth = normal.x * delta.x + normal.y * delta.y + self->edges[index].offset;
    if (depth <= 0.0f)
        return;

    // Split the separation equally between the two bodies.
    push.x = -depth * normal.x * 0.5f;
    push.y = -depth * normal.y * 0.5f;
    other->position.x += push.x;
    other->position.y += push.y;
    self->position.x -= push.x;
    self->position.y -= push.y;
}
