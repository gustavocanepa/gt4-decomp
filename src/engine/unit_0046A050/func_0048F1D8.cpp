struct Entry {
    int key;
    void *data;
    int size;
    int padC;
};

struct Table {
    char pad0[0xC];
    unsigned int count;
    Entry entries[1];
};

extern "C" void *newlib__bsearch(const void *key, const void *base, unsigned int n, unsigned int size,
                               int (*compar)(const void *, const void *)); /* bsearch */
extern "C" int engine__forwardSecondArgWordAt0x0ToStrcmp_0048F1C0(const void *a, const void *b);

extern "C" void *func_0048F1D8(Table *t, const void *key, int *size) {
    Entry *e = (Entry *)newlib__bsearch(key, t->entries, t->count, sizeof(Entry), engine__forwardSecondArgWordAt0x0ToStrcmp_0048F1C0);
    if (!e)
        return 0;
    if (size)
        *size = e->size;
    return e->data;
}
