/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * mKeyPressEvent__structor_1: one pad port's input step for a UI window (inferred).
 * Unless the window is busy, feeds the two analog axes (with a +-0.5 dead zone) and the d-pad
 * (diagonals scaled by 0.707) to the window's two stick ramps, then caps them. Then compares
 * the port's buttons with the previous frame and posts mKeyPressEvent / mKeyReleaseEvent
 * objects to the window for every button that changed: first the plain buttons of one key
 * table, then the d-pad directions (with a tap sending press + release, and a diagonal sent
 * as its own key on windows that want them), and when nothing changed, a repeat press for
 * the held direction. Returns whether any event was posted.
 */

struct PadEntryInt { short delta, index; int (*fn)(void *, int); };
struct PadEntryFloat { short delta, index; float (*fn)(void *, int, int); };

struct PadInput {
    int ref;
    char *vt;
    char pad[0xA4];
    int stickScale; /* 0xAC */
    int stickLimit; /* 0xB0 */
};

struct Window {
    char pad[0x6EC];
    char stickX[0xC]; /* 0x6EC: ramp object */
    char stickY[0xC]; /* 0x6F8 */
    char pad2[0x1D50 - 0x704];
    int busy; /* 0x1D50 */
};

struct KeyEvent {
    int ref;
    void *vt;
    char pad[0x18];
    int key;    /* 0x20 */
    int source; /* 0x24: port | 0x10 */
    float x, y; /* 0x28: pointer position */
    int repeat; /* 0x30: mKeyPressEvent only */
};

struct EventHandle { void *p; int pad[3]; };
struct KeyMap { int mask; int key; };

extern KeyMap D_006192A0[]; /* d-pad directions, then the four diagonals */
extern KeyMap D_006192E0[]; /* other buttons, ended by key 0xFFFFFF */
extern char D_006997D8[];
extern char mKeyPressEvent__vtable[];
extern char mKeyReleaseEvent__vtable[];

/* The new event, as the handle constructor takes it. */
struct EventPtr {
    KeyEvent *p;
};

extern "C" void *adhoc__allocateAligned(unsigned int size, int align, const char *name);
extern "C" void mWindowEvent__construct(KeyEvent *event, Window *window, void *target);
extern "C" EventHandle *mKeyEventHandle__initRetained(EventHandle *handle, const EventPtr &event);
extern "C" void mKeyPressEventHandle__destroy(EventHandle *handle, int flags) throw();
extern "C" void mKeyReleaseEventHandle__destroy(EventHandle *handle, int flags) throw();
extern "C" void func_00250CE0(PadInput *self, EventHandle *handle) throw();
extern "C" void func_00230EC0(Window *window, float *x, float *y);
extern "C" int mKeyPressEvent__structor_0(PadInput *self, int port, int unused, Window *window);
extern "C" int func_00250FC0(PadInput *self, int port);
extern "C" void *func_0022F1F0(Window *window, int port);
extern "C" void *func_0022F350(Window *window);
extern "C" int ui__testBit2At0xE8(void *target);
extern "C" int ui__readWordIndexedAt0x98Stride4(PadInput *self, int port);
extern "C" int func_00251860(PadInput *self, int port);
extern "C" void func_00251838(PadInput *self, int port);
extern "C" void func_00251890(PadInput *self, int port, int held);
extern "C" int func_002517E0(PadInput *self, int port);
extern "C" void func_00251EA0(PadInput *self, int key);
extern "C" void func_0057AF30(void *ramp, float value);
extern "C" void func_0057AFF0(void *ramp, float limit);

static inline int buttons(PadInput *o, int port)
{
    PadEntryInt *e = (PadEntryInt *)(o->vt + 0x1D8);
    return e->fn((char *)o + e->delta, port);
}

static inline float axis(PadInput *o, int port, int n)
{
    PadEntryFloat *e = (PadEntryFloat *)(o->vt + 0x1E0);
    return e->fn((char *)o + e->delta, port, n);
}

struct NewKeyPress : EventPtr {
    NewKeyPress(Window *w, void *target, int key, int source, float x, float y, int repeat)
    {
        KeyEvent *e = (KeyEvent *)adhoc__allocateAligned(0x34, 4, D_006997D8);
        mWindowEvent__construct(e, w, target);
        e->key = key;
        e->source = source;
        e->x = x;
        e->y = y;
        e->vt = mKeyPressEvent__vtable;
        e->repeat = repeat;
        p = e;
    }
};

struct NewKeyRelease : EventPtr {
    NewKeyRelease(Window *w, void *target, int key, int source, float x, float y)
    {
        KeyEvent *e = (KeyEvent *)adhoc__allocateAligned(0x30, 4, D_006997D8);
        mWindowEvent__construct(e, w, target);
        e->key = key;
        e->source = source;
        e->x = x;
        e->y = y;
        e->vt = mKeyReleaseEvent__vtable;
        p = e;
    }
};

static inline void postPress(PadInput *self, EventHandle &h, Window *w, void *target, int key, int source,
                             float x, float y, int repeat)
{
    mKeyEventHandle__initRetained(&h, NewKeyPress(w, target, key, source, x, y, repeat));
    func_00250CE0(self, &h);
}

static inline void postRelease(PadInput *self, EventHandle &h, Window *w, void *target, int key, int source,
                               float x, float y)
{
    mKeyEventHandle__initRetained(&h, NewKeyRelease(w, target, key, source, x, y));
    func_00250CE0(self, &h);
}

