#include "types.h"
struct Input;
extern float race__readFloatAt0x34Via0x0_00385768(Input*);
extern float race__readFloatAt0x24Via0x0_00385728(Input*);
extern float race__readFloatAt0x20Via0x0_00385718(Input*);
extern float race__readFloatAt0x14Via0x0_003856D8(Input*);
extern float race__readFloatAt0xD8Via0x0(Input*);
extern float race__readFloatAt0xC8Via0x0(Input*);
#define F(p,n) (*(float*)((u8*)(p)+(n)))
#define I(p,n) (*(int*)((u8*)(p)+(n)))
inline float maxf(float x,float y){float r;asm("max.s %0,%1,%2":"=f"(r):"f"(x),"f"(y));return r;}
inline float minf(float x,float y){float r;asm("min.s %0,%1,%2":"=f"(r):"f"(x),"f"(y));return r;}
extern "C" void func_003B1DB0(int mode,void*out,Input*input){
 F(out,4)=race__readFloatAt0x34Via0x0_00385768(input);I(out,0)=1;
 if(mode==3){float v=race__readFloatAt0x24Via0x0_00385728(input);F(out,12)=0;F(out,16)=v;}
 else if(mode==4){F(out,16)=0;F(out,12)=race__readFloatAt0x24Via0x0_00385728(input);}
 else if(mode==5){F(out,16)=0;F(out,12)=race__readFloatAt0x24Via0x0_00385728(input);}
 else{F(out,16)=race__readFloatAt0x20Via0x0_00385718(input)*3.14f*.0625f;F(out,12)=race__readFloatAt0x24Via0x0_00385728(input)*3.14f*.0625f;}
 if(mode==1){
  F(out,88)=race__readFloatAt0x14Via0x0_003856D8(input);F(out,92)=race__readFloatAt0x14Via0x0_003856D8(input);
  float angle=F(out,4);
  if(angle<0)F(out,88)*=1-minf(maxf(-angle/1.5707963f,0),1)*.5f;
  else F(out,92)*=1-minf(maxf(angle/1.5707963f,0),1)*.5f;
  I(out,84)=1;
 }else if(mode==3){F(out,88)=race__readFloatAt0xD8Via0x0(input);F(out,92)=race__readFloatAt0xC8Via0x0(input);I(out,84)=1;}
 else I(out,84)=0;
}
