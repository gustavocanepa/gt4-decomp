/* compiler: ee-gcc2.9-O1 */
/* Copies two 0x40-byte tables out to the caller. */
typedef struct { int v[16]; } S;
extern S D_00655DF0;
extern S D_00655E30;
int func_0057FBEC(S *a, S *b) {
    *a = D_00655DF0;
    *b = D_00655E30;
    return 0;
}
