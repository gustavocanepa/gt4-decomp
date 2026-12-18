/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Node { Node *next, *prev; int value; };
struct List { int alloc; Node *head; };
struct Frame { int buf[4]; Node *result; int pad1[3]; Node *pos; int pad2[3]; int copy; int pad3[3]; };
extern "C" void *mWatcherHandle__initRetained(void *, void *);
extern "C" void *mWatcherHandle__copyRetained(void *, void *);
extern "C" void mWatcherHandle__destroy(void *, int);
extern "C" void *func_005DD870(void);
extern "C" void *adhoc__allocateAligned(unsigned int, int, const char *);
extern "C" void func_00250D68(char *self, int value) {
    Frame f;
    List *list = (List *)(self + 0xCC);
    f.copy = value;
    mWatcherHandle__initRetained(f.buf, &f.copy);
    f.pos = list->head;
    Node *node = (Node *)adhoc__allocateAligned(12, 4, *(const char **)func_005DD870());
    int *p = &node->value;
    if (p) mWatcherHandle__copyRetained(p, f.buf);
    node->next = f.pos;
    node->prev = f.pos->prev;
    f.pos->prev->next = node;
    f.pos->prev = node;
    f.result = node;
    mWatcherHandle__destroy(f.buf, 2);
}
