#ifndef GT4_SPECDB_KEY_H
#define GT4_SPECDB_KEY_H

#ifdef __cplusplus
extern "C" {
#endif
/* A packed SPEC database key has the table kind in the high word and
 * a row ID in the low word. -1 is the failed name lookup sentinel. */
typedef long long SpecDbKey;
SpecDbKey func_00443E00(void *database, const char *name, int kind);
int func_00449A20(void *table, const char *name);
SpecDbKey func_00447C00(const char *name);
SpecDbKey func_00447C28(const char *name);
SpecDbKey func_00447C50(const char *name);
SpecDbKey func_00447C78(const char *name);
SpecDbKey func_00447CF8(int kind, const char *name);
SpecDbKey func_00447BB8(const char *name);
int func_00448398(const char *name);
int SPEC_DATABASE__RaceSpec__setCourse(void *self, SpecDbKey key);
#ifdef __cplusplus
bool func_00447F48(unsigned long long key, void *out);
#endif
#ifdef __cplusplus
}
#endif
#endif
