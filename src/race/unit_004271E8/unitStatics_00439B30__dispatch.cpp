struct B { int w[11]; };
extern B D_00622E90;
extern B D_00622EC0;
extern B D_00622EF0;
extern B D_00622F20;
extern B D_006A6188, D_006A61B8;
static inline void ctor(B *const self, const B *const s) { *self = *s; }
extern "C" void unitStatics_00439B30__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF && initialize == 1) ctor(&D_00622E90, &D_006A6188);
    if (priority == 0xFFFF && initialize == 1) ctor(&D_00622EC0, &D_006A61B8);
    if (priority == 0xFFFF && initialize == 1) ctor(&D_00622EF0, &D_006A6188);
    if (priority == 0xFFFF && initialize == 1) ctor(&D_00622F20, &D_006A61B8);
}
