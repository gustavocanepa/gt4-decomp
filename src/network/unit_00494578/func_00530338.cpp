extern "C" {
struct Request;
int func_005303F0(Request *arg0);
int func_00535780(unsigned int arg0);
int func_00536CF8(void);
int func_00536D38(void);

int func_00530338(Request *arg0) {
    Request *s0 = arg0;
    int v0 = func_00535780(func_00536CF8());
    if (v0 == 0) {
        int t0 = func_005303F0(s0);
        int t1 = func_00535780(func_00536D38());
        v0 = (t1 == 0) ? t0 : t1;
    }
    return v0;
}
}
