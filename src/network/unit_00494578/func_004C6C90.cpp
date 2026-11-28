/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
struct Node { char pad0[0x11]; u8 length; s16 score; char pad14[4]; Node *object; Node *next; };
struct Ctx { char pad0[0x24]; void *pool; };
extern "C" {
int func_004C8ED0(u16 *);
int func_004C6F00(Ctx *, u16 *, int *, int *, Node **, Node *);
Node *func_004C6C30(Node *, s16 *, int *);
int *func_004C86E0(void *, int);
void func_004C9428(int *, int *, int *);
int func_004C6C90(Ctx *ctx, u16 *text, int *values, int *initial, int depth, Node **cache, s16 *outScore, int *outLength, Node **out, Node *parent) {
    int tmp[12];
    s16 score;
    Node *sub;
    int length;
    Node *node;
    Node *best;
    int bestScore;
    int n = func_004C8ED0(text);
    if (*cache == 0) {
        int err = func_004C6F00(ctx, text, values, initial, cache, parent);
        if (err < 0) return err;
        if (*cache == 0) return 0x80000A01;
    }
    if (depth == 0) {
        *out = func_004C6C30(*cache, outScore, outLength);
        return 0;
    }
    best = 0;
    bestScore = 0;
    for (node = *cache; node; node = node->next) {
        length = node->length;
        if (length == n) {
            s16 k = node->score;
            score = k;
            if (best == 0 || bestScore < score) {
                bestScore = score;
                best = node;
            }
        }
    }
    if (best) {
        *outLength = best->length;
        *outScore = best->score;
        *out = best;
        return 0;
    }
    {
        for (node = *cache; node; node = node->next) {
            int *v = func_004C86E0(ctx->pool, 1);
            if (v == 0) return 0x80000501;
            func_004C9428(tmp, v, values);
            length = 0;
            score = 0;
            Node *owner = node->object ? node->object : node;
            int err = func_004C6C90(ctx, text + node->length, values, tmp, depth - 1, cache + node->length, &score, &length, &sub, owner);
            if (err < 0) return err;
            length += node->length;
            /* 64-bit scratch: a DImode copy is not put in the int sum's cse class, so the
               compares keep their own register (retail's daddu a2,a1). */
            long m = length;
            score += node->score;
            if (best == 0) {
                *outLength = length;
                best = node;
                *outScore = score;
            } else if (*outLength < m) {
                *outLength = length;
                best = node;
                *outScore = score;
            } else if (m == *outLength && *outScore < score) {
                *outLength = length;
                best = node;
                *outScore = score;
            }
        }
    }
    *out = best;
    return 0;
}
}
