/* compiler: ee-gcc2.96-nosched1 */
/* NOT MATCHING: 6 of 35 instructions differ. Not part of the build. */
/* Residue: the vtable lui/addiu comes out in v0 right after `sw a`; retail has it in a0 after `sw b`, which needs a
 * scheduling barrier between those stores. Also an addu/subu swap in the two multiply chains. ~65k store-order and
 * local-placement variants under both nosched1 profiles did not go below 6. */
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
    o->a = &D_0064C728[idx];
    o->b = &D_006551B8[idx];
    o->m10 = 0;
    o->vt = D_00689C38;
    o->mC = 0;
}
