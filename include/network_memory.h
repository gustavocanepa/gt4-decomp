#ifndef GT4_NETWORK_MEMORY_H
#define GT4_NETWORK_MEMORY_H

/* Memory of the network library. Sizes are passed as 64-bit values (callers extend 32-bit ones). */

#ifdef __cplusplus
extern "C" {
#endif

/* Stores a new block in *out, 0 when there is no memory. Returns 0, or 100 when that fails. */
int func_00538B08(void **out, unsigned long size);
/* The same, with the block cleared; also returns 100 for a null `out`. */
int func_00538BF8(void **out, unsigned long size);
/* Frees *block, if any, and sets it to 0. Returns 0. */
int func_00538C68(void **block);

/* The game's functions used instead of malloc and free when set; func_00538E10 sets them. */
extern void *(*D_0064B714)(int size);
extern void (*D_0064B71C)(void *block);
int func_00538E10(void *(*allocate)(int size), void (*release)(void *block));

#ifdef __cplusplus
}
#endif

#endif
