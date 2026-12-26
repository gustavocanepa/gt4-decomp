/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

struct S { char p0[0x98]; int f98; char p9c[0x16c]; int f208,f20c,f210; Thread *f214; };
extern "C" void func_00502490(void *);
extern "C" void func_00574E78(void *);
extern "C" void func_00502380(S *self) {
 if (self->f208 != 0 && self->f214 == 0) {
  self->f20c = 0;
  func_00574E78((char *)self + 0x38);
  self->f98 = 0;
  Thread *thread = func_00578968(ThreadDescriptor(func_00502490, self), StackDescriptor(0, 0x4000).encoded(),
                                 func_00578610(func_00578B50(3, 0)));
  func_005788B8(thread);
  self->f214 = thread;
 }
}
