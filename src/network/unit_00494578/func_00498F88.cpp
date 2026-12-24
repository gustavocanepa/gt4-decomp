/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Advances the keyframe animation tracks of an object by dt. o->t is a table of tracks; every track whose
 * key matches (or every track when key < 0) that is not stopped has its time moved forward or backward
 * across its keys (abs(len) is a key's duration). mode 0 loops, mode 1 ping-pongs (dir is the step) and
 * mode 2 plays once, holding at the ends. Crossing a key with a negative length stops the track
 * (stop++, time 0). The track's time, ratio (1 - time / current key length) and changed flag are updated. */
struct Key { float len; float val; };

static inline float absf(float a) { float r; __asm__("abs.s %0, %1" : "=f"(r) : "f"(a)); return r; }

static inline float maxf(float a, float b) { float r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }

struct Item {
    unsigned short key;
    unsigned short mode;
    char pad4[2];
    unsigned short count;
    char pad8[4];
    Key *keys;
    unsigned short cur;
    unsigned short next;
    float time;
    float ratio;
    short stop;
    signed char dir;
    unsigned char flag;

    void update(float dt);
};

struct Table {
    unsigned short count;
    char pad[2];
    unsigned int entries;   /* file offset, relocated to an address by func_00499418 */

    Item *item(int i) const { return (Item *)(i * sizeof(Item) + entries); }

    void update(int key, float dt);
};
struct Obj { char pad[0x24]; Table *t; };

inline void Item::update(float dt)
{
    float prev, t;
    unsigned short step;
    if (stop > 0) return;
    prev = time;
    t = prev + dt;
    step = 1;
    while (absf(keys[cur].len) <= t) {
        t -= absf(keys[cur].len);
        cur = next;
        switch (mode) {
        case 0:
            if (cur == count - 1) next = 0;
            else next = cur + step;
            break;
        case 1:
            if (cur == 0) dir = 1;
            else if (cur == count - 1) dir = -1;
            next = cur + dir;
            break;
        case 2:
            if (cur == count - 1) goto done;
            next = cur + step;
            break;
        }
        if (keys[cur].len < 0.0f) stop++;
        if (stop > 0) { t = 0.0f; goto done; }
    }
    step = -1;
    while (t < 0.0f) {
        if (keys[cur].len < 0.0f && prev > 0.0f) stop++;
        if (stop > 0) { t = 0.0f; goto done; }
        next = cur;
        switch (mode) {
        case 0:
            if (next == 0) cur = count + step;
            else cur = next + step;
            break;
        case 1:
            if (next == 0) dir = -1;
            else if (cur == count - 1) dir = 1;
            cur -= dir;
            break;
        case 2:
            if (next == 0) { next = 1; goto done; }
            cur = next + step;
            break;
        }
        t += absf(keys[cur].len);
        prev = t;
    }
done:
    time = t;
    t = maxf(t, 0.0f);
    ratio = 1.0f - t / absf(keys[cur].len);
    flag = 1;
}

inline void Table::update(int key, float dt)
{
    if (entries == 0) return;
    for (int i = 0; i < count; i++) {
        if (key >= 0 && item(i)->key != key) continue;
        item(i)->update(dt);
    }
}

extern "C" void func_00498F88(Obj *o, int key, float dt)
{
    if (o->t) o->t->update(key, dt);
}
