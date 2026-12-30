#include "specdb_key.h"
#include "types.h"

struct Database {
    char pad0[0x88];
    void *tables[0x2B];
};

extern "C" SpecDbKey func_00443E00(void *database, const char *key, int type) {
    Database *db = (Database *)database;
    void *t = db->tables[type];
    if (!t)
        return -1;
    int id = func_00449A20(t, key);
    if (id == -1)
        return -1;
    return ((s64)type << 32) | (u32)id;
}
