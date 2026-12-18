/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * mKeyPressEvent__structor_4 (mKeyPressEvent__structor_4): one pad port's input step for the on-screen
 * keyboard (mOSKeyboard, inferred). While the keyboard is open, turns the port's pressed
 * buttons into a key (backspace, the key under the cursor, or with the mode button held:
 * left / right / return) and cursor moves, posts the key to the window as an mKeyPressEvent
 * (again each repeat tick while the buttons stay held, as a fresh press), then moves the cursor with the stick or the
 * d-pad, clamped to the key grid (the page wraps around), playing the cursor sound when it
 * lands on a key. A press of the close button closes the keyboard. Returns whether anything
 * happened.
 */

struct PadInput {
    int ref;
    char *vt;
};

struct PadEntryInt { short delta, index; int (*fn)(void *, int); };

struct Window {
    char pad[0x10];
    PadInput *input; /* 0x10 */
};

struct Cell { char pad[0x14]; int key[4]; };

struct OSKeyboard {
    char pad[8];
    void *owner;   /* 0x8: open while set */
    char pad2[0x30 - 0xC];
    int pages;     /* 0x30 */
    int page;      /* 0x34 */
    int rows;      /* 0x38 */
    int row;       /* 0x3C */
    int cols;      /* 0x40 */
    int col;       /* 0x44 */
    Cell *cells;   /* 0x48 */
};

struct KeyEvent {
    int ref;
    void *vt;
    char pad[0x18];
    int key;    /* 0x20 */
    int source; /* 0x24: port | 0x10 */
    float x, y; /* 0x28: pointer position */
    int repeat; /* 0x30 */
};

struct EventHandle { void *p; int pad[3]; };

extern char D_0069C5A0[];
extern char D_0069C670[];
extern char mKeyPressEvent__vtable[];

struct EventPtr {
    KeyEvent *p;
};

extern "C" void *adhoc__allocateAligned(unsigned int size, int align, const char *name);
extern "C" void mWindowEvent__construct(KeyEvent *event, Window *window, void *target);
extern "C" EventHandle *mKeyEventHandle__initRetained(EventHandle *handle, const EventPtr &event);
extern "C" void mKeyPressEventHandle__destroy(EventHandle *handle, int flags) throw();
extern "C" void func_00250CE0(PadInput *self, EventHandle *handle) throw();
extern "C" void func_00251070(PadInput *self, int port, short *x, short *y);
extern "C" int func_00250FC0(PadInput *self, int port);
extern "C" int func_002517E0(PadInput *self, int port);
extern "C" void func_00251838(PadInput *self, int port);
extern "C" int ui__readWordIndexedAt0x98Stride4(PadInput *self, int port);
extern "C" void func_00251890(PadInput *self, int port, int held);
extern "C" int func_00251098(PadInput *self, int port, int stick, int n);
extern "C" void func_002512E8(PadInput *self, int port, int stick, int dir);
extern "C" int func_002C6180(OSKeyboard *self, int page, int row, int col);
extern "C" int func_002C61B8(OSKeyboard *self, int n);
extern "C" void func_002C6110(OSKeyboard *self);
extern "C" void func_0023FB80(EventHandle *handle);
extern "C" void ui__forwardSecondArgument(void *sound, const char *name);
extern "C" void mSoundHandle__destroy(EventHandle *handle, int flags) throw();

static inline int buttons(PadInput *o, int port)
{
    PadEntryInt *e = (PadEntryInt *)(o->vt + 0x1D8);
    return e->fn((char *)o + e->delta, port);
}

