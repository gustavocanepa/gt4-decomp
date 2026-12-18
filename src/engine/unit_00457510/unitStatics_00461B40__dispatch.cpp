/* compiler: ee-gcc2.96-no-strict-aliasing */
struct State { int index; void *p; int a, b, c; void *dev; };
extern State D_008468D0;
extern char D_008468E8[];
extern "C" void func_00574D78(void *);
extern "C" void func_00574DA8(void *, int);
extern "C" void unitStatics_00461B40__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF && initialize == 1) {
        State *s = &D_008468D0;
        s->index = -1;
        s->a = 0;
        s->b = 0;
        s->c = 0;
        s->dev = 0;
        s->p = 0;
    }
    if (priority == 0xFFFF && initialize == 1) func_00574D78(D_008468E8);
    if (priority == 0xFFFF && initialize == 0) func_00574DA8(D_008468E8, 2);
}
