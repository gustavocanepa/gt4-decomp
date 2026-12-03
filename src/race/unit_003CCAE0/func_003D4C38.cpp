/* compiler: ee-gcc2.96-no-strict-aliasing */
/* func_003D4C38: sets up the four wheel emitters of a car's emitter set (inferred from the code; what the
 * emitters draw in game terms is unknown).
 *  - The set is marked two-sided when mode is non-zero.
 *  - The car's wheel layout (func_00359538) maps the four slots to wheels: normal {0,1,2,3},
 *    layout 1 {0,0,1,1}, layout 2 {0,0,1,2}, layout 3 {0,1,2,2}; slots 0/2 are the left side,
 *    1/3 the right side.
 *  - At most two slots stay enabled: slots on `focusSide` are dropped first (last slot first), then
 *    any others.
 *  - Each slot spans from its partner wheel (itself on `focusSide`, else the next slot) to, when
 *    mode < 2, its own wheel: both ends sit on the wheel's outer edge, half the wheel width plus 1
 *    out from its x position (per-wheel getters func_00344AA8 x, func_00344C08 y, func_00344CE8
 *    width). With mode >= 2 both ends are the partner's. Each emitter is then initialised by
 *    func_003D36D0.
 * Writing the partner's position through a pointer is what the compiler needed: it decides the
 * register order of the side tests and the loop preheader's schedule. */

struct V2 { float x, y; };
struct WheelRef { int wheel; int side; };
struct Anchor { WheelRef ref; V2 pos; };
struct Emitter {
    char header[0xC];
    Anchor from;
    Anchor to;
    char rest[0x48];
};
struct EmitterSet {
    Emitter emitters[4];
    char pad[0x31C - 4 * sizeof(Emitter)];
    int twoSided;
};

extern "C" unsigned char *func_00359538(int car);
extern "C" float func_00344AA8(int car, int wheel, float);
extern "C" float func_00344C08(int car, int wheel, float);
extern "C" float func_00344CE8(int car, int wheel);
extern "C" void func_003D36D0(Emitter *, int, int, int, int, int, int);

/* x moved out to the wheel's outer edge: left for even sides, right for odd ones. */
static inline float outerEdge(float x, int side, float halfWidth)
{
    if ((side & 1) == 0)
        return x - halfWidth;
    return x + halfWidth;
}

static inline void moveToOuterEdge(V2 *pos, int side, float halfWidth)
{
    pos->x = outerEdge(pos->x, side, halfWidth);
}

static inline void setAnchor(WheelRef *ref, V2 *pos, int wheel, int side, float x, float y)
{
    ref->wheel = wheel;
    ref->side = side;
    pos->x = x;
    pos->y = y;
}

extern "C" void func_003D4C38(EmitterSet *set, int focusSide, int arg2, int arg3, int arg4, int car, int mode)
{
    if (mode != 0)
        set->twoSided = 1;
    else
        set->twoSided = 0;
    unsigned char *layout = func_00359538(car);
    int wheel[4] = {0, 1, 2, 3};
    int side[4] = {0, 1, 0, 1};
    int enabled[4] = {1, 1, 1, 1};
    switch (*layout) {
    case 2:
        wheel[0] = 0; wheel[1] = 0; wheel[2] = 1; wheel[3] = 2;
        break;
    case 3:
        wheel[0] = 0; wheel[1] = 1; wheel[2] = 2; wheel[3] = 2;
        break;
    case 1:
        wheel[0] = 0; wheel[1] = 0; wheel[2] = 1; wheel[3] = 1;
        break;
    }

    int count = 0;
    int i;
    for (i = 0; i < 4; i++)
        if (enabled[i])
            count++;
    for (i = 3; i >= 0 && count >= 3; i--) {
        if (side[i] == focusSide && enabled[i]) {
            count--;
            enabled[i] = 0;
        }
    }
    for (i = 3; i >= 0 && count >= 3; i--) {
        if (enabled[i]) {
            enabled[i] = 0;
            count--;
        }
    }

    int ownEnd = mode < 2;
    for (i = 0; i < 4; i++) {
        int partner;
        if (side[i] != focusSide)
            partner = (i + 1) % 4;
        else
            partner = i;
        V2 partnerPos, ownPos;
        V2 *start = &partnerPos;
        start->x = func_00344AA8(car, wheel[partner], 0.0f);
        ownPos.x = func_00344AA8(car, wheel[i], 0.0f);
        partnerPos.y = func_00344C08(car, wheel[partner], 0.0f);
        ownPos.y = func_00344C08(car, wheel[i], 0.0f);
        float partnerHalf = func_00344CE8(car, wheel[partner]) * 0.5f + 1.0f;
        float ownHalf = func_00344CE8(car, wheel[i]) * 0.5f + 1.0f;
        moveToOuterEdge(start, side[partner], partnerHalf);
        ownPos.x = outerEdge(ownPos.x, side[i], ownHalf);

        Emitter *emitter = &set->emitters[i];
        setAnchor(&emitter->from.ref, &emitter->from.pos, wheel[partner], side[partner], partnerPos.x, partnerPos.y);
        if (!ownEnd)
            setAnchor(&emitter->to.ref, &emitter->to.pos, wheel[partner], side[partner], partnerPos.x, partnerPos.y);
        else
            setAnchor(&emitter->to.ref, &emitter->to.pos, wheel[i], side[i], ownPos.x, ownPos.y);
        func_003D36D0(&set->emitters[i], i, focusSide, enabled[i], arg2, arg3, arg4);
    }
}
