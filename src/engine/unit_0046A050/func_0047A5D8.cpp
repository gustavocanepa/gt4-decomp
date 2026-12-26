/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Script engine glue (strobe::ActionInstance::doAction): builds a temporary string-keyed tree holding one entry, runs the action with it
 * and tears the tree down again; a second path copies the source into a temporary vector when the two objects differ. Returns
 * its first argument. Argument meanings are only partly known (inferred from the call to doAction). */
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Node { Node *a; Node *b; Node *c; Node *d; };
struct Tree { char pad0[4]; Node *head; Node *size; u8 flag; Node *key; char padz[0x1c]; };
struct Obj { char pad0[4]; s32 f4; u16 f8; char padA[6]; s32 f10; char pad14[8]; s32 f1C; };
struct Ctx { char pad[0x164]; s32 f164; };
struct Vec { s32 a; void *p; s32 b; s32 c; s32 d; char padv[0xc]; };
extern "C" void free(void *) throw();
extern "C" void *func_00575E60(int align, unsigned size);
extern "C" void func_00606258(void *, void *);
extern "C" void func_0047A2A8(Obj *, Tree *, s32, s32) throw();
extern "C" void strobe__ActionInstance__doAction(s32, s32, s32, u16, void *, Tree *, Ctx *);
extern "C" void func_00485368(Vec *, s32);

struct Rep { int len, cap, ref, sel; };
struct Str { char *p; char pad[12]; };
extern char D_00659E20[];
extern char D_006AD830[];
extern "C" char *strobe__toUpper(void *);
extern "C" int func_0057F260(const char *) throw();
extern "C" void *strobe__Any__setMember(void *, unsigned, unsigned, const char *, unsigned);
extern "C" void *func_00481410(void *, void *);
extern "C" void *func_00476790(void *, void *) throw();

extern "C" s32 func_0047A5D8(s32 result, Obj *o, s32 actionArg, void *argValue, s32 extra4, Obj *p, Ctx *c) {
    Node *key = (Node *)o->f10;
    Tree t;
    Str tmp;
    Vec v;
    void *volatile keep;
    volatile u8 fl = 0;
    volatile u8 *pf = &fl;
    t.head = 0;
    Node *n = (Node *)func_00575E60(0x10, 0x1C);
    t.head = n;
    t.size = 0;
    t.flag = *pf;
    n->a = 0;
    t.head->b = 0;
    t.head->c = t.head;
    t.head->d = t.head;
    *(Node *volatile *)&t.key = key;
    func_0047A2A8(o, &t, *(volatile s32 *)&c->f164, extra4);
    const char *text = D_006AD830;
    Str *ps = &tmp;
    Rep *g = (Rep *)D_00659E20;
    char *r;
    if (g->sel != 0) r = strobe__toUpper(g);
    else { r = (char *)g + 0x10; g->ref++; }
    ps->p = r;
    strobe__Any__setMember(ps, 0, (unsigned)-1, text, func_0057F260(text));
    func_00476790(func_00481410(&t, ps), argValue);
    Rep *rep = (Rep *)(ps->p - 0x10);
    if (--rep->ref == 0) free(rep);
    s32 px = p->f10;
    s32 x = o->f1C;
    if (px == x) {
        strobe__ActionInstance__doAction(result, actionArg, o->f4, o->f8, p, &t, c);
        if (t.size != 0) {
            func_00606258(&t, t.head->b);
            t.head->c = t.head;
            t.head->b = 0;
            t.head->d = t.head;
            t.size = 0;
        }
        free(t.head);
    } else {
        v.p = 0; v.b = 0; v.c = 0; v.d = 0;
        func_00485368(&v, x);
        strobe__ActionInstance__doAction(result, actionArg, o->f4, o->f8, &v, &t, c);
        void *q = v.p;
        keep = q;
        if (q) free(q);
        if (t.size != 0) {
            func_00606258(&t, t.head->b);
            t.head->c = t.head;
            t.head->b = 0;
            t.head->d = t.head;
            t.size = 0;
        }
        free(t.head);
    }
    return result;
}
