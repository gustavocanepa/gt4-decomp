/* NOT MATCHING: 11 of 35 instructions differ. Not part of the build. */
struct A { char x[168]; };
struct B { char x[108]; };
extern struct A D_0064C728[];
extern struct B D_006551B8[];
extern char D_00689C38[];
struct Obj { char *vt; struct A *a; struct B *b; int mC; int m10; };
void func_0055F4B0(struct Obj *);

void func_00564B18(struct Obj *o, int idx)
{
    func_0055F4B0(o);
    o->m10 = 0; /*S*/ /* (0x10) */
    o->a = &D_0064C728[idx]; /*S*/ /* (0x4) */
    o->b = &D_006551B8[idx]; /*S*/ /* (0x8) */
    o->vt = D_00689C38; /*S*/ /* (0x0) */
    o->mC = 0; /*S*/ /* (0xC) */
}
