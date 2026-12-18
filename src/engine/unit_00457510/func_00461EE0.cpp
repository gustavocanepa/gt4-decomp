extern "C" void acquireLock(void *m);
extern "C" void releaseLock(void *m);
extern "C" void func_0045FFC0(float v);
extern "C" void func_00461620(float v);

extern char D_00846918[];
extern int D_00623A20;
extern float D_00623A24;
extern float D_00623A30;

extern "C" float func_00461EE0(float v)
{
    acquireLock(D_00846918);
    float old = D_00623A24;
    D_00623A24 = v;
    v *= D_00623A30;
    switch (D_00623A20) {
    case 1:
        func_0045FFC0(v);
        break;
    case 2:
        func_00461620(v);
        break;
    }
    releaseLock(D_00846918);
    return old;
}