extern "C" int mKeyPressEvent__structor_1(PadInput *self, int port, Window *w, void *target)
{
    float x, y;
    EventHandle h;
    int posted;
    int now = buttons(self, port);

    if (!w->busy) {
        float scale = (float)self->stickScale;
        void *rampX = w->stickX;
        void *rampY = w->stickY;
        float ax = axis(self, port, 2);
        float ay = axis(self, port, 3);
        if (ax >= 0.0f ? ax < 0.5f : ax > -0.5f)
            ax = 0.0f;
        if (ay >= 0.0f ? ay < 0.5f : ay > -0.5f)
            ay = 0.0f;
        func_0057AF30(rampX, ax * scale);
        func_0057AF30(rampY, ay * scale);
        if ((now & 5) == 5) {
            float d = -scale * 0.707f;
            func_0057AF30(rampX, d);
            func_0057AF30(rampY, d);
        } else if ((now & 9) == 9) {
            func_0057AF30(rampX, scale * 0.707f);
            func_0057AF30(rampY, -scale * 0.707f);
        } else if ((now & 6) == 6) {
            func_0057AF30(rampX, -scale * 0.707f);
            func_0057AF30(rampY, scale * 0.707f);
        } else if ((now & 0xA) == 0xA) {
            float d = scale * 0.707f;
            func_0057AF30(rampX, d);
            func_0057AF30(rampY, d);
        } else if (now & 1)
            func_0057AF30(rampY, -scale);
        else if (now & 2)
            func_0057AF30(rampY, scale);
        else if (now & 4)
            func_0057AF30(rampX, -scale);
        else if (now & 8)
            func_0057AF30(rampX, scale);
        float limit = (float)self->stickLimit;
        func_0057AFF0(rampX, limit);
        func_0057AFF0(rampY, limit);
    }

    func_00230EC0(w, &x, &y);
    posted = mKeyPressEvent__structor_0(self, port, 0, w) != 0;
    int diff = func_00250FC0(self, port) ^ now;
    if (diff) {
        if (!func_0022F1F0(w, port))
            func_0022F350(w);
        int pressed = diff & now;
        int released = diff & ~now;
        for (int i = 0; D_006192E0[i].key != 0xFFFFFF; i++) {
            if (pressed & D_006192E0[i].mask) {
                postPress(self, h, w, target, D_006192E0[i].key, port | 0x10, x, y, 0);
                mKeyPressEventHandle__destroy(&h, 2);
                posted = 1;
                func_00251EA0(self, D_006192E0[i].key);
            }
            if (released & D_006192E0[i].mask) {
                postRelease(self, h, w, target, D_006192E0[i].key, port | 0x10, x, y);
                mKeyReleaseEventHandle__destroy(&h, 2);
                posted = 1;
            }
        }
        int held = ui__readWordIndexedAt0x98Stride4(self, port);
        if (ui__testBit2At0xE8(target)) {
            /* One direction at a time: a released direction that was a tap sends its press first. */
            for (int i = 0; i < 4; i++) {
                if (released & D_006192A0[i].mask) {
                    if (held == D_006192A0[i].mask && !func_00251860(self, port)) {
                        postPress(self, h, w, target, D_006192A0[i].key, port | 0x10, x, y, 0);
                        mKeyPressEventHandle__destroy(&h, 2);
                        posted = 1;
                        postRelease(self, h, w, target, D_006192A0[i].key, port | 0x10, x, y);
                        mKeyReleaseEventHandle__destroy(&h, 2);
                        break;
                    }
                    postRelease(self, h, w, target, D_006192A0[i].key, port | 0x10, x, y);
                    mKeyReleaseEventHandle__destroy(&h, 2);
                    posted = 1;
                    break;
                }
            }
            func_00251838(self, port);
            if (released)
                held = 0;
            if (pressed & 0xF) {
                held |= pressed & 0xF;
                for (int i = 4; i < 8; i++) {
                    if ((now & 0xF) == D_006192A0[i].mask) {
                        postPress(self, h, w, target, D_006192A0[i].key, port | 0x10, x, y, 0);
                        mKeyPressEventHandle__destroy(&h, 2);
                        posted = 1;
                        break;
                    }
                }
            }
            func_00251890(self, port, held);
        } else {
            for (int i = 0; i < 4; i++) {
                if (pressed & D_006192A0[i].mask) {
                    postPress(self, h, w, target, D_006192A0[i].key, port | 0x10, x, y, 0);
                    mKeyPressEventHandle__destroy(&h, 2);
                    posted = 1;
                }
                if (released & D_006192A0[i].mask) {
                    postRelease(self, h, w, target, D_006192A0[i].key, port | 0x10, x, y);
                    mKeyReleaseEventHandle__destroy(&h, 2);
                    posted = 1;
                }
            }
            func_00251838(self, port);
            if (released)
                held = 0;
            func_00251890(self, port, held | (pressed & 0xF));
        }
    } else if (func_002517E0(self, port)) {
        /* Nothing changed: repeat the held direction (diagonals too where the target wants them). */
        int n = ui__testBit2At0xE8(target) ? 8 : 4;
        for (int i = 0; i < n; i++) {
            if ((now & 0xF) == D_006192A0[i].mask) {
                postPress(self, h, w, target, D_006192A0[i].key, port | 0x10, x, y, 1);
                mKeyPressEventHandle__destroy(&h, 2);
                posted = 1;
                break;
            }
        }
    }
    return posted;
}
