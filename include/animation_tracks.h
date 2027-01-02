#ifndef GT4_ANIMATION_TRACKS_H
#define GT4_ANIMATION_TRACKS_H

/* Keyframe animation tracks of a loaded asset (the object func_00498B28 relocates, which keeps its
 * track table at +0x24). Shared by func_00498F18, func_00498F88, func_004992F8 and func_00499370.
 * Names are inferred from those functions. */
struct Key { float len; float val; };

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
    short stop;             /* above 0: the track is stopped */
    signed char dir;
    unsigned char flag;     /* the track changed since func_00498E48 last used it */

    void update(float dt);
};

struct Table {
    unsigned short count;
    char pad[2];
    unsigned int entries;   /* file offset, relocated to an address by func_00499418 */

    Item *item(int i) const { return (Item *)(i * sizeof(Item) + entries); }

    void refresh();
    void update(int key, float dt);
    void resume(int key);
    void restart(int key);
};

struct Obj { char pad[0x24]; Table *t; };

typedef char ItemSizeCheck[sizeof(Item) == 0x20 ? 1 : -1];
typedef char TableSizeCheck[sizeof(Table) == 8 ? 1 : -1];

#endif
