struct Tab { int f0; void *f4; int f8; void *arr[64]; void *f10c; };
extern "C" void func_005412E8(int ctx, void *p) throw();
extern "C" int func_00542310(int ctx, Tab *t) {
    /* p is the copy whose address is passed to the last call; every call may
       change it, so t is read back from it after each one. */
    Tab *p = t;
    if (t) {
        unsigned i;
        if (t->f4) {
            func_005412E8(ctx, &t->f4);
            t = p;
        }
        for (i = 0; i < 0x40; i++) {
            if (t->arr[i]) {
                func_005412E8(ctx, &t->arr[i]);
                t = p;
            }
        }
        if (t->f10c)
            func_005412E8(ctx, &t->f10c);
        func_005412E8(ctx, &p);
    }
    return 0;
}
