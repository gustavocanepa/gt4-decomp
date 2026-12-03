typedef struct Name { int d[25]; } Name;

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
    char pad7C[0x80];
    short len;
    char text[100];
} Packet;

typedef struct Item {
    Name name;
    int x64;
    int x68;
    int x6c;
    char s70[100];
    char sD4[100];
    char s138[16];
    char s148[16];
    char *p158;
    int x15c;
    int x160;
    int x164;
    int x168;
} Item;

typedef struct Query {
    Name name;
    short len;
    char pad[10];
} Query;

typedef struct Result {
    int list;
    unsigned count;
    unsigned seq;
    int pad;
} Result;

extern unsigned D_0064A25C;
extern int D_0064A260;
extern Item **D_0064A264;
extern unsigned D_0064A268;
extern unsigned D_0064A26C;
extern int D_0064A270;
extern void (*D_0064A2E4)(int, Result *, int);
extern char D_006C1590[];
extern char D_006C15A0[];
extern char D_006C15C8[];

void *memcpy(void *, const void *, unsigned);
unsigned func_0057F260(const void *);
char *func_005A6AB0(char *, const char *, unsigned);
int func_0050A1C0(Item **);
int func_0050A210(Item **);
int func_0050A560(Item ***, unsigned);
int func_0050A5A0(Item ***, unsigned);
int func_0050A5D8(Item ***);
int func_0050FB78(void);
int func_0050FC90(Item *);
int func_0050FCE8(Query *, Item **);

void func_00508F90(Packet *p)
{
    Result res;
    Query q;
    int addr = 0;
    Item *blk;
    int err = p->error;

    res.list = 0;
    res.count = 0;
    memcpy(&addr, p->addr, 4);
    if (err != 0) {
        D_0064A260 = 4;
        if (D_0064A2E4 != 0) D_0064A2E4(err, &res, addr);
        return;
    }
    D_0064A25C = p->seq;
    if (p->type == 8) {
        if (D_0064A2E4 != 0) D_0064A2E4(3, &res, addr);
        return;
    }
    if (D_0064A270 == 1) {
        if (D_0064A264 != 0) {
            if (D_0064A268 < p->index + 1) {
                func_0050A5D8(&D_0064A264);
                D_0064A268 = 0;
            } else {
                func_0050A5A0(&D_0064A264, D_0064A268);
            }
        } else if (func_0050A560(&D_0064A264, p->index + 1) == -4) {
            err = 4;
            D_0064A268 = 0;
            D_0064A270 = 4;
        } else {
            D_0064A268 = p->index + 1;
            D_0064A270 = 2;
        }
        D_0064A26C = 0;
    }
    blk = 0;
    q.name = p->name;
    q.len = func_0057F260(&p->name);
    if (func_0050FCE8(&q, &blk) != 0) {
        blk = 0;
        if (func_0050A1C0(&blk) == 0) {
            blk->name = p->name;
            if (func_0050FC90(blk) != 0) func_0050A210(&blk);
        }
    }
    if (blk != 0) {
        blk->x64 = 0;
        blk->x68 = 0;
        blk->x6c = 0;
        func_005A6AB0(blk->s70, (char *)&p->name, 0x63);
        func_005A6AB0(blk->sD4, D_006C15C8, 0x63);
        func_005A6AB0(blk->s138, D_006C1590, 0xF);
        func_005A6AB0(blk->s148, D_006C15A0, 0xF);
        func_005A6AB0(blk->p158, p->text, 0x63);
        blk->x15c = p->len;
        blk->x160 = 0;
        blk->x164 = 0;
        blk->x168 = 0;
        if (D_0064A26C < D_0064A268) {
            D_0064A264[D_0064A26C++] = blk;
        }
    }
    if (p->index == 0) {
        func_0050FB78();
        res.list = (int)D_0064A264;
        res.count = D_0064A26C;
        res.seq = D_0064A25C;
        D_0064A270 = 3;
    }
    if (D_0064A270 == 3 || D_0064A270 == 4) {
        if (D_0064A2E4 != 0) D_0064A2E4(err, &res, addr);
    }
}
