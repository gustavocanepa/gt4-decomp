struct Node { char pad0[8]; struct Node *next; };
struct Obj { char pad0[0x30]; struct Node *head; };
extern void func_00328A00(struct Obj *arg0);
extern void func_00574DA8(void *arg0, int arg1);
extern void free(int arg0);
extern void func_005C1628(int arg0);
 extern void func_00328860(struct Obj *arg0, int arg1)
{
  struct Node *p = arg0->head;
  while (p != 0) { struct Node *dead = p; p = p->next; if (dead != 0) free((int) dead); }
  func_00328A00(arg0);
  func_00574DA8(arg0, 2);
  if (arg1 & 1) { return func_005C1628((int) arg0); }
}
