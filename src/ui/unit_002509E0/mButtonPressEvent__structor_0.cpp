/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * mButtonPressEvent__structor_0 (mButtonPressEvent__structor_0): one port's keyboard and mouse input step for a UI window
 * (inferred). Moves the window's pointer to the mouse position, then posts an mKeyPressEvent
 * for every key the keyboard reports pressed (a repeat when it is the last key pressed) and an
 * mKeyReleaseEvent for every key released. When the mouse is attached, compares its buttons
 * with the previous frame and posts mButtonPressEvent / mButtonReleaseEvent objects to the
 * window's focus for every button that changed, then keeps the mouse state.
 * Returns whether any event was posted.
 */

struct PadEntry { short delta, index; void *(*fn)(void *); };

struct MouseState {
    int attached;
    unsigned short buttons; /* 0x4 */
    short pad;
    int x, y; /* 0x8 */
};

struct KeyboardState {
    int pressedCount;
    int pressed[16];  /* 0x4 */
    int releasedCount; /* 0x44 */
    int released[16];  /* 0x48 */
    int source;        /* 0x88 */
};

struct PadInput {
    int ref;
    char *vt;
    char pad[0x44];
    MouseState mouse[2]; /* 0x4C */
    char pad2[0xB4 - 0x6C];
    int lastKey; /* 0xB4 */
};

struct Window;

struct KeyEvent {
    int ref;
    void *vt;
    char pad[0x18];
    int key;    /* 0x20 */
    int source; /* 0x24 */
    float x, y; /* 0x28: pointer position */
    int repeat; /* 0x30: mKeyPressEvent only */
};

struct ButtonEvent {
    int ref;
    void *vt;
    char pad[0x18];
    short button; /* 0x20 */
    int source;   /* 0x24 */
    float x, y;   /* 0x28 */
};

struct EventHandle { void *p; int pad[3]; };

extern char D_006997D8[];
extern char mKeyPressEvent__vtable[];
extern char mKeyReleaseEvent__vtable[];
extern char mButtonPressEvent__vtable[];
extern char mButtonReleaseEvent__vtable[];

struct KeyPtr { KeyEvent *p; };
struct ButtonPtr { ButtonEvent *p; };

extern "C" void *adhoc__allocateAligned(unsigned int size, int align, const char *name);
extern "C" void mWindowEvent__construct(void *event, Window *window, void *target);
extern "C" EventHandle *mKeyEventHandle__initRetained(EventHandle *handle, const KeyPtr &event);
extern "C" EventHandle *mButtonEventHandle__initRetained(EventHandle *handle, const ButtonPtr &event);
extern "C" void mKeyPressEventHandle__destroy(EventHandle *handle, int flags) throw();
extern "C" void mKeyReleaseEventHandle__destroy(EventHandle *handle, int flags) throw();
extern "C" void mButtonPressEventHandle__destroy(EventHandle *handle, int flags) throw();
extern "C" void mButtonReleaseEventHandle__destroy(EventHandle *handle, int flags) throw();
extern "C" void func_00250CE0(PadInput *self, EventHandle *handle) throw();
extern "C" void func_00230EC0(Window *window, float *x, float *y);
extern "C" void func_00231020(Window *window, float x, float y);
extern "C" void *func_0022F1F0(Window *window);
extern "C" void *func_0022F350(Window *window);

static inline MouseState *mouse(PadInput *o)
{
    PadEntry *e = (PadEntry *)(o->vt + 0x1E8);
    return (MouseState *)e->fn((char *)o + e->delta);
}

static inline KeyboardState *keyboard(PadInput *o)
{
    PadEntry *e = (PadEntry *)(o->vt + 0x1F0);
    return (KeyboardState *)e->fn((char *)o + e->delta);
}

