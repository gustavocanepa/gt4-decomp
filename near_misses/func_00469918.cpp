/* NOT MATCHING: 11 of 115 instructions differ. Not part of the build. */
struct Sub {
    char pad[0x44];
    float level;
    char pad48[9];
    signed char slot;
};
struct Obj { char pad[0x14]; Sub sub; };
struct Other { char pad[0x544]; unsigned char sel; };
extern "C" {
void func_00469868(Obj *, Other *);
void func_00469888(Obj *, Other *, float, float, float, float);
}

extern "C" void func_00469918(Obj *o, Other *other, float x, float y, float dist, float speed)
{
    Sub *sub = &o->sub;
    int cur = -1;
    func_00469888(o, other, x, y, dist, speed);
    int sel = other->sel;
    float score = 0.0f;
    int slot = o->sub.slot;
    if (slot == sel) {
        if (dist > 6.0f) {
            func_00469868(o, other);
            slot = sub->slot;
        }
        if (slot == sel)
            goto shared;
    }
    if (speed > 0.0f && dist < 5.0f) {
        score = 2.0f;
        cur = sel;
    } else {
    shared:
        if (speed > 5.5555553f) {
            score = 1.0f;
        } else if (speed > 0.027777776f && dist / speed < 5.0f) {
            score = 0.5f;
        }
    }
    if (score == 0.0f) {
        if (dist < 0.5f)
            score = 0.05f;
        else if (dist < 4.0f)
            score = 0.1f;
    }
    if (sub->level < score) {
        if (cur != -1) {
            sub->slot = cur;
            score = 1.0f;
        }
        sub->level = score;
    }
}
