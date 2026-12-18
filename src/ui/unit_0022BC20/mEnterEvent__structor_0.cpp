/* compiler: ee-gcc2.96-no-strict-aliasing */

struct VEntry {
    short delta;
    short index;
    void *fn;
};

struct VObject {
    int ref;
    VEntry *vt;
};

struct Rect {
    float x, y, w, h;
    Rect &operator=(const Rect &o)
    {
        if (this != &o) {
            x = o.x;
            y = o.y;
            w = o.w;
            h = o.h;
        }
        return *this;
    }
};

struct Transform {
    float m[9];
    void set(float a, float d, float g, float b, float e, float h, float c, float f, float i)
    {
        m[0] = a; m[3] = d; m[6] = g;
        m[1] = b; m[4] = e; m[7] = h;
        m[2] = c; m[5] = f; m[8] = i;
    }
    float alpha;
    char pad[0x10];
};

struct Easer {
    float a, b, cur;
};

struct Face : VObject {};
struct Holder;
extern "C" int ui__readWordAt0x10_0024D1B0(Holder *h);
struct Holder : VObject {};
struct HolderRef {
    Holder *p;
    Holder *get() { return p; }
};
struct Window { char pad[0xA0]; float rate; };

struct FaceList {
    int pad;
    Face **begin;
    Face **end;
};

struct Event {
    int ref;
    void *vt;
    char pad[0x18];
};

struct EventHandle { void *p; int pad[3]; };

struct EventPtr {
    Event *p;
};

struct Screen {
    char pad0[0x10];
    Window *window;
    char pad14[0x10];
    FaceList faces;
    char pad30[0x6D8 - 0x30];
    HolderRef holder;
    int f6DC;
    int f6E0;
    char pad6E4[8];
    Easer ex, ey, ez;
    char pad710[0x10];
    Rect rect;
    Transform stack[1];
    char pad768[0x1D00 - 0x768];
    int depth;
    int pad1D04;
    int f1D08;
    Face *f1D0C;
    Face *f1D10;
    char pad1D14[0x18];
    float tx, ty, tz;
    int px, py;
    int f1D40;
    int f1D44;
    int f1D48;
    int pad1D4C;
    int f1D50;
    int frame;
};

extern char D_006984C0[];
extern char mLeaveEvent__vtable[];
extern char mEnterEvent__vtable[];

extern "C" void *adhoc__allocateAligned(unsigned int size, int align, const char *name);
extern "C" Event *mEvent__structor_0(Event *e, Screen *s, void *target);
extern "C" EventHandle *mCrossingEventHandle__initRetained(EventHandle *h, const EventPtr &e);
extern "C" void mLeaveEventHandle__destroy(EventHandle *h, int flags) throw();
extern "C" void mEnterEventHandle__destroy(EventHandle *h, int flags) throw();
extern "C" void mTransformHandle__destroy(EventHandle *h, int flags) throw();
extern "C" void func_00250CE0(Window *w, EventHandle *h) throw();
extern "C" Rect *ui__add0x710ToInput_002314A8(Screen *s);
extern "C" void func_0022F3A8(Screen *s, int n);
extern "C" void func_00231508(Screen *s, Face *f);
extern "C" void func_00231798(Screen *s, Face *f);
extern "C" void ui__setBit14At0x98(Face *f, int n);
extern "C" void func_00266830(Face *f, int n);
extern "C" void func_00266900(Face *f, int n);
extern "C" void func_00231A50(Screen *s, Rect *r);
extern "C" void func_00231C48(Screen *s);
extern "C" void *func_0022F350(Screen *s);
extern "C" void *func_0022F2A0(Screen *s);
extern "C" void func_0022F2F8(Screen *s, void *t);
extern "C" void func_00232210(Screen *s);
extern "C" void *func_0022F0F8(Screen *s);
extern "C" void func_00230B68(Screen *s, void *t);
extern "C" void func_00230CF8(Screen *s);
extern "C" void func_0057B0F8(Easer *e, float to, float rate);
extern "C" void func_002A3A18(Face *f, int *x, int *y);
extern "C" void func_002A3A30(Face *f, int x, int y);
extern "C" int ui__maskWordAt0x98With0xF(void *t);
extern "C" void func_002665A0(Face *f, int n);
extern "C" void func_00267808(EventHandle *h, Face *f);
extern "C" void mWidget__getWindowSize(Face *f, float *w, float *h);
extern "C" void func_0024C060(void *m);
extern "C" void func_0024BEF8(void *m, float z);
extern "C" void func_0024BEB0(void *m, float x, float y);
extern "C" void func_00267930(Face *f, EventHandle *h);
extern "C" void func_0025BA68(Face *f, float x, float y);

struct NewLeave : EventPtr {
    NewLeave(Screen *s, void *target)
    {
        Event *e = (Event *)adhoc__allocateAligned(0x20, 4, D_006984C0);
        mEvent__structor_0(e, s, target);
        e->vt = mLeaveEvent__vtable;
        p = e;
    }
};

struct NewEnter : EventPtr {
    NewEnter(Screen *s, void *target)
    {
        Event *e = (Event *)adhoc__allocateAligned(0x20, 4, D_006984C0);
        mEvent__structor_0(e, s, target);
        e->vt = mEnterEvent__vtable;
        p = e;
    }
};

static inline void drawFace(Screen *self, Face *f)
{
    VEntry *v = &f->vt[0x2E8 / 8];
    ((void (*)(void *, Screen *))v->fn)((char *)f + v->delta, self);
}

