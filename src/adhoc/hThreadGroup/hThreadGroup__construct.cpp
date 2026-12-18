/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Node { Node *next, *prev; int value; };
extern "C" int hObject__structor_0(void *);
extern "C" void hThreadHandle__initRetained(void *, const void *);
extern "C" void *func_005F1BC0(void);
extern "C" void *adhoc__allocateAligned(unsigned int, int, const char *);
extern char hThreadGroup__vtable[];
struct Alloc {
    int value;
    Alloc():value(0) {}
    Alloc(const Alloc &o) { hThreadHandle__initRetained(this, &o); }
};
struct EmptyAllocator { EmptyAllocator() {} EmptyAllocator(const EmptyAllocator &) {} };
struct List {
    int allocator;
    Node *head;
    void init() {
        head = (Node *)adhoc__allocateAligned(12, 4, *(const char **)func_005F1BC0());
        head->next = head;
        head->prev = head;
    }
};
struct Self { int word; void *vt; int words[2]; Alloc alloc; List list; };
static inline Alloc zero() { return Alloc(); }
static inline void init(Self *self, const Alloc &alloc = zero()) {
    hThreadHandle__initRetained(&self->alloc, &alloc);
    self->list.init();
}
extern "C" int hThreadGroup__construct(Self *self) {
    hObject__structor_0(self);
    self->vt = hThreadGroup__vtable;
    struct InitArgs { int reserved[4]; int value; } args;
    args.value = 0;
    hThreadHandle__initRetained(&self->alloc, &args.value);
    self->list.init();
}
