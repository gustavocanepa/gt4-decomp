/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct E {
    char pad[0x1C];
    u32 *a;
    u16 *b;
    u16 *cap;
    u16 *cnt;
};
struct T {
    E e[4];
    u8 n;
};
struct Obj {
    char pad[0xC];
    u32 *lim;
    char pad10[0x14];
    T *t;
};
extern "C" u16 func_004C35E8(T *t, u8 i, u32 key);
extern "C" u16 func_004C3850(Obj *obj, u8 i);
extern "C" int func_004C1118(Obj *obj, u32 i, u16 at, u16 from, u32 a, u16 b);

/* Records key (low 20 bits) in channel i, stamped with the current time *obj->lim.
   The sorted position `at` comes from the binary search func_004C35E8. If the entry at
   that position already holds the key it is refreshed in place; otherwise, when the channel
   is full (count == capacity), the stalest entry (func_004C3850) is recycled, and when there
   is room a new slot is appended. func_004C1118 then moves the entry from `from` to `at`. */
extern "C" int func_004C0D78(Obj *obj, u8 i, u32 key) {
    u32 a = (*obj->lim << 20) | (key & 0xFFFFF);
    u16 b = *obj->lim >> 12;
    u16 at = func_004C35E8(obj->t, i, key);
    u16 from;
    if (at < *obj->t->e[i].cnt && (obj->t->e[i].a[at] & 0xFFFFF) == (key & 0xFFFFF)) {
        from = at;
    } else if (*obj->t->e[i].cnt == *obj->t->e[i].cap) {
        from = func_004C3850(obj, i);
        if (at >= *obj->t->e[i].cnt || (from < at && (key & 0xFFFFF) < (obj->t->e[i].a[at] & 0xFFFFF)))
            at--;
    } else {
        from = *obj->t->e[i].cnt;
        *obj->t->e[i].cnt = from + 1;
    }
    func_004C1118(obj, i, at, from, a, b);
    return 0;
}
