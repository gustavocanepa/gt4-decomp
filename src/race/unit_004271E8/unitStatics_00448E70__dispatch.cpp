extern "C" char D_00846398[];
extern "C" char D_008463A0[];
extern "C" char D_008463A8[];
extern "C" char D_006A7310[];
extern "C" char D_006A7658[];
extern "C" char D_006A79C0[];
extern "C" void func_0057B168(void *self, void *data);

extern "C" void unitStatics_00448E70__dispatch(int initialize, int priority) {
    if (priority == 0xFFFF && initialize == 1)
        func_0057B168(D_00846398, D_006A7310);
    if (priority == 0xFFFF && initialize == 1)
        func_0057B168(D_008463A0, D_006A7658);
    if (priority == 0xFFFF && initialize == 1)
        func_0057B168(D_008463A8, D_006A79C0);
}
