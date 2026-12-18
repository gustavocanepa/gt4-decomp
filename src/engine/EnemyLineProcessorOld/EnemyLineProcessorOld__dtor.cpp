struct S { char pad[0x18]; int unk18; };
extern void func_005C1628(S *);
extern int EnemyLineProcessorOld__vtable;

void EnemyLineProcessorOld__dtor(S *self, int deleteFlags)
{
  deleteFlags = deleteFlags & 1;
  self->unk18 = (int)&EnemyLineProcessorOld__vtable;
  if (deleteFlags)
  {
    func_005C1628(self);
    return;
  }
}
