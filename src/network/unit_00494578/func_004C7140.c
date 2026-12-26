/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"

void *func_004C4070(void *, const void *, unsigned);
void *func_004C8C20(struct ConversionContext *, int);
void func_004C8C38(struct ConversionContext *, void *);

int func_004C7140(struct ConversionContext *context, struct Candidate **head, struct Entry *entry,
                  struct Entry *second, unsigned char *partLengths, unsigned char length, short rank,
                  short score, struct Prefix *prefix, int prefixLength)
{
    int clear = 0;
    struct Candidate *n;

    for (n = *head; n != 0; n = n->next) {
        if (n->length != length) continue;
        if (n->second == 0) {
            if (second != 0) {
                entry = 0;
                break;
            }
        } else {
            clear = second == 0;
        }
        if (!clear) {
            if (n->rank < rank) n->rank = rank;
            if (n->score < score || (n->score == score && prefixLength < n->prefixLength)) {
                func_004C4070(n, entry, 16);
                if (prefix == 0) n->prefixLength = 0;
                else n->prefixLength = prefix->length;
                n->score = score;
                if (second != 0) {
                    if (n->second == 0) {
                        n->second = (struct Entry *)func_004C8C20(context, 16);
                        if (n->second == 0) return CONVERSION_NO_MEMORY;
                    }
                    func_004C4070(n->second, second, 16);
                } else if (n->second != 0) {
                    func_004C8C38(context, n->second);
                    n->second = 0;
                }
                func_004C4070(n, entry, 16);
                if (prefix == 0) n->prefixLength = 0;
                else n->prefixLength = prefix->length;
                n->score = score;
                if (partLengths != 0) {
                    n->firstLength = *partLengths++;
                    n->secondLength = *partLengths;
                } else {
                    n->firstLength = 0;
                    n->secondLength = 0;
                }
            }
        } else {
            if (n->second != 0) {
                func_004C8C38(context, n->second);
                n->second = 0;
                n->firstLength = 0;
                n->secondLength = 0;
            }
            func_004C4070(n, entry, 16);
            if (prefix == 0) n->prefixLength = 0;
            else n->prefixLength = prefix->length;
            n->score = score;
        }
        entry = 0;
        break;
    }
    if (entry != 0) {
        n = (struct Candidate *)func_004C8C20(context, 32);
        if (n == 0) return CONVERSION_NO_MEMORY;
        func_004C4070(n, entry, 16);
        if (second != 0) {
            struct Entry *p = (struct Entry *)func_004C8C20(context, 16);
            n->second = p;
            if (p == 0) {
                func_004C8C38(context, n);
                return CONVERSION_NO_MEMORY;
            }
            func_004C4070(p, second, 16);
        } else {
            n->second = 0;
        }
        if (prefix == 0) n->prefixLength = 0;
        else n->prefixLength = prefix->length;
        n->score = score;
        n->rank = rank;
        n->length = length;
        if (partLengths != 0) {
            n->firstLength = partLengths[0];
            n->secondLength = partLengths[1];
        } else {
            n->firstLength = 0;
            n->secondLength = 0;
        }
        if (*head != 0) n->next = *head;
        else n->next = 0;
        *head = n;
    }
    return 0;
}
