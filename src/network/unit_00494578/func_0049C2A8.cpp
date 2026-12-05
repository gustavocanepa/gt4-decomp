/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spr.h"
typedef unsigned int u128 __attribute__((mode(TI)));
struct State {
 unsigned char flag; char p1[2]; unsigned char mode;
 char p4[0x10]; int count; int x; char p1c[4]; float value;
 char p24[0x1c]; int color; char p44[6]; unsigned short flags;
 char p4c[0x18c]; unsigned long a; char p1e0[8]; unsigned long b;
 char p1f0[8]; unsigned *cursor; char p1fc[0xa24]; int colors[2]; char pc28[0x400]; int frame;
};
extern "C" void func_0049C140(State *);
extern "C" void func_0049E480(State *);
extern "C" void func_0049E548(State *, int, float);
extern "C" void func_0049E5F8(State *, int);
static inline State *get(State *const &p) { return p; }
extern "C" void func_0049C2A8(unsigned va, unsigned vb, unsigned vc, int num, int cnt) {
 State *s=(State *)spr_base();
 int extra=0; int qw;
 int total=num*3;
 unsigned *p=s->cursor;
 __asm__ volatile("pref 0, 0x40(%0)" : : "r"(p) : "$1");
 unsigned mask=0xfffffff;
 int np=(total+3)&~3;
 s->frame++;
 qw=(np*2)>>2;
 p[0]=qw|0x30000000;
 p[1]=va&mask;
 p[2]=0;
 p[3]=(np<<16)|0x6400c000;
 p+=4;
 p[0]=0x10000002; p[1]=0; p[2]=0x01000400; p[3]=0x30000000;
 p[4]=0; p[5]=0; p[6]=0; p[7]=0;
 p[8]=0x20000000; p[9]=0x5f5f5f5f; p[10]=(np<<16)|0x7c00c000; p[11]=0x01000404;
 p+=12;
 s->color=0x5f5f5f5f;
 if(vc) {
  int m=(total+1)&~1;
  qw=m>>1; p[0]=qw|0x30000000; p[1]=vc&mask; p[2]=0; p[3]=(m<<16)|0x6400c040;
  p+=4;
 } else if(s->flags&0x10) extra=1;
 if(vb) {
  qw=np>>2; p[0]=qw|0x30000000; p[1]=vb&0xfffffff; p[2]=0; p[3]=(np<<16)|0x6e00c080;
  p+=4;
 } else if(!extra && cnt>0) {
  int color;
  if(vc) color=s->colors[1]; else color=s->colors[0];
  p[1]=0; p[0]=0x10000002; p[2]=0x01000400; p[3]=0x30000000;
  u128 rgba;
  __asm__ volatile("pextlb %0, $0, %1" : "=r"(rgba) : "r"(color) : "memory");
  __asm__ volatile("pextlh %0, $0, %1" : "=r"(rgba) : "r"(rgba) : "memory");
  *(u128 *)(p+4)=rgba;
  p[8]=0x20000000; p[9]=0x55555555; p[10]=(np<<16)|0x7c00c080; p[11]=0x01000404;
  p+=12;
  s->color=0x55555555;
 }
 s->cursor=p;
 __asm__ volatile("pref 0, 0x40(%0)" : : "r"(p));
 if(s->flag) func_0049E480(s);
 int n=s->count;
 if(!s->mode || s->value!=0.0f) {
  --n;
  func_0049E548(s,0xc1,0.0f);
  s->mode=1;
 }
 if(s->a & s->b) {
  func_0049E5F8(s,0xd9);
  n-=5;
 }
 if(extra) {
  if(cnt>0) func_0049C140(s);
  n+=0x3c;
 }
 unsigned f=s->flags | 4;
 int total2=num*3;
 unsigned *q=s->cursor; unsigned *start=q;
 __asm__ volatile("pref 0, 0x40(%0)" : : "r"(q));
 ++q; *q++=0;
 if(s->color!=0x3f3f3f3f) {
  *q++=0x20000000; *q++=0x3f3f3f3f;
  s->color=0x3f3f3f3f;
 }
 *q++=((num+1)<<16)|0x7200c040;
 unsigned char *b=(unsigned char *)q;
 *b++=num;
 for(int i=0;i<num;i++) *b++=3;
 q=(unsigned *)(((unsigned)b+3)&~3);
 *q++=0x6801c0c0;
 *q++=total2|0x8000;
 *q++=(f<<15)|0x30004000;
 *q++=0x412;
 *q++=s->x|0x04000000;
 *q++=n|0x14000000;
 while((unsigned)q&15) *q++=0;
 *start=(((unsigned)((char *)q-(char *)start)>>4)-1)|0x10000000;
 s->cursor=q;
}