struct NewKeyPress : KeyPtr {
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

struct NewKeyRelease : KeyPtr {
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

struct NewButtonPress : ButtonPtr {
    NewButtonPress(Window *w, void *target, int button, int source, float x, float y)
    {
        ButtonEvent *e = (ButtonEvent *)adhoc__allocateAligned(0x30, 4, D_006997D8);
        mWindowEvent__construct(e, w, target);
        e->button = button;
        e->source = source;
        e->x = x;
        e->y = y;
        e->vt = mButtonPressEvent__vtable;
        p = e;
    }
};

struct NewButtonRelease : ButtonPtr {
    NewButtonRelease(Window *w, void *target, int button, int source, float x, float y)
    {
        ButtonEvent *e = (ButtonEvent *)adhoc__allocateAligned(0x30, 4, D_006997D8);
        mWindowEvent__construct(e, w, target);
        e->button = button;
        e->source = source;
        e->x = x;
        e->y = y;
        e->vt = mButtonReleaseEvent__vtable;
        p = e;
    }
};

static inline void postButtonPress(PadInput *self, EventHandle &h, Window *w, void *target, int button,
                                   int source, float x, float y)
{
    mButtonEventHandle__initRetained(&h, NewButtonPress(w, target, button, source, x, y));
    func_00250CE0(self, &h);
    mButtonPressEventHandle__destroy(&h, 2);
}

static inline void postButtonRelease(PadInput *self, EventHandle &h, Window *w, void *target, int button,
                                     int source, float x, float y)
{
    mButtonEventHandle__initRetained(&h, NewButtonRelease(w, target, button, source, x, y));
    func_00250CE0(self, &h);
    mButtonReleaseEventHandle__destroy(&h, 2);
}

extern "C" int mButtonPressEvent__structor_0(PadInput *self, int port, Window *w, void *target)
{
    float x, y;
    EventHandle h;
    int posted = 0;
    int key;

    MouseState *m = mouse(self);
    if (m->attached)
        func_00231020(w, (float)m->x, (float)m->y);
    func_00230EC0(w, &x, &y);

    KeyboardState *k = keyboard(self);
    int source = k->source;
    if (k->pressedCount > 0) {
        for (int i = 0; i < k->pressedCount; i++) {
            key = k->pressed[i];
            mKeyEventHandle__initRetained(&h, NewKeyPress(w, target, key, source, x, y, self->lastKey == key));
            func_00250CE0(self, &h);
            mKeyPressEventHandle__destroy(&h, 2);
        }
        self->lastKey = key;
        posted = 1;
    }
    if (k->releasedCount > 0) {
        for (int i = 0; i < k->releasedCount; i++) {
            key = k->released[i];
            mKeyEventHandle__initRetained(&h, NewKeyRelease(w, target, key, source, x, y));
            func_00250CE0(self, &h);
            mKeyReleaseEventHandle__destroy(&h, 2);
        }
        self->lastKey = 0xFFFFFF;
        posted = 1;
    }

    if (m->attached) {
        void *focus = func_0022F1F0(w);
        if (!focus)
            focus = func_0022F350(w);
        if (focus) {
            unsigned short now = m->buttons;
            unsigned short diff = self->mouse[port].buttons ^ now;
            if (diff) {
                unsigned short pressed = diff & now;
                if (pressed & 1)
                    postButtonPress(self, h, w, focus, 1, source, x, y);
                if (pressed & 2)
                    postButtonPress(self, h, w, focus, 2, source, x, y);
                if (pressed & 4)
                    postButtonPress(self, h, w, focus, 3, source, x, y);
                if (pressed & 8)
                    postButtonPress(self, h, w, focus, 4, source, x, y);
                if (pressed & 0x10)
                    postButtonPress(self, h, w, focus, 5, source, x, y);
                unsigned short released = diff & ~now;
                if (released & 1)
                    postButtonRelease(self, h, w, focus, 1, source, x, y);
                if (released & 2)
                    postButtonRelease(self, h, w, focus, 2, source, x, y);
                if (released & 4)
                    postButtonRelease(self, h, w, focus, 3, source, x, y);
                self->mouse[port] = *m;
            }
        }
        posted = 1;
    }
    return posted;
}
