typedef short s16;

typedef struct {
    s16 unk0;
    s16 lo;
    s16 hi;
    s16 scale;
    int pad[2];
} Point;

typedef struct {
    int unk0;
    int index;
    int unk8;
    s16 x;
    s16 y;
    int pad[2];
} Entry;

typedef struct {
    Entry entries[2];
    Point *points;
    char pad[0x18];
    s16 scaleX;
    s16 scaleY;
} Self;

extern s16 D_0064D3F8[];

#define LIMIT(v, r)     {         int neg = 0;         if (v < 0) {             neg = 1;             v = -v;         }         if (r < 0) {             r = -r;         }         if (r + 0x1000 < v) {             v = r + 0x1000;         } else if (v < r - 0x1000) {             v = r - 0x1000;         }         if (neg) {             v = -v;         }     }

void func_00558E28(Self *self, int side, int pos, int limit) {
    Entry *e = &self->entries[side];
    int other = self->entries[1 - side].index;
    Point *p = &self->points[e->index];
    int t = 0x4000;
    int x, y;

    if (other >= 0) {
        Point *q = &self->points[other];
        if (pos < p->lo) {
            t = ((pos - q->hi) << 14) / (p->lo - q->hi);
        } else if (p->hi < pos) {
            t = ((q->lo - pos) << 14) / (q->lo - p->hi);
        }
    }
    if (t < 0) {
        t = 0;
    }
    t = (D_0064D3F8[((unsigned int)t >> 4) & 0xFFF] * 0x3FFF) >> 12;
    t = (t * p->scale) >> 14;
    x = (self->scaleX * t) >> 14;
    y = (self->scaleY * t) >> 14;
    if (limit) {
        int ox = e->x;
        int oy = e->y;
        LIMIT(x, ox);
        LIMIT(y, oy);
    }
    e->x = x;
    e->y = y;
}
