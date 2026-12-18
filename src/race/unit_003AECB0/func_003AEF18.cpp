// Reconstructed void rendering contract follows audited concrete direct and virtual callers.
// The spelling of the original stripped return typedef is not claimed.
struct TextureState { char physicalPrefix[32];unsigned long clamp; };
struct Texture { char physicalPrefix[24];TextureState*state; };
extern "C" int pgluCacheTexSetPath3(Texture*);
extern "C" void func_0049CC48(TextureState*);
extern "C" float func_003AFD18(float,float,unsigned);
extern "C" void func_003AF6E0(float,float,float,float,float,float,float,float);
// PLZCW is the EE packed leading-sign-count hardware operation.
inline unsigned leadingSigns(unsigned x){unsigned r;asm("plzcw %0, %1":"=r"(r):"r"(x));return r;}
inline unsigned extentPower(unsigned n){return 1U<<(31^(leadingSigns(n-1)&31));}
// Drawing helpers' incidental results are not consumed by this physical view.
extern "C" void func_003AEF18(Texture*t,float x,float y,unsigned xf,unsigned yf){
 if(t){pgluCacheTexSetPath3(t);func_0049CC48(t->state);
 unsigned long bits=t->state->clamp;unsigned width=(bits>>14&1023)+1;unsigned height=(bits>>34&1023)+1;
 float w=(int)width;float u=(float)width/(float)extentPower(width);
 float h=(int)height;float v=(float)height/(float)extentPower(height);
 float left=func_003AFD18(x,w,xf),top=func_003AFD18(y,h,yf);float right=left+w,bottom=top+h;
 func_003AF6E0(left,top,right,bottom,0,0,u,v);
 }
}
