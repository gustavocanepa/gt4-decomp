/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Node { Node *next, *prev; int value; };
struct Iter { Node *p; Iter(Node *n):p(n) {} Iter(const Iter &o):p(o.p) {} };
struct Self { char pad[0x18]; Node *head; };
extern "C" void *func_005F1BC0(void);
extern "C" void *adhoc__allocateAligned(unsigned int, int, const char *);
extern "C" void hThreadHandle__copyRetained(void *, int);
inline Iter insert(Iter pos, int value) {
    Node *node = (Node *)adhoc__allocateAligned(12, 4, *(const char **)func_005F1BC0());
    int *p = &node->value;
    if (p) hThreadHandle__copyRetained(p, value);
    node->next = pos.p;
    node->prev = pos.p->prev;
    pos.p->prev->next = node;
    pos.p->prev = node;
    return Iter(node);
}
extern "C" void func_00323088(Self *self, int value) {
    insert(Iter(self->head), value);
}
