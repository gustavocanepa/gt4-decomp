/* NOT ACCEPTED: matches only through constructs that steer the compiler (for (;;) that never loops; Hooks ** alias). Rewritten naturally it is 157 of 175 instructions off. Not part of the build. */
/* Creates a 0x9C-byte session object from cfg: copies the settings, fills defaults for zero
   fields, allocates count * 0x49C bytes of items, initialises two sub-objects (func_0052D448) and the
   transport (func_0052CF60), runs the D_0064B710 hooks and stores the object in *out. Returns 0, 2
   for bad arguments, 100 when an allocation fails, or the first init error; on failure the object
   is released with func_00528E38. Built as C: obj's stack slot then comes from addressof, so the
   first field store forces a reload of obj (as retail). The for (;;) whose body always leaves gives
   retail's layout (allocation test at the bottom, failure exits moved in front of the body).
   The cfg pointers at 0x24..0x30 are void * and the copies struct X *, so their loads are
   scheduled over the int stores. Field names are provisional. */
typedef struct Cfg Cfg;
struct Cfg {
    int f0;
    unsigned count;
    int f8, fc, f10, f14, f18;
    int f1c;
    int f20;
    void *p24, *p28, *p2c, *p30;
};
typedef struct Obj Obj;
struct Obj {
    int flag;
    void *items;
    char pad8[4];
    char subc[0x18];
    char sub24[0x18];
    char sub3c[0x14];
    unsigned count;
    int f54, f58, f5c, f60, f64;
    int f68;
    short f6c;
    char pad6e[0x12];
    int f80;
    struct X *p84, *p88, *p8c, *p90;
    char pad94[8];
};
typedef struct Hooks Hooks;
struct Hooks {
    char pad0[0x14];
    void (*f14)(int, int, int);
    char pad18[0x14];
    void (*f2c)(int, unsigned, void *);
    char pad30[0x24];
    void (*f54)(void *);
    void (*f58)(int, unsigned);
};
extern Hooks *D_0064B710;
int func_00528940(int);
void func_00538BF8(void *, unsigned long);
int func_0052D448(void *, int);
int func_0052CF60(Obj *);
void func_00538760(int, int);
void func_0053A878(void *);
void func_00528E38(Obj *);

int func_00528BA8(Obj **out, Cfg *cfg) {
    char buf[0x40];
    Obj *obj = 0;
    int ret;
    int e;
    if (!out) return 2;
    *out = 0;
    if (!cfg->p24) return 2;
    if (!cfg->p28) return 2;
    if (!cfg->p2c) return 2;
    for (;;) {
        func_00538BF8(&obj, 0x9C);
        if (obj == 0) {
            ret = 100;
            break;
        }
        obj->count = cfg->count;
        obj->f54 = cfg->fc;
        obj->f58 = cfg->f10;
        obj->f5c = cfg->f8;
        obj->f60 = cfg->f14;
        obj->f64 = cfg->f18;
        obj->f80 = cfg->f0;
        obj->p84 = cfg->p24;
        obj->p88 = cfg->p28;
        obj->p8c = cfg->p2c;
        obj->p90 = cfg->p30;
        if (!obj->count) obj->count = 1;
        if (!obj->f54) obj->f54 = 0x1000;
        if (!obj->f58) obj->f58 = 0x1000;
        if (!obj->f5c) obj->f5c = 0x5A8;
        if (!obj->f60) obj->f60 = 30;
        obj->f68 = func_00528940(0x3FF);
        obj->f6c = func_00528940(0xFFFF);
        func_00538BF8(&obj->items, obj->count * 0x49C);
        if (!obj->items) { ret = 100; break; }
        e = func_0052D448(obj->subc, obj->f58);
        if (e) { ret = e; break; }
        if (cfg->f1c) {
            e = func_0052D448(obj->sub24, obj->f54);
            if (e) { ret = e; break; }
        }
        ret = func_0052CF60(obj);
        if (ret) break;
        {
            Hooks **h = &D_0064B710;
            if (*h) {
                func_00538760(-1, cfg->f20);
                (*h)->f14(-1, 0, 0);
                (*h)->f54(buf);
                (*h)->f2c(-1, obj->count, buf);
                (*h)->f58(-1, obj->count);
            }
        }
        *out = obj;
        func_0053A878(obj->sub3c);
        return 0;
    }
    func_00528E38(obj);
    return ret;
}
