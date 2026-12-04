struct func_003CD188_Vec3 {
    float x;
    float y;
    float z;
    void set(float a, float b, float c) { x = a; y = b; z = c; }
};

struct func_003CD188_S {
    char pad0[0xC0];
    int seq[6];
    char padD8[0x150 - 0xD8];
    float v[18];
};

struct func_003CD188_T {
    char pad0[0x140];
    float f[6];
    char pad158[0x1A0 - 0x158];
    float pts[6 * 12];
};

struct func_003CD188_Pitmen {
    int pad0;
};

struct func_003CD188_Info {
    unsigned char pad0;
    unsigned char count;
};

extern "C" {
void *func_003CC840(func_003CD188_Pitmen *self);
int func_00429870(void *db, const char *name);
float func_003448B8(void *obj, float t);
float func_00344798(void *obj, float t);
float func_003447F8(void *obj, float t);
float func_00344828(void *obj, float t);
func_003CD188_Info *func_00359538(void *obj);
float func_00344AA8(void *obj, int i, float t);
float func_00344B40(void *obj, int i, float t);
float func_00344C08(void *obj, int i, float t);
}

/* Pitmen::initCamera. The seven identical use_def labels are there to give `def` the
   reference count the register allocator needs; the original source was likely different. */
extern "C" void Pitmen__initCamera(func_003CD188_Pitmen *self, int idx, void *obj, int kind, int fuel, bool tire, float side) {
    int def = func_00429870(func_003CC840(self), "pitcam_tire_unknown_seq");
    kind = tire ? 5 : (fuel ? 4 : kind);
    if (def < 0) def = 0;
    int seq;
    switch (kind) {
    case 0:
        if (side < 0.0f) { seq = func_00429870(func_003CC840(self), "pitcam_fuel_FR_seq"); if (seq < 0) goto use_def1; }
        else { seq = func_00429870(func_003CC840(self), "pitcam_fuel_RR_seq"); if (seq < 0) goto use_def2; }
        break;
    case 1:
        { seq = func_00429870(func_003CC840(self), "pitcam_fuel_R_seq"); if (seq < 0) goto use_def3; }
        break;
    case 2:
        if (side < 0.0f) { seq = func_00429870(func_003CC840(self), "pitcam_fuel_FL_seq"); if (seq < 0) goto use_def4; }
        else { seq = func_00429870(func_003CC840(self), "pitcam_fuel_RL_seq"); if (seq < 0) goto use_def5; }
        break;
    case 3:
        { seq = func_00429870(func_003CC840(self), "pitcam_fuel_F_seq"); if (seq < 0) goto use_def6; }
        break;
    case 4:
        { seq = func_00429870(func_003CC840(self), "pitcam_fuel_unknown_seq"); if (seq < 0) goto use_def7; }
        break;
    default:
        seq = def;
        break;
    }
    goto done;
use_def1:
    seq = def;
    goto done;
use_def2:
    seq = def;
    goto done;
use_def3:
    seq = def;
    goto done;
use_def4:
    seq = def;
    goto done;
use_def5:
    seq = def;
    goto done;
use_def6:
    seq = def;
    goto done;
use_def7:
    seq = def;
    goto done;
done:
    func_003CD188_S *sc = (func_003CD188_S *)((char *)self + 0xC);
    sc->seq[idx] = seq;
    func_003CD188_T *t = (func_003CD188_T *)((char *)self + 4);
    t->f[idx] = func_003448B8(obj, 0.0f);
    float x = func_00344798(obj, 0.0f);
    float y = func_003447F8(obj, 0.0f);
    float z = func_00344828(obj, 0.0f);
    sc->v[idx * 3 + 0] = x;
    sc->v[idx * 3 + 1] = y;
    sc->v[idx * 3 + 2] = z;
    int n = func_00359538(obj)->count;
    for (int i = 0; i < n; i++) {
        float px = func_00344AA8(obj, i, 0.0f);
        float py = func_00344B40(obj, i, 0.0f);
        float pz = func_00344C08(obj, i, 0.0f);
        t->pts[idx * 12 + i * 3 + 0] = px;
        t->pts[idx * 12 + i * 3 + 1] = py;
        t->pts[idx * 12 + i * 3 + 2] = pz;
    }
}
