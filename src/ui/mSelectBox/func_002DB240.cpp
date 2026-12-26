/* compiler: ee-gcc2.96-nogcse */
#include "selection_range.h"
struct SelectBoxRangeOwner { char pad[0xBC]; SelectionRange reader; char pad2[0x20]; char *flags; };
extern "C" bool func_0057CF10(SelectionRange *,int);
extern "C" void func_0057CE40(SelectionRange *,int);
extern "C" int func_002DB148(SelectBoxRangeOwner *) throw();
extern "C" bool func_002DB240(SelectBoxRangeOwner *self,int arg1) {
 SelectionRange *r = &self->reader;
 int old = r->cur;
 bool result = func_0057CF10(r,-arg1);
 char *flags = self->flags;
 if (flags) {
  int i = r->cur;
  while (flags[i]) {
   --i;
   if (i < r->min) { func_0057CE40(r, old); return false; }
  }
  func_0057CE40(r, i);
 }
 func_002DB148(self);
 return result;
}
