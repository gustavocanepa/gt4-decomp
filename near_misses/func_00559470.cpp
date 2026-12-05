/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 8 of 54 instructions differ. Not part of the build. */
/* Initialises an object with two empty 0x18-byte slots from a table entry, under a lock; purpose unknown. */
extern char D_00655340[];
extern char D_006518C8[];
extern "C" void func_00576100(void *);
extern "C" void func_00576140(void *);
extern "C" int func_0055C588(void *);
struct Slot { int a; int b; int c; int pad[3]; };
struct Obj { Slot slot[2]; int x30; int x34; int x38; };
struct Ent { int a; int b; };
struct Tab { char pad[0x10]; Ent e[1]; };
extern "C" void func_005593F8(Obj *, int);
extern "C" void func_00559470(Obj *self, Tab *table, int index, int arg) {
    func_00576100(D_00655340);
    self->x34 = table->e[index + 1].a;
    self->x30 = table->e[index + 1].b;
    for (int i = 0; i < 2; i++) {
        self->slot[i].a = 0;
        self->slot[i].c = -1;
        self->slot[i].b = -1;
    }
    self->x38 = func_0055C588(D_006518C8);
    func_005593F8(self, arg);
    func_00576140(D_00655340);
}
