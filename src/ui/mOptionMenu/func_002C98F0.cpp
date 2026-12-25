/* compiler: ee-gcc2.96-no-strict-aliasing */
struct V { float x, y, z; };
struct Range { int cur, min, max; bool repeat, outside; };
struct M {
    char pad0[0xC4]; void *c4; char padc8[0x10]; Range range; char padEC[0x10]; int fc; char pad100[8];
    float f108; float f10c; V v110; float f11c;
};
extern "C" void func_0025BAA0(void *, float *, float *, float *, float *);
extern "C" int func_002C8180(void *) throw();
extern "C" int func_002C9740(void *, int) throw();
extern "C" int func_002C97E8(void *, int) throw();
extern "C" void func_0057CE40(Range *, int);
extern "C" bool func_0057CF10(Range *, int);
extern "C" bool func_002C98F0(M *self, int arg1) {
    if (self->c4 != 0 && self->fc != 0) {
        Range *r = &self->range;
        int old = r->cur;
        bool moved = func_0057CF10(r, arg1);
        if (moved) {
            int v;
            if (arg1 > 0)
                v = func_002C9740(self, r->cur);
            else
                v = func_002C97E8(self, r->cur);
            if (v >= 0) {
                func_0057CE40(r, v);
            } else {
                func_0057CE40(r, old);
                moved = false;
            }
        }
        void *o = (void *)func_002C8180(self);
        if (o != 0) {
            float a[4], b[4];
            func_0025BAA0(o, &a[0], &a[1], &a[2], &a[3]);
            if (a[1] < self->f108) {
                func_0025BAA0(self->c4, &b[0], &b[1], &b[2], &b[3]);
                V *p = &self->v110;
                p->z = b[1];
                p->y = p->x = 0.0f;
                self->f11c = b[1] + (self->f108 - a[1]);
            } else if (self->f10c < a[1] + a[3]) {
                func_0025BAA0(self->c4, &b[0], &b[1], &b[2], &b[3]);
                V *p = &self->v110;
                p->z = b[1];
                p->y = p->x = 0.0f;
                self->f11c = b[1] - ((a[1] + a[3]) - self->f10c);
            }
        }
        return moved;
    }
    return func_0057CF10(&self->range, arg1);
}
