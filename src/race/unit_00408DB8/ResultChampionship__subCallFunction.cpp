/* compiler: ee-gcc2.96-nsa-nogcse */
extern "C" {
int func_00476768(void *, void *);
void func_004768C0(void *);
void func_00476AE8(void *, const char *);
void func_00476B30(void *, int);
char *strobe__Any__toString(void *);
void func_00480FA0(void *, int);
unsigned func_0057F260(const char *) throw();
int func_005FBDD0(void *, const char *, unsigned, unsigned);
void func_0040C538(void *, void *, int) throw();
void func_0040C4C0(void *, void *);
void ResultArcade__setCarName(void *, int, void *);
void ResultArcade__setCarIconNumber(void *, int, int);
void func_003E0158(void *, int, int, int, int, int);
void ResultArcade__setPlayerRank(void *, int);
int func_003E0718(void *, void *);
int func_00447598(void *, int);
}
extern char D_006A4540[], D_006A4550[], D_006A4560[], D_006A4578[], D_006A4588[];

struct Val {
    int kind;
    char data[12];
    Val() { kind = 1; }
    Val(const Val &v) { func_00476768(this, (void *)&v); }
    ~Val() { func_004768C0(this); }
};

struct Args { int a, b; char *end; };
struct Item { char pad[0x14]; int id; };
struct Node { Node *next; int start; int end; Item *item; };
struct Car { char pad[0x3460]; int busy; };
struct CarList { int count; int pad; Car **cars; };
struct Race { char pad[0x60]; CarList *list; char pad2[0xc]; void *table; };
struct Entry { char name[0xc0]; };
struct Champ {
    char pad0[4];
    int id;
    char pad1[0x40];
    int dirty;
    char pad2[0x40];
    Entry entries[5];
    char pad2b[0x4f8 - 0x8c - 5 * 0xc0];
    Race *race;
    char pad3[0x64];
    Node *nodes;
};

extern "C" Val ResultArcade__subCallFunction(Champ *self, void *name, int n, Args *args);

static inline bool eq(void *s, const char *t) { return func_005FBDD0(s, t, 0, func_0057F260(t)) == 0; }

extern "C" Val ResultChampionship__subCallFunction(Champ *self, void *name, int n, Args *args) {
    if (eq(name, D_006A4540)) {
        char *s = strobe__Any__toString(args->end - 8);
        int idx = s[func_0057F260(s) - 1] - '1';
        func_00480FA0(args, n);
        Val t;
        func_00476AE8(&t, self->entries[idx].name);
        return t;
    } else if (eq(name, D_006A4550)) {
        self->dirty = 1;
        int sel = 0;
        func_0040C538(self, self->race, 0);
        int i = 0;
        for (Node *p = self->nodes; p != 0; p = p->next, i++) {
            ResultArcade__setCarName(self, i, p->item);
            ResultArcade__setCarIconNumber(self, i, p->item->id);
            func_003E0158(self, i, p->end - p->start, 0, 1, p->start);
            func_003E0158(self, i, p->end, 0, 0, -1);
            if (p->item->id == self->id) sel = i;
        }
        ResultArcade__setPlayerRank(self, sel);
    } else if (eq(name, D_006A4560)) {
        int sel = 0;
        func_0040C538(self, self->race, 1);
        int i = 0;
        for (Node *p = self->nodes; p != 0; p = p->next, i++) {
            ResultArcade__setCarName(self, i, p->item);
            ResultArcade__setCarIconNumber(self, i, p->item->id);
            func_003E0158(self, i, p->end, 0, 1, -1);
            if (p->item->id == self->id) sel = i;
        }
        ResultArcade__setPlayerRank(self, sel);
    } else if (eq(name, D_006A4578)) {
        int i = 0;
        int count = self->race->list->count;
        func_0040C4C0(self, self->race);
        Race *r = self->race;
        void *table = r->table;
        if (count > 0) {
            do {
                func_003E0158(self, i, func_00447598(table, i), 1, 0, -1);
            } while (++i < count);
            r = self->race;
        }
        ResultArcade__setPlayerRank(self, func_003E0718(self, r));
    } else if (eq(name, D_006A4588)) {
        Race *r = self->race;
        int ok = 1;
        int count = r->list->count;
        for (int i = 0; i < count; i++) {
            if (r->list->cars[i]->busy) {
                ok = 0;
                break;
            }
        }
        func_00480FA0(args, n);
        Val t;
        func_00476B30(&t, ok);
        return t;
    } else {
        return ResultArcade__subCallFunction(self, name, n, args);
    }
    func_00480FA0(args, n);
    return Val();
}

