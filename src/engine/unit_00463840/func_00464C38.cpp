typedef unsigned char u8;
struct Sub { char pad[0x467]; u8 unk467; };
extern void func_00464C38(void *self, int mode)
{
  struct Sub *state = (struct Sub *) (((char *) self) + 0x104);
  char *block14 = ((char *) self) + 0x14;
  u8 oldMode = state->unk467;
  state->unk467 = (u8) mode;
  if (mode == 6 || (mode < 7 && (mode == 5 && oldMode != 4))) *((u8 *) (block14 + 0x52)) = 0x78;
}
