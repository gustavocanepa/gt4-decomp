/* compiler: ee-gcc2.96-nogcse */
struct Range { int cur, min, max; bool repeat, outside; };
struct S { char pad[0xBC]; Range reader; char pad2[0x20]; char *flags; };
extern "C" bool func_0057CF10(Range *, int);
extern "C" void func_0057CE40(Range *,int);
extern "C" int func_002DB148(S *) throw();
extern "C" bool func_002DB188(S *self, int step) {
 Range *r = &self->reader;
 int old = r->cur;
 bool result = func_0057CF10(r, step);
 char *flags = self->flags;
 if (flags) {
  int i = r->cur;
  while (flags[i]) {
   ++i;
   if (i >= r->max) { func_0057CE40(r, old); return false; }
  }
  func_0057CE40(r, i);
 }
 func_002DB148(self);
 return result;
}
