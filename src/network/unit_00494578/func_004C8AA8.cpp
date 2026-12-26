/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "conversion_candidate.h"
extern "C" void func_004C8AA8(ConversionContext *self,Candidate **p,int n) {
 if(p) {
  Candidate **base=p;
  while(n--) {
   func_004C8B50(self,*p++);
  }
  return func_004C8C38(self,base);
 }
}
