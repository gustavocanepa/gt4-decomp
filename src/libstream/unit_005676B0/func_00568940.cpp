#include "libstream/mpeg_macroblock.h"
extern "C" int D_0065534C;
extern "C" int D_00654D7C;
extern "C" int D_00654D74;
extern "C" int D_00654D70;
extern "C" int D_00654DA0;
extern "C" void func_00568A38(int,int,int,int,int,int);
extern "C" void func_00569848(int,int,int,int);
extern "C" int func_00569EB8(int,int,int,int);
extern "C" int func_00568940(MpegMacroblockState *mb,int a1,int a2,int a3){
 int s1 = a2 * 16;
 int s2 = a3 * 16;
 int s4 = 0;
 func_00569848(D_0065534C, D_00654D7C, s1, s2);
 if ((a1 & MACROBLOCK_MOTION_FORWARD) || D_00654DA0 == 2) {
  s4 = 1;
  func_00568A38(D_00654D74, s1, s2, mb->PMV[0][0][0], mb->PMV[0][0][1], 0);
 }
 if (a1 & MACROBLOCK_MOTION_BACKWARD)
  func_00568A38(D_00654D70, s1, s2, mb->PMV[0][1][0], mb->PMV[0][1][1], s4);
 return func_00569EB8(D_0065534C, D_00654D7C, s1, s2);
}