static inline void setCur(Easer *e, float v) { e->cur = v; }
static inline float cur(Easer *e) { return e->cur; }

extern "C" void mEnterEvent__structor_0(Screen *self)
{
    EventHandle h;
    int px, py;
    float w, ht;

    self->depth = 0;
    self->frame++;
    self->rect = *ui__add0x710ToInput_002314A8(self);
    self->stack[self->depth].set(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    self->stack[self->depth].alpha = 1.0f;

    if (self->holder.get() && ui__readWordAt0x10_0024D1B0(self->holder.get())) {
        Holder *o = self->holder.p;
        VEntry *v = &o->vt[0x1C0 / 8];
        ((void (*)(void *, Screen *, FaceList *))v->fn)((char *)o + v->delta, self, &self->faces);
    }

    FaceList *l = &self->faces;
    Face **it = l->begin;
    Face **end = l->end;
    for (; it != end; it++) {
        if (self->f1D48 && !self->f1D40)
            func_0022F3A8(self, 0);
        func_00231508(self, *it);
        drawFace(self, *it);
        func_00231798(self, *it);
    }

    if (self->f1D10) {
        ui__setBit14At0x98(self->f1D10, 1);
        func_00266830(self->f1D10, 0);
        func_00231A50(self, ui__add0x710ToInput_002314A8(self));
        func_00231508(self, self->f1D10);
        drawFace(self, self->f1D10);
        func_00231798(self, self->f1D10);
        func_00231C48(self);
        func_00266900(self->f1D10, 0);
        ui__setBit14At0x98(self->f1D10, 0);
    }

    if (self->f6DC) {
        void *hit = func_0022F350(self);
        if (hit != func_0022F2A0(self)) {
            if (func_0022F2A0(self)) {
                Window *win = self->window;
                void *t = func_0022F2A0(self);
                mCrossingEventHandle__initRetained(&h, NewLeave(self, t));
                func_00250CE0(win, &h);
                mLeaveEventHandle__destroy(&h, 2);
            }
            func_0022F2F8(self, func_0022F350(self));
            if (func_0022F2A0(self)) {
                Window *win = self->window;
                void *t = func_0022F2A0(self);
                mCrossingEventHandle__initRetained(&h, NewEnter(self, t));
                func_00250CE0(win, &h);
                mEnterEventHandle__destroy(&h, 2);
            }
        }
    }

    func_00232210(self);
    if (func_0022F0F8(self)) {
        func_00230B68(self, func_0022F0F8(self));
        if (self->f1D50)
            func_00230CF8(self);
    }

    if (self->f1D08 && self->f1D48) {
        if (!self->f6E0 && self->f1D50) {
            if (self->f1D40) {
                Easer *e = &self->ey;
                float tx = self->tx;
                float dx = tx - cur(&self->ex);
                float rate = self->window->rate * 0x1.333332p-3f;
                float ry = self->ty - cur(&self->ey);
                if (!(dx >= 0.0f))
                    dx = -dx;
                float dy = ry;
                if (!(dy >= 0.0f))
                    dy = -dy;
                if (dx < 1.0f)
                    setCur(&self->ex, tx);
                else
                    func_0057B0F8(&self->ex, tx, rate);
                if (dy < 1.0f)
                    e->cur = self->ty;
                else
                    func_0057B0F8(e, self->ty, rate);
                e = &self->ez;
                if (dx < 1.0f && dy < 1.0f) {
                    float tz = self->tz;
                    float dz = tz - e->cur;
                    if (!(dz >= 0.0f))
                        dz = -dz;
                    if (dz < 1.0f)
                        e->cur = tz;
                    else
                        func_0057B0F8(e, tz, rate);
                    if (dz < 1.0f)
                        self->f1D40 = 0;
                    self->f1D44 = 1;
                }
            }
            if (self->f1D44) {
                func_002A3A18(self->f1D0C, &px, &py);
                int ddx = self->px - px;
                int ddy = self->py - py;
                if (ddx != 0 || ddy != 0) {
                    if (ddx < 0)
                        px--;
                    else if (ddx > 0)
                        px++;
                    if (ddy < 0)
                        py--;
                    else if (ddy > 0)
                        py++;
                    func_002A3A30(self->f1D0C, px, py);
                } else {
                    self->f1D44 = 0;
                }
            }
        }
        if (func_0022F350(self))
            func_002665A0(self->f1D0C, ui__maskWordAt0x98With0xF(func_0022F350(self)));
        else
            func_002665A0(self->f1D0C, 0);
        func_00267808(&h, self->f1D0C);
        mWidget__getWindowSize(self->f1D0C, &w, &ht);
        w *= 0.5f;
        ht *= 0.5f;
        func_0024C060(h.p);
        func_0024BEF8(h.p, cur(&self->ez));
        func_0024BEB0(h.p, -w, 0.0f);
        func_00267930(self->f1D0C, &h);
        func_0025BA68(self->f1D0C, cur(&self->ex), cur(&self->ey));
        func_00231508(self, self->f1D0C);
        drawFace(self, self->f1D0C);
        func_00231798(self, self->f1D0C);
        mTransformHandle__destroy(&h, 2);
    }

    if (self->holder.get() && ui__readWordAt0x10_0024D1B0(self->holder.get())) {
        Holder *o = self->holder.p;
        VEntry *v = &o->vt[0x1C8 / 8];
        ((void (*)(void *, Screen *))v->fn)((char *)o + v->delta, self);
    }
}
