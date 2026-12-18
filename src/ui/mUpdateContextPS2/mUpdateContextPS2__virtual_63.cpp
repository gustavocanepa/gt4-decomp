/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;

struct KeyReport { s32 unk0; s32 flags; u32 downCount; u32 upCount; s32 down[16]; s32 up[16]; };
struct MouseReport { s32 ok; s32 x; s32 y; s32 unkC; s32 wheel; s32 buttons; };
struct Keyboard;
struct Mouse;
struct Server;
struct Child { char pad0[0x6E4]; s32 active; };

struct MouseState { s32 present; u16 buttons; s32 x; s32 y; };
struct KeyState { s32 downCount; s32 down[16]; s32 upCount; s32 up[16]; s32 modifiers; };

struct mUpdateContextPS2 {
    char pad0[0xE4];
    s32 suspended;
    char padE8[0x78];
    char server[0x1E8];
    MouseState mouse;
    KeyState keys;
};

extern "C" void func_0022FBE0(Child *);
extern "C" s32 ui__readWordAt0xB8(mUpdateContextPS2 *);
extern "C" Child *ui__readWordIndexedAt0xBCStride4(mUpdateContextPS2 *, s32);
extern "C" void func_002531D8(mUpdateContextPS2 *);
extern "C" u16 func_00552BB0(KeyReport *, s32, s32);
extern "C" KeyReport func_00552C30(Keyboard *);
extern "C" MouseReport func_005534E0(Mouse *);
extern "C" void func_0055FB40(void *);

extern Keyboard *D_0064C8B8;
extern Mouse *D_0064CCA8;

static inline u32 min16(u32 n) { return n > 16 ? 16 : n; }

extern "C" void mUpdateContextPS2__virtual_63(mUpdateContextPS2 *self) {
    if (self->suspended != 0) return;
    KeyState *keys = &self->keys;
    func_0055FB40(self->server);
    keys->downCount = 0;
    keys->upCount = 0;
    keys->modifiers = 0;
    if (D_0064C8B8 != 0) {
        KeyReport r = func_00552C30(D_0064C8B8);
        s32 mods = 0;
        if (r.flags & 0x22) mods = 0x20;
        if (r.flags & 0x11) mods |= 0x40;
        if (r.flags & 0x44) mods |= 0x80;
        keys->downCount = min16(r.downCount);
        keys->modifiers = mods;
        for (s32 i = 0; i < keys->downCount; i++) {
            keys->down[i] = func_00552BB0(&r, i, 0);
        }
        u32 c = r.upCount;
        u32 t0 = c & 1;
        u32 z0 = t0 >> 1;
        KeyState *k = (KeyState *)((char *)keys + z0);
        k->upCount = min16(c);
        KeyState *d = k;
        for (s32 j = 0; j < d->upCount; j++) {
            s32 t = j & 1;
            s32 z = t >> 1;
            d = (KeyState *)((char *)k + z);
            self->keys.up[j] = func_00552BB0(&r, j, 1);
        }
    }
    MouseState *mouse = &self->mouse;
    mouse->present = 0;
    mouse->buttons = 0;
    mouse->x = 0;
    mouse->y = 0;
    if (D_0064CCA8 != 0) {
        MouseReport m = func_005534E0(D_0064CCA8);
        mouse->present = m.ok != 0;
        if (m.ok != 0) {
            if (m.buttons & 1) self->mouse.buttons |= 1;
            if (m.buttons & 4) self->mouse.buttons |= 2;
            if (m.buttons & 2) self->mouse.buttons |= 4;
            if (m.wheel == 1) self->mouse.buttons |= 8;
            if (m.wheel == -1) self->mouse.buttons |= 0x10;
            self->mouse.x = m.x;
            self->mouse.y = m.y;
        }
    }
    s32 n = ui__readWordAt0xB8(self);
    for (s32 k = 0; k < n; k++) {
        Child *c = ui__readWordIndexedAt0xBCStride4(self, k);
        if (c->active != 0) func_0022FBE0(c);
    }
    func_002531D8(self);
}
