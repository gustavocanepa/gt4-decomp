struct Entry {
    const char *name;
    int value;
};

struct Table {
    int f0;
    int count;
    Entry *entries;
};

extern "C" int engine__forwardSecondArgWordAt0x0ToStrcmp_00485F88(const void *a, const void *b);
extern "C" void *newlib__bsearch(const void *key, const void *base, unsigned int n, unsigned int size,
                               int (*cmp)(const void *, const void *));

extern "C" int func_00485FA0(Table *t, const char *name) {
    if (!name) {
        return 0;
    }
    if (!*name) {
        return 0;
    }
    Entry *e = (Entry *)newlib__bsearch(name, t->entries, t->count, sizeof(Entry), engine__forwardSecondArgWordAt0x0ToStrcmp_00485F88);
    if (e) {
        return e->value;
    }
    return 0;
}
