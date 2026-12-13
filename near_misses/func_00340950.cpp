/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (iterator kept in memory with a const-reference operator!=; bool half local; single-use pointer to gear; re-reads of (*it).model; redundant count guard on a rotated loop). Rewritten naturally it is 311 of 416 instructions off. Not part of the build. */
/* RacePS2Base::render_cars(GSBuffer&, int pass, float t, bool shadow, int group) (vtable slot 111).
 * Collects the cars that isRenderCar accepts into a six-entry depth sorter (func_00340738, sorted by
 * func_003407D8), sets up the draw context for the buffer, then for each sorted car (optionally only
 * those of one group) picks lights (func_0038E7F8), draws a light flare at the car's position, and
 * drives the car model's virtual render steps. Slot names of the model are inferred from use.
 *
 * Shape notes: all object calls are real virtual calls (g++ 2.96 {delta, index, fn} vtable entries),
 * which gives the original's entry-address registers. The sorted list is walked with a small
 * iterator object kept in memory (operator++ written as p++, operator!= against end() taken by
 * reference); the projection-flag test goes through a bool local (branch prediction of the skip),
 * the position is a by-value return bound to a const reference, and &gear is a local pointer
 * declared inside its block (hoisted and spilled by loop.c as in the original). */
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

struct Vec3 { f32 x, y, z; };
struct Dir { f32 x, y, z, w; };
struct CarEntry { char pad[0x544]; u8 group; };
struct ViewInfo { char x[0x30]; };
class VehicleModel;
struct RaceEntryCar { char pad[0x2880]; VehicleModel *model; };

class Node {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual Vec3 position(f32 t);
};
class CameraManager {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7();
    virtual void getDirection(Dir *dir, f32 t);
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual RaceEntryCar *getTargetCar();
};
class VehicleModel {
public:
    Node *node;
    CarEntry *entry;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6();
    virtual void setPass(s32 pass);
    virtual void setScale(f32 scale);
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void setView(ViewInfo *vi);
    virtual void render(f32 t, s32 mode, s32 lit);
    virtual void v22(); virtual void v23();
    virtual void setLights(s32 few, s32 a, s32 b, f32 t);
    virtual void addLight(f32 t, s32 on);
    virtual void v26();
    virtual void setGear(s32 on, s32 gear, f32 t);
    virtual void v28();
    virtual void begin(f32 t, s32 multi, s32 on);
    virtual void setPassMode(f32 t, s32 on, s32 pass);
    virtual void end();
};
class RaceVBase {
public:
    char pad0[0x64];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual CameraManager *getGT4CameraManager(s32);
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61();
    virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73();
    virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85();
    virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97();
    virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113();
    virtual void render_exchange_tire(s32 group, const VehicleModel &model);
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120();
    virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126();
    virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131(); virtual void v132();
    virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138();
    virtual void v139(); virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void isUseProjectionShadow();
    virtual s32 isRenderCar(RaceEntryCar *car, CameraManager &cm, f32 t);
};

struct Entry { VehicleModel *model; f32 depth; };

struct Sorter {
    Entry entries[6];
    s32 count;
    Dir *dir;
    f32 time;
    Entry *begin() { return entries; }
    Entry *end() { return entries + count; }
};

struct CarList { u32 count; s32 pad; RaceEntryCar **cars; };
struct Scene { char pad[0x54]; f32 scale; };
struct View { char pad[0x80]; Scene *scene; };
struct Env { char pad[4]; View *view; };
struct RaceInfo { char pad[0x60]; CarList *list; char pad64[0x80 - 0x64]; Env *env; };

class RacePS2Base : public RaceVBase {
public:
    s32 pad68;
    RaceInfo *race;
    char pad70[0x3624 - 0x70];
    s32 gear;
    char pitmen[0xE32C - 0x3628];
    s32 fE32C;
    char padE330[0xE348 - 0xE330];
    s32 fE348;
    void render_cars(void *buffer, s32 pass, f32 t, bool shadow, s32 group);
};

struct Ctx {
    char lights[0x230];
    s32 count;
    s32 pad234;
    s32 flag;
    void *obj;
    char pad240[0x10];
};

struct Frame { char pad[0x28]; s32 id; char pad2c[0x3C - 0x2C]; };
struct FrameTable { Frame buf[2]; s32 cur; };
extern "C" FrameTable D_0061850C;
extern "C" char D_006883F8[];

struct Mat { char x[0x40]; };
struct Light { void *vt; char x[0x6C]; };
struct Info { char pad[0x40]; u16 f40; };

