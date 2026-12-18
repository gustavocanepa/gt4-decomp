/* compiler: ee-gcc2.96-no-strict-aliasing */
struct VE { short adj; short pad; void *(*fn)(void *); };
struct VT { char pad[0x130]; VE e130; VE e138; };
struct Ent { int p0; int p4; };
struct Mtx { char pad[0x30]; float x, y, z; char pad2[4]; int idx; };
struct Obj {
    int p0; VT *vt; int p8; int pc; int p10; int p14; int p18;
    float x, y, z;
};
extern "C" {
int race__readWordAt0xC(Obj *) throw();
int func_0042A828(Obj *, unsigned short);
Ent *ModelSet2__searchModelName(int, int, int *);
Mtx *func_00454970(int, int);
void ModelSet2___render(int, int, int);
void func_004A53F8();
void func_004A5400();
void func_004A7550(void *);
void func_004A7698(void *);

void func_0042A660(Obj *o, int arg1) {
    int n;
    VE *e = &o->vt->e138;
    void *r = e->fn((char *)o + e->adj);
    if (r) {
        func_004A7550(r);
    } else if (race__readWordAt0xC(o)) {
        int i = 0;
        Ent *p = ModelSet2__searchModelName(race__readWordAt0xC(o), arg1, &n);
        if (n > 0) {
            do {
                if (func_0042A828(o, *(unsigned short *)&p->p4))
                    ModelSet2___render(race__readWordAt0xC(o), p->p4, o->p10);
                i++;
                p++;
            } while (i < n);
        }
    }
    VE *e2 = &o->vt->e130;
    char *base = (char *)e2->fn((char *)o + e2->adj);
    if (base && race__readWordAt0xC(o)) {
        Mtx *m = func_00454970(race__readWordAt0xC(o), arg1);
        if (m) {
            func_004A53F8();
            Mtx *s = (Mtx *)(base + (m->idx << 6));
            func_004A7698(m);
            func_004A7550(s);
            if (o->p18 != 1) {
                o->x = s->x;
                o->y = s->y;
                o->z = s->z;
            }
            s->x = s->x - o->x;
            s->y = s->y - o->y;
            s->z = s->z - o->z;
            func_004A5400();
            o->p18 = 1;
        }
    }
}
}
