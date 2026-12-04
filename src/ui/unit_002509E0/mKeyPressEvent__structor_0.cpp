/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * mKeyPressEvent__structor_0: one analog stick of a pad port read as a d-pad (inferred).
 * Finds the stick's direction (diagonals too where the target wants them) and posts
 * mKeyReleaseEvent / mKeyPressEvent objects to the window when it changes, with a repeat
 * press while the direction is held. Returns whether any event was posted.
 */

struct PadInput {
    char pad[0xC];
    char sub[0x70];
    unsigned char count[4]; /* 0x7C: per port and stick */
};

struct Window;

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

extern int D_00619280[]; /* key of each stick direction */
extern char D_006997D8[];
extern char mKeyPressEvent__vtable[]; /* mKeyPressEvent vtable */
extern char mKeyReleaseEvent__vtable[]; /* mKeyReleaseEvent vtable */

/* The new event, as the handle constructor takes it. */
struct EventPtr {
    KeyEvent *p;
};

extern "C" void *func_00326750(unsigned int size, int align, const char *name);
extern "C" void mWindowEvent__structor_0(KeyEvent *event, Window *window, void *target);
extern "C" EventHandle *func_002A95E0(EventHandle *handle, const EventPtr &event);
extern "C" void func_002AA7B0(EventHandle *handle, int flags) throw();
extern "C" void func_002AB508(EventHandle *handle, int flags) throw();
extern "C" void func_00250CE0(PadInput *self, EventHandle *handle) throw();
extern "C" void func_00230EC0(Window *window, float *x, float *y);
extern "C" void *func_002319C0(Window *window);
extern "C" int func_00233E08(void *target);
extern "C" int func_00251098(PadInput *self, int port, int stick, int n);
extern "C" int func_002512D0(PadInput *self, int port, int stick);
extern "C" void func_002512E8(PadInput *self, int port, int stick, int dir);

struct NewKeyPress : EventPtr {
    NewKeyPress(Window *w, void *target, int key, int source, float x, float y, int repeat)
    {
        KeyEvent *e = (KeyEvent *)func_00326750(0x34, 4, D_006997D8);
        mWindowEvent__structor_0(e, w, target);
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
        KeyEvent *e = (KeyEvent *)func_00326750(0x30, 4, D_006997D8);
        mWindowEvent__structor_0(e, w, target);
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
    func_002A95E0(&h, NewKeyPress(w, target, key, source, x, y, repeat));
    func_00250CE0(self, &h);
}

static inline void postRelease(PadInput *self, EventHandle &h, Window *w, void *target, int key, int source,
                               float x, float y)
{
    func_002A95E0(&h, NewKeyRelease(w, target, key, source, x, y));
    func_00250CE0(self, &h);
}

extern "C" int mKeyPressEvent__structor_0(PadInput *self, int port, int stick, Window *w)
{
    float x, y;
    EventHandle h;
    int posted = 0;

    func_00230EC0(w, &x, &y);
    void *target = func_002319C0(w);
    int cur = func_00251098(self, port, stick, func_00233E08(target) ? 8 : 4);
    int prev = func_002512D0(self, port, stick);
    if (cur >= 0) {
        if (prev >= 0 && cur != prev) {
            postRelease(self, h, w, target, D_00619280[prev], port | 0x10, x, y);
            func_002AB508(&h, 2);
            self->sub[stick + port * 2 + 0x70] = 1;
            posted = 1;
        }
        unsigned char n = self->sub[stick + port * 2 + 0x70];
        if (n) {
            postPress(self, h, w, target, D_00619280[cur], port | 0x10, x, y, n >= 2);
            func_002AA7B0(&h, 2);
            posted = 1;
            func_002512E8(self, port, stick, cur);
        }
    } else if (!self->count[stick + port * 2] && prev >= 0) {
        postRelease(self, h, w, target, D_00619280[prev], port | 0x10, x, y);
        func_002AB508(&h, 2);
        posted = 1;
        func_002512E8(self, port, stick, cur);
    }
    return posted;
}
