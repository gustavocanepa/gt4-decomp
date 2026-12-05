/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 13 of 124 instructions differ. Not part of the build. */
typedef unsigned char u8;
struct Elem { char pad[0x4C]; int group; int index; char pad2[0x6C - 0x54]; };
struct Group { int pad0; int id; int zero; int pad1; char body[0x1AC]; };
struct Mgr { int thread; char pad[0x64]; Group groups[2]; };
struct Entry { void (*fn)(); Mgr *arg; int pad[2]; };
struct StackInfo { void *base; int size; int pad[6]; };
struct Thread { void (*fn)(); int arg; int pad[2]; };
struct Slot { int a, b, c; };
extern int D_0064C404;
extern Mgr *D_0064C3E4;
extern volatile int D_0064C3EC;
extern volatile int D_0064C3F0;
extern int D_0064C3FC;
extern Slot D_0086DD80[8];
extern char D_0086E600[];
extern "C" void func_005621C0();
extern "C" void *func_005C1498(unsigned);
extern "C" void func_00549798(void *);
extern "C" void func_00549808(void *);
extern "C" void func_00549C40(void *);
extern "C" void func_00549D98();
extern "C" void func_0054A230();
extern "C" int func_00578B50(unsigned, int);
extern "C" u8 *func_00578610(int);
extern "C" int func_00578968(Entry *, StackInfo *, u8 *);
extern "C" int func_00575098(Thread *, u8 *);
extern "C" void func_005788B8(int);
extern "C" void func_0054C430() {
    if (D_0064C404 != 0) return;
    D_0064C404 = 1;
    if (D_0064C3E4 == 0) {
        func_005621C0();
        Mgr *m = (Mgr *)func_005C1498(0x4A8);
        func_00549798(m);
        D_0064C3E4 = m;
        for (int g = 0; g < 2; g++) {
            Group *grp = &m->groups[g];
            grp->zero = 0;
            grp->id = g;
            Elem *e = (Elem *)grp->body;
            for (int i = 0; i < 4; i++) {
                e->index = i;
                e->group = g;
                func_00549808(e);
                e++;
            }
        }
        D_0064C3E4 = m;
        for (int n = 7; n >= 0; n--) func_00549C40(m->groups);
        struct { char padx[0x20]; Entry ent; StackInfo st; Thread th; } F;
        Entry &ent = F.ent; StackInfo &st = F.st;
        ent.fn = func_00549D98;
        ent.arg = m;
        st.base = D_0086E600;
        st.size = 0x1000;
        m->thread = func_00578968(&ent, &st, func_00578610(func_00578B50(3, 0)));
        func_005788B8(m->thread);
        int r1 = (D_0064C3EC = 1);
        int r2 = (D_0064C3F0 = 1);
        Thread &th = F.th;
        th.fn = func_0054A230;
        th.arg = 0;
        int id = func_00575098(&th, func_00578610(func_00578B50(3, 0)));
        D_0064C3FC = id;
        func_005788B8(id);
    }
    for (int k = 0; k < 8; k++) {
        D_0086DD80[k].a = k;
        D_0086DD80[k].b = 0;
        D_0086DD80[k].c = 0;
    }
}
