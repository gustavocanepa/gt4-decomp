/* compiler: ee-gcc2.96-nsa-nogcse */
/* Human model setup: reads two floats from node 0x800001, records the SKINNING model range, then for each of the 20
 * parts looks up its model (dropped when its f40 is 20 or more) and name range, and finally walks the one-entry
 * extra-part table (D_006219C0), selecting part 14's model when present. The table loop indexes its per-entry
 * members by i with no pointer locals, which under -fno-gcse leaves the hoisting to loop.c as in the original. */
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

struct Obj;
struct Node { s32 f0; f32 f4; f32 f8; };
struct Entry { s32 f0; u16 f4; };
struct Model { char pad[0x40]; u32 f40; };
struct Pair { u16 a, b; };
struct Sub {
    char pad[0x6C0];
    Model *sel[1];
    char pad2[0x760 - 0x6C4];
    Model *words[20];
};
struct HM {
    Obj *f0;
    char pad4[0x6B4 - 4];
    s32 f6B4;
    s32 f6B8;
    char pad6BC[4];
    Pair f6C0[1];
    Model *f6C4;
    char pad6C8[0x708 - 0x6C8];
    f32 f708;
    f32 f70C;
    Pair f710[20];
    Pair f760;
    Model *f764[20];
};
#define SUB(h) ((Sub *)((char *)(h) + 4))

extern char *D_006219C0[];
extern "C" s32 func_0041B3D0(u32);
extern "C" Entry *ModelSet2__searchModelName(Obj *self, const char *name, int *count);
extern "C" Model *func_00454970(Obj *self, void *dst);
extern "C" Node *func_00454B08(Obj *self, unsigned key);

extern "C" void func_003B0D18(HM *self) {
    Sub *sub;
    Node *n;
    Entry *e;
    int count;
    int i;
    int k;
    int idx;

    n = func_00454B08(self->f0, 0x800001);
    if (n) {
        self->f708 = n->f4;
        self->f70C = n->f8;
    }
    e = ModelSet2__searchModelName(self->f0, "SKINNING", &count);
    self->f6B8 = 0;
    if (e) {
        self->f760.a = e->f4;
        self->f760.b = count;
        if ((s16)count > 0)
            self->f6B8 = 1;
    }
    i = 0;
    sub = SUB(self);
    for (; i < 20; i++) {
        char *name = (char *)func_0041B3D0(i);
        Model *m = func_00454970(self->f0, name);
        sub->words[i] = m;
        if (m && m->f40 >= 20)
            sub->words[i] = 0;
        e = ModelSet2__searchModelName(self->f0, name, &count);
        if (e) {
            self->f710[i].a = e->f4;
            self->f710[i].b = count;
        }
    }
    self->f6B4 = 0;
    for (i = 0; i < 1; i++) {
        e = ModelSet2__searchModelName(self->f0, D_006219C0[i], &count);
        if (e) {
            self->f6C0[i].a = e->f4;
            self->f6C0[i].b = count;
        } else {
            self->f6C0[i].a = -1;
            self->f6C0[i].b = -1;
        }
        idx = -1;
        if (i == 0)
            idx = 14;
        if (idx >= 0 && sub->words[idx]) {
            self->f6B4 = 1;
            sub->sel[i] = (Model *)sub->words[idx]->f40;
        } else {
            self->f6C0[i].a = -1;
            sub->sel[i] = 0;
        }
    }
}
