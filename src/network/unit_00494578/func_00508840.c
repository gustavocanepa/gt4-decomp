/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef struct Name { int d[25]; } Name;
typedef struct Text { char d[100]; } Text;

typedef struct Packet {
    short family;
    char addr[4];
    char pad6[2];
    int error;
    short seq;
    short index;
    int type;
    int flags;
    Name name;
    short len1;
    Text text1;
    char padE2[0x1A];
    short len2;
    Text text2;
    int id;
} Packet;

typedef struct Product {
    Name name;
    char pad64[0x64];
    int id;
    char cc[16], dc[16], ec[16], fc[16];
    int f10c;
    char text[20];
    Text *p124;
    int x128;
    Text *p12c;
    int x130;
} Product;

typedef struct Query {
    Name name;
    short len;
    char pad[10];
} Query;

typedef struct Result {
    Product **list;
    unsigned count;
    unsigned seq;
    int pad;
} Result;

extern unsigned D_0064A228;
extern unsigned D_0064A230;
extern int D_0064A234;
extern Product **D_0064A238;
extern unsigned D_0064A23C;
extern unsigned D_0064A240;
extern int D_0064A244;
extern void (*D_0064A2E0)(int, Result *, int);
extern char D_00853540[];

void *memcpy(void *, const void *, unsigned);
char *strcpy(char *, const char *);
unsigned func_0057F260(const void *);
long func_0050A440(Product **, int, int);
int func_0050A4E8(Product **);
int func_0050A560(Product ***, unsigned);
int func_0050A5A0(Product ***, int);
int func_0050A5D8(Product ***);
int func_0050F488(void);
int func_0050F5A0(Product *);
int func_0050F5E8(Query *, Product **);
void func_0053A860(void *);

void func_00508840(Packet *p)
{
    Result res;
    Query q;
    int addr = 0;
    Product *blk;
    int err = p->error;

    res.list = 0;
    res.count = 0;
    memcpy(&addr, p->addr, 4);
    if (err != 0) {
        D_0064A234 = 4;
        if (D_0064A2E0 != 0) D_0064A2E0(err, &res, addr);
        return;
    }
    D_0064A230 = p->seq;
    if (p->type == 4) {
        if (D_0064A2E0 != 0) {
            if (D_0064A228 >= D_0064A230) {
                func_0053A860(D_00853540);
                D_0064A234 = 5;
            }
            D_0064A2E0(3, &res, addr);
        }
        return;
    }
    if (D_0064A244 == 1) {
        if (D_0064A238 != 0) {
            if (D_0064A23C < p->index + 1) {
                func_0050A5D8(&D_0064A238);
                D_0064A23C = 0;
            } else {
                func_0050A5A0(&D_0064A238, p->index + 1);
            }
        } else if (func_0050A560(&D_0064A238, p->index + 1) == -4) {
            err = 4;
            D_0064A23C = 0;
            D_0064A244 = 4;
        } else {
            D_0064A23C = p->index + 1;
            D_0064A244 = 2;
        }
        D_0064A240 = 0;
    }
    blk = 0;
    q.name = p->name;
    q.len = func_0057F260(&p->name);
    if (func_0050F5E8(&q, &blk) != 0) {
        blk = 0;
        if (func_0050A440(&blk, 100, 100) == 0) {
            blk->name = p->name;
            if (func_0050F5A0(blk) != 0) func_0050A4E8(&blk);
        }
    }
    if (blk != 0) {
        int has = p->flags & 2;
        int flags;
        blk->id = 1;
        if (has) {
            blk->x128 = p->len1;
            *blk->p124 = p->text1;
        } else {
            strcpy((char *)blk->p124, "<NULL>");
        }
        flags = p->flags;
        if (flags & 4) blk->id = p->id;
        else blk->id = 0;
        if (flags & 0x10) {
            blk->x130 = p->len2;
            *blk->p12c = p->text2;
        }
        blk->f10c = 0;
        strcpy(blk->text, "<NULL>");
        strcpy(blk->cc, "00/00/00");
        strcpy(blk->dc, "00:00:00");
        strcpy(blk->ec, "00/00/00");
        strcpy(blk->fc, "00:00:00");
        if (D_0064A240 < D_0064A23C) {
            D_0064A238[D_0064A240++] = blk;
        }
    }
    if (p->index == 0) {
        func_0050F488();
        res.list = D_0064A238;
        res.count = D_0064A240;
        res.seq = D_0064A230;
        D_0064A244 = 3;
    }
    if (D_0064A244 == 3 || D_0064A244 == 4) {
        if (D_0064A2E0 != 0) {
            if (D_0064A228 >= D_0064A230) {
                func_0053A860(D_00853540);
                D_0064A234 = 5;
            }
            D_0064A2E0(err, &res, addr);
        }
    }
}
