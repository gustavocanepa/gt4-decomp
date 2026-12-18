/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Handle { int p; };
struct Vector { int alloc; Handle *start, *finish, *end; };
struct Obj { int first; void *vt; char pad8[8]; Vector vec; };
extern char mDomNodeList__vtable[], D_006974B0[];
extern "C" void mDomNodeHandle__destroy(void *, int);
extern "C" void hObject__dtor(void *, int);
extern "C" void adhoc__deallocateAligned(void *, int, int, const char *);
extern "C" const char **MDomNode__tf();
static inline Handle *value_type(Handle *const &) { return 0; }
static inline void destroy_aux(Handle *first, Handle *last, Handle *) {
    for (; first != last; ++first) mDomNodeHandle__destroy(first, 2);
}
static inline void destroy(Handle *first, Handle *last) {
    destroy_aux(first, last, value_type(first));
}
static inline void deallocate(Handle *p, int n) {
    if (p) adhoc__deallocateAligned(p, n * 4, 4, *MDomNode__tf());
}
static inline void release(Vector *v) {
    destroy(v->start, v->finish);
    deallocate(v->start, v->end - v->start);
}
extern "C" void mDomNodeList__dtor(Obj *self, int flags) {
    self->vt = mDomNodeList__vtable;
    release(&self->vec);
    hObject__dtor(self, 0);
    if (flags & 1) adhoc__deallocateAligned(self, 0x20, 4, D_006974B0);
}
