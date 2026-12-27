struct World;

struct Vec3 { float x, y, z; };

/* A probe index, a position and an axis (func_003B7B70). */
struct Source {
    int probe;
    Vec3 pos;
    Vec3 axis;
    int unk1C;
};

struct List {
    int count;
    Source items[1];
};
extern "C" void func_003B7B70(World *w, Source *src);

extern "C" void func_00397BA0(List *l, World *w)
{
    for (int i = 0; i < l->count; i++)
        func_003B7B70(w, &l->items[i]);
}
