/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct S { void *obj; void *node; };
struct Item {
    char pad0[0xC];
    S s;
    char name[0x10];
    s32 unk24;
    char pad28[8];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
};
struct Node { Item *item; s32 a; Node *next; };
struct List;

extern "C" void func_00501180(void *arg0);
extern "C" Node *func_00501248(List *list, const char *name);
extern "C" void func_00501A58(void *arg0);
extern "C" s32 network__readWordAt0x18Via0x4OrZero(S *arg0);
extern "C" s32 func_00504270(S *s, char *a, s32 b);
extern "C" s32 func_00504550(S *arg0, char *arg1, s32 *arg2);
extern "C" void func_00576100(void *arg0);
extern "C" void func_00576140(void *arg0);
extern "C" void acquireLock(void *a0);
extern "C" void releaseLock(void *a0);
extern "C" void func_00578B10(s32);
extern "C" void func_0057CB00(List *arg0, Node *arg1);
extern "C" void func_0057CB80(List *arg0, Item *arg1);

struct List {
    Node *head; s32 a; s32 b;
    Node *first() { return head; }
    void remove(Item *i) { func_0057CB80(this, i); }
    void add(Node *n) { func_0057CB00(this, n); }
    Node *find(const char *name) { return func_00501248(this, name); }
};
struct Guard {
    void *m;
    Guard(void *p) : m(p) { func_00576100(m); }
    ~Guard() { func_00576140(m); }
};
struct Lock {
    void *m;
    Lock(void *p) : m(p) { acquireLock(m); }
    ~Lock() { releaseLock(m); }
};

template <int N> struct Queue {
    s32 a;
    s32 b;
    s32 c;
    char buf[N - 12];
    s32 mutex[2];
    void clear() { Guard g(mutex); a = 0; b = 0; c = 0; }
};
struct Queue2 {
    s32 a;
    s32 b;
    s32 c;
    char buf[0x410 - 12];
    s32 mutex[2];
    void clear() { Guard g(mutex); a = 0; b = 0; c = 0; }
};

struct Info {
    char pad[0x34];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    char pad44[8];
    S arr[16];
    s32 want() { return unk34; }
    s32 index() { return unk3C; }
    s32 mode() { return unk40; }
    void poll() { func_00501180(this); }
};

struct Obj {
    char pad0[8];
    s32 mutex;
    char padC[0x90];
    s32 unk9C;
    s32 unkA0;
    s32 unkA4;
    s32 unkA8;
    s32 unkAC;
    char padB0[8];
    Info info;
    char pad184[0];
    s32 unk184[21];
    List l1;
    List l2;
    List l3;
    Node *unk1FC;
    s32 unk200;
    s32 unk204;
    s32 unk208;
    s32 unk20C;
    char pad210[8];
    Queue<0x410> q0;
    Queue2 qs[16];
    Queue<0x2020> q1;
    Queue<0x2020> q2;
    Queue<0x50> q3;
};

extern "C" void func_00501C68(Obj *self) {
    self->unk204 = 1;
    self->unkA8 = 1;
    self->unkAC = 1;
    self->unkA4 = 0;
    self->q0.clear();
    self->q1.clear();
    self->q2.clear();
    self->q3.clear();
    for (s32 i = 0; i < 16; i++) {
        self->qs[i].clear();
    }
    if (self->unk208 == 0) {
        self->unk200 = 0;
        for (Node *n = self->l1.first(); n; n = n->next) {
            if (n->item->unk40 == 0) {
                self->unk200++;
            }
        }
        self->unk1FC = 0;
        Info *info = &self->info;
        s32 idx = info->unk3C; long lidx = idx;
        s32 mode = info->unk40;
        s32 cnt = 1;
        if (mode == 0) {
            s32 want = info->unk34;
            cnt = 0;
            Node *next;
            Node *n = self->l1.first();
            if (n) do {
                Item *item = n->item;
                next = n->next;
                switch (item->unk40) {
                case 0:
                    self->l1.remove(item);
                    self->l2.add(n);
                    if (item->unk44 == 0) {
                        cnt++;
                    }
                    break;
                case 1:
                    if (item->unk3C < 0 && item->unk38 == want) {
                        self->l1.remove(item);
                        self->l3.add(n);
                    }
                    break;
                }
                n = next;
            } while (next);
            Node *next2;
            for (Node *n = self->l1.first(); n; n = next2) {
                Item *item = n->item;
                next2 = n->next;
                if (item->unk40 == 1) {
                    if (item->unk3C >= 0 && item->unk3C % self->unk200 == want) {
                        self->l1.remove(item);
                        cnt++;
                        self->l3.add(n);
                    }
                }
            }
        } else if (mode == 1) {
            if (lidx >= 0) {
                s32 r = idx % self->unk200;
                for (Node *n = self->l1.first(); n; n = n->next) {
                    Item *item = n->item;
                    if (item->unk40 == 0) {
                        if (item->unk34 == r) {
                            self->unk1FC = n;
                        }
                    }
                }
            }
        }
        {
            Lock lock(&self->mutex);
            s32 ok = 1;
            for (Node *n = self->l2.first(); n; n = n->next) {
                Item *item = n->item;
                if (item->unk44 == 0) {
                    if (!func_00504270(&item->s, item->name, item->unk24)) {
                        ok = 0;
                    }
                }
            }
            for (Node *n = self->l3.first(); n; n = n->next) {
                Item *item = n->item;
                if (item->unk44 == 0) {
                    if (!func_00504270(&item->s, item->name, item->unk24)) {
                        ok = 0;
                    }
                }
            }
            if (self->unk1FC) {
                Item *item = self->unk1FC->item;
                if (!func_00504270(&item->s, item->name, item->unk24)) {
                    ok = 0;
                }
            }
            if (ok) {
                s32 state[16];
                Node *first[16];
                Node *second[16];
                s32 size;
                char name[0x20];
                s32 k;
                s32 more;

                for (s32 i = 0; i < 16; i++) {
                    state[i] = -1;
                    first[i] = 0;
                    second[i] = 0;
                }
                more = cnt != 0;
                while (more) {
                    s32 found = 0;
                    func_00578B10(5000);
                    func_00501180(info);
                    for (s32 i = 0; i < 16; i++) {
                        if (state[i] != -1) {
                            found++;
                            more = found < cnt;
                        } else if (network__readWordAt0x18Via0x4OrZero(&self->info.arr[i])) {
                            if (func_00504550(&self->info.arr[i], name, &size)) {
                                Node *n = self->l1.find(name);
                                if (n) {
                                    state[i] = n->item->unk40;
                                    if (mode == 1) {
                                        if (state[i] == 0) {
                                            first[i] = n;
                                        } else if (state[i] == 1) {
                                            second[i] = n;
                                        }
                                    }
                                } else {
                                    n = self->l2.find(name);
                                    if (n) {
                                        state[i] = 0;
                                        first[i] = n;
                                    } else {
                                        n = self->l3.find(name);
                                        if (n) {
                                            state[i] = 1;
                                            second[i] = n;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                k = 0;
                for (s32 i = 0; i < 16; i++) {
                    if (first[i]) {
                        first[i]->item->unk30 = k;
                        self->unk184[k] = i;
                        k++;
                    }
                }
                for (s32 i = 0; i < 16; i++) {
                    if (second[i]) {
                        second[i]->item->unk30 = k;
                        self->unk184[k] = i;
                        k++;
                    }
                }
                self->unk208 = 1;
            } else {
                func_00501A58(self);
            }
        }
        self->unkA0 = self->unk200 * (self->unk9C - 4) + 4;
    }
}