struct NewKeyPress : EventPtr {
    NewKeyPress(Window *w, void *target, int key, int source, float x, float y, int repeat)
    {
        KeyEvent *e = (KeyEvent *)adhoc__allocateAligned(0x34, 4, D_0069C5A0);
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

static inline void postPress(PadInput *pad, EventHandle &h, Window *w, void *target, int key, int source,
                             float x, float y)
{
    mKeyEventHandle__initRetained(&h, NewKeyPress(w, target, key, source, x, y, 0));
    func_00250CE0(pad, &h);
    mKeyPressEventHandle__destroy(&h, 2);
}

static inline void playSound(EventHandle &h)
{
    func_0023FB80(&h);
    ui__forwardSecondArgument(h.p, D_0069C670);
    mSoundHandle__destroy(&h, 2);
}

extern "C" int mKeyPressEvent__structor_4(OSKeyboard *self, int port, Window *w, void *target)
{
    short x, y;
    EventHandle h;

    if (!self->owner)
        return 0;

    int posted = 0;
    PadInput *pad = w->input;
    int close = 0;
    func_00251070(pad, port, &x, &y);
    int dp = 0;
    int dr = 0;
    int dc = 0;
    int now = buttons(pad, port);
    int diff = func_00250FC0(pad, port) ^ now;
    if (diff) {
        int pressed = diff & now;
        int released = diff & ~now;
        int key = 0;
        if (pressed & 0x200)
            dp = 1;
        if (pressed & 0x1000)
            dp = -1;
        if (pressed & 0x100)
            key = 0xFF08;
        if (now & 0x800) {
            if (pressed & 4)
                key = 0xFF51;
            if (pressed & 8)
                key = 0xFF53;
            if (pressed & 0xA0)
                key = 0xFF0D;
        } else {
            if (pressed & 1)
                dr = -1;
            if (pressed & 2)
                dr = 1;
            if (pressed & 4)
                dc = -1;
            if (pressed & 8)
                dc = 1;
            if (pressed & 0x40)
                key = func_002C61B8(self, 0);
            if (pressed & 0x20)
                key = func_002C61B8(self, 1);
            if (pressed & 0x80)
                key = func_002C61B8(self, 2);
            if (pressed & 0x10)
                key = func_002C61B8(self, 3);
        }
        if (key) {
            postPress(pad, h, w, target, key, port | 0x10, x, y);
            posted = 1;
        }
        if (pressed & 0x4000)
            close = 1;
        int held = ui__readWordIndexedAt0x98Stride4(pad, port);
        if (released) {
            func_00251838(pad, port);
            held = 0;
        }
        func_00251890(pad, port, held | pressed);
    } else if (func_002517E0(pad, port)) {
        int key = 0;
        if (now & 0x200)
            dp = 1;
        if (now & 0x1000)
            dp = -1;
        if (now & 0x100)
            key = 0xFF08;
        if (now & 0x800) {
            if (now & 4)
                key = 0xFF51;
            if (now & 8)
                key = 0xFF53;
            if (now & 0xA0)
                key = 0xFF0D;
        } else {
            if (now & 1)
                dr = -1;
            if (now & 2)
                dr = 1;
            if (now & 4)
                dc = -1;
            if (now & 8)
                dc = 1;
            if (now & 0x40)
                key = func_002C61B8(self, 0);
            if (now & 0x20)
                key = func_002C61B8(self, 1);
            if (now & 0x80)
                key = func_002C61B8(self, 2);
            if (now & 0x10)
                key = func_002C61B8(self, 3);
        }
        if (key) {
            postPress(pad, h, w, target, key, port | 0x10, x, y);
            posted = 1;
        }
    }

    int dir = func_00251098(pad, port, 0, 8);
    if (now & 0x800) {
        int key = 0;
        switch (dir) {
        case 0:
        case 1:
        case 7:
            key = 0xFF51;
            break;
        case 3:
        case 4:
        case 5:
            key = 0xFF53;
            break;
        case 2:
        case 6:
            key = 0;
            break;
        }
        if (key) {
            postPress(pad, h, w, target, key, port | 0x10, x, y);
            posted = 1;
        }
    } else {
        switch (dir) {
        case 0: dc = -1; break;
        case 1: dr = -1; dc = -1; break;
        case 2: dr = -1; break;
        case 3: dr = -1; dc = 1; break;
        case 4: dc = 1; break;
        case 5: dr = 1; dc = 1; break;
        case 6: dr = 1; break;
        case 7: dr = 1; dc = -1; break;
        }
    }
    func_002512E8(pad, port, 0, dir);

    int page = self->page + dp;
    int row = self->row + dr;
    int col = self->col + dc;
    if (page < 0)
        page = self->pages - 1;
    if (page >= self->pages)
        page = 0;
    if (row < 0)
        row = 0;
    if (row >= self->rows)
        row = self->rows - 1;
    if (col < 0)
        col = 0;
    if (col >= self->cols)
        col = self->cols - 1;
    if (func_002C6180(self, page, row, col)) {
        self->page = page;
        self->row = row;
        self->col = col;
        if (dp || dr || dc) {
            posted = 1;
            playSound(h);
        }
    }
    if (close) {
        posted = 1;
        func_002C6110(self);
    }
    return posted;
}