extern "C" {
void ModelSet2__farClip(s32);
void func_004568C0(s32);
void func_00397E38(Scene *);
void func_00398718(Scene *);
void func_00340738(Sorter *, VehicleModel *);
void func_003407D8(Sorter *);
s32 func_00340550(VehicleModel *, f32);
s32 Automobile__getDrawMode(CarEntry *);
s32 func_003ED928(VehicleModel *, VehicleModel *, f32);
void func_004A5FE0(s32);
void func_00105250(Mat *);
void func_00105280(Mat *, s32);
void func_00105378(Mat *, void *);
Info *CourseData__getRunway(View *);
void func_00105460(Mat *, s32, s32);
void func_00105528(Mat *);
void GSBuffer__getTexture(Mat *, ViewInfo *);
void func_0038E7F8(Ctx *, View *, Node *, f32);
void func_0038EFF8(Ctx *);
void func_0038F168(Ctx *, s32);
void func_0038F240(Ctx *);
void func_0038F5D0(Ctx *, Mat *, void *, Light *, s32);
void func_0044EEA8(Light *);
void func_0044EF18(Light *, f32, f32, f32);
void CameraBase__structor_1(Light *, s32);
s32 func_003D2A68(void *, CarEntry *);
}

struct Iter {
    Entry *p;
    Entry &operator*() { return *p; }
    void operator++() { p++; }
    bool operator!=(Entry *const &e) { return p != e; }
};

void RacePS2Base::render_cars(void *buffer, s32 pass, f32 t, bool shadow, s32 group)
{
    Dir dir;
    Sorter sorter;
    ViewInfo vi;
    Mat mat;
    Iter it;
    Ctx ctx;

    ModelSet2__farClip(1);
    Scene *scene = race->env->view->scene;
    func_00397E38(scene);
    func_00398718(scene);
    View *view = race->env->view;
    CameraManager *cm = getGT4CameraManager(0);
    CarList *list = race->list;
    cm->getDirection(&dir, 0.0f);
    sorter.count = 0;
    sorter.dir = &dir;
    sorter.time = t;
    u32 i = 0;
    if (list->count != 0) {
        do {
            if (isRenderCar(list->cars[i], *cm, t))
                func_00340738(&sorter, list->cars[i]->model);
            i++;
        } while (i < list->count);
    }
    func_003407D8(&sorter);
    VehicleModel *player = list->cars[0]->model;
    VehicleModel *focus = cm->getTargetCar()->model;
    isUseProjectionShadow();
    func_00105250(&mat);
    func_00105378(&mat, buffer);
    bool half = CourseData__getRunway(view)->f40 != 0;
    if (half) {
        func_00105460(&mat, 0x100, 0x100);
        func_00105528(&mat);
    }
    GSBuffer__getTexture(&mat, &vi);
    for (it.p = sorter.begin(); it != sorter.end(); ++it) {
        VehicleModel *m = (*it).model;
        CarEntry *ce = m->entry;
        if (group >= 0 && ce->group != group)
            continue;
        if (!func_00340550(m, t))
            continue;
        if (Automobile__getDrawMode(ce) == 2) {
            if (func_003ED928((*it).model, player, 0.0f) != 0)
                continue;
            s32 cur = D_0061850C.cur;
            Frame *frame = &D_0061850C.buf[cur];
            if (frame->id == 0)
                func_004A5FE0((fE32C & 1) ? 3 : 4);
            else
                func_004A5FE0(1);
        }
        (*it).model->setPass(pass);
        if ((*it).model == focus)
            focus->setScale(scene->scale * 0.5f);
        else
            (*it).model->setScale(scene->scale);
        func_0038E7F8(&ctx, view, (*it).model->node, t);
        if (ctx.flag != 0) {
            const Vec3 &pos = (*it).model->node->position(t);
            Light light;
            func_0044EEA8(&light);
            func_0044EF18(&light, pos.x, pos.y, pos.z);
            func_0038F5D0(&ctx, &mat, buffer, &light, (*it).model == focus);
            light.vt = D_006883F8;
            CameraBase__structor_1(&light, 0);
        }
        func_0038EFF8(&ctx);
        s32 few = 0;
        (*it).model->begin(t, pass >= 2, 1);
        if (ctx.count >= 2) {
            s32 n = ctx.count;
            if ((*it).model != focus && n >= 3)
                n = 2;
            for (s32 k = 0; k < n; k++) {
                func_0038F168(&ctx, k);
                (*it).model->addLight(t, 1);
            }
        } else {
            few = 1;
        }
        func_0038F240(&ctx);
        s32 lit = 1;
        if (group >= 0)
            lit = func_003D2A68(pitmen, ce) != 0;
        (*it).model->setLights(few, 1, 1, t);
        if (fE348 == 0) {
            s32 *g = &gear;
            s32 mode = 0x10;
            (*it).model->setGear(1, *g, t);
            if ((*it).model != focus)
                mode = 1;
            (*it).model->setView(&vi);
            (*it).model->setPassMode(t, 1, pass);
            (*it).model->render(t, shadow ? mode : 0, lit);
            (*it).model->end();
            (*it).model->setGear(0, *g, t);
        }
        if (group >= 0)
            render_exchange_tire(group, *(*it).model);
        func_004A5FE0(0);
    }
    func_004568C0(0);
    ModelSet2__farClip(0);
    func_00105280(&mat, 2);
}

