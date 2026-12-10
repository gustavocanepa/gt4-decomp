/* compiler: ee-gcc2.96-as2004g */
/* Looks up the entry of obj whose two ids and tag equal key's: for each entry, fetches id 0 and
   compares it (result unused), then id 1 and its tag; stores the index in *out (-2 if none). The
   ids are 8-byte structs of two words passed by value (unaligned ldl/ldr argument loads). */
typedef struct Id { unsigned int lo, hi; } Id;
typedef struct Obj { char pad[0x9c]; unsigned short count; } Obj;
typedef struct Key { Id a, b; int pad10, value; } Key;
typedef struct Ops { char pad[0x74]; int (*compare)(Id, Id); } Ops;
extern Ops *D_0064B4B0;
void func_00523C20(Obj *, unsigned short, int, Id *, int *);
int func_00525EC0(Obj *obj, Key *key, unsigned short *out) {
    Id value;
    int tag;
    unsigned short i;
    *out = -2;
    if (!obj) return 2;
    for (i = 0; i < obj->count; i++) {
        int found = 0;
        func_00523C20(obj, i, 0, &value, &tag);
        D_0064B4B0->compare(value, key->a);
        func_00523C20(obj, i, 1, &value, &tag);
        if (D_0064B4B0->compare(value, key->b)) found = tag == key->value;
        if (found) { *out = i; break; }
    }
    return 0;
}
