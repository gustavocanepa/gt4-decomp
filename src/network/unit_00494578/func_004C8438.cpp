/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"

extern unsigned char D_006B9C10[];
extern "C" {
int func_004C57A8(unsigned short *,int) throw();
Candidate *func_004C8C20(ConversionContext *,int);
void func_004C8C38(ConversionContext *,Candidate *);
int func_004C8ED0(unsigned short *);
int func_004C9580(unsigned *,int);
}
static inline Candidate *next_node(Candidate *p) { return p->next; }
extern "C" int func_004C8438(ConversionContext *ctx, Candidate **list, unsigned short *str, Prefix *prefix) {
    Candidate *tail = 0;
    Candidate *head = 0;
    if (prefix && func_004C9580(prefix->allowed,8) != 1) return 0;
    int end = func_004C8ED0(str);
    Candidate *first = func_004C8C20(ctx,0x20);
    if (!first) return 0x80000303;
    first->length = end;
    first->prefixLength = 0;
    first->second = 0;
    func_004C2758(1,end,0,&first->entry);
    int start;
    if (!prefix) {
        Candidate *node = func_004C8C20(ctx,0x20);
        if (!node) { func_004C8C38(ctx,first); return 0x80000303; }
        func_004C2758(0,end,0,&node->entry);
        node->length = end;
        node->prefixLength = 0;
        start = 0;
        node->second = 0;
        node->next = *list;
        first->next = node;
    } else {
        first->prefixLength = prefix->length;
        first->length += prefix->length;
        start = prefix->length;
        first->next = *list;
    }
    *list = first;
    int type = func_004C57A8(str,end);
    if (type >= 0) {
        int total = end + start;
        unsigned char *p = D_006B9C10 + type*6;
        for (int i=0; i<6; i++) {
            Candidate *node = func_004C8C20(ctx,0x20);
            if (!node) return 0x80000303;
            int code = *p++;
            func_004C2758(code,end,0,&node->entry);
            node->length = total;
            node->prefixLength = start;
            node->second = 0;
            node->next = 0;
            if (i == 0) { head = node; tail = head; }
            else { tail->next = node; tail = node; }
        }
        if (type == 2) {
            tail = head;
            while (tail->next) { tail = tail->next; }
            tail->next = *list;
            *list = head;
        } else {
            tail = *list;
            Candidate *next = next_node(tail);
            if (next) {
                do { next = next_node(tail); tail = next; } while (next_node(tail));
            }
            tail->next = head;
        }
    }
    return 0;
}
