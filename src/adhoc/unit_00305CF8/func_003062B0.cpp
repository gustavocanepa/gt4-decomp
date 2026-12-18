/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned int u32;
struct N { char pad0[4]; N *parent; N *left; N *right; u32 key; s32 val; };
struct It { N *n; char pad[12]; };
struct Pair { u32 k; s32 v; char pad[8]; };
struct Tree { char pad[4]; N *hdr; };
extern "C" N **func_005EEFE8(N **, Tree *, u32 *);
extern "C" void stl__Rb_tree__insert_unique_position_005EF030(void *, Tree *, It *, Pair *);
extern "C" void RefHandle__copyRetained_00323B48(void *, void *);
extern "C" void RefHandle__destroy_00323B60(void *, int);
extern "C" s32 hValue__isValid(s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void func_00305F80(void *, u32 *, s32 *) throw();

static inline int ne(It *a, It *b) { return a->n != b->n; }

extern "C" void func_003062B0(char *self, u32 *key, s32 *val) {
    Tree *tree = (Tree *)(self + 0x18);
    It it;
    It endIt;
    char out[0x10];
    It a;
    Pair pr;
    It b;
    func_005EEFE8(&it.n, tree, key);
    N *cur = it.n;
    int found = 0;
    endIt.n = tree->hdr;
    if (cur != endIt.n)
        found = cur->key == *key;
    if (found) {
        if (hValue__isValid(cur->val) == 0) {
            s32 *s1 = &it.n->val;
            if (s1 != val) {
                s32 s0 = *val;
                if (s0 != 0) RefCounter__retain(s0);
                if (*s1 != 0) RefCounter__release(*s1);
                *s1 = s0;
            }
        }
    } else {
        It *pa = &a;
        Pair *pp = &pr;
        s32 *pv = &pr.v;
        pa->n = cur;
        pp->k = *key;
        RefHandle__copyRetained_00323B48(pv, val);
        It *pb = &b;
        pb->n = pa->n;
        stl__Rb_tree__insert_unique_position_005EF030(out, tree, pb, pp);
        RefHandle__destroy_00323B60(pv, 2);
    }
    func_00305F80(self, key, val);
}
