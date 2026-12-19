/* compiler: ee-gcc2.96-exceptions-as2004 */
/* NOT MATCHING: 3 of 308 instructions differ. Not part of the build. */
/* Builds the 0x1A reply packet for a request packet: walks the incoming entries (0x8001: the peer
 * pair, answered with a 0x70-byte source record built from the config and the current or a new
 * connection; 0x8002: a payload handed to the request), lets the optional reply handler fill a
 * reply and appends it as a 0x8002 entry (at most 300 bytes), stores the total length in the first
 * two bytes and sends the packet. Returns the request packet's length. */
typedef unsigned long U64 __attribute__((aligned(4)));
struct Id {int a,b;};
struct Block {int a[19];};
struct Pair {int a,b;} __attribute__((aligned(8)));
struct EntryHeader {unsigned short type,len;};
struct Request {int a,b,len;void *buf;int data;};
struct Reply {int len;void *ptr;} __attribute__((aligned(8)));
struct Source {int a,b;int h1;int h2;unsigned packed;Block block;int v;Id handle;int tail;};
struct Conn {char p0[0x100];Id *id;char p1[0x4c];int v150;};
struct Config {int a;Block block;char p[0x10];U64 id;int p2;int tail;};
extern Config *D_0064B47C;
extern int (*D_0064B498)(Request*,Reply*);
extern int D_0064B49C;
extern Conn *D_0064B4A0;
extern int D_0064B4A4;
extern "C" int func_00535F28(int,int*);
extern "C" int func_00538F98(unsigned char*,unsigned short*);
extern "C" int func_00538F70(unsigned char*,int);
extern "C" void *func_005A4724(void*,const void*,unsigned);
extern "C" void *func_005A48D8(void*,int,unsigned);
extern "C" void func_00530F98(Id*);
extern "C" Conn *func_00535A18(int);
extern "C" int func_00531D40(int*,Conn*);
extern "C" int func_00531F40(int,U64,int,int,int,unsigned char*);
static inline void *clear_source(Source *s, int v, unsigned n) { return func_005A48D8(s, v, n); }
extern "C" int func_00530630(int a,int b,int c,unsigned char *packet){
 unsigned char out[0x200];unsigned char buf[0x130];Request req;Reply rep;
 EntryHeader hd;Pair pr;Source src;Id h;int flag;
 unsigned char *base=out;unsigned char *o=out;
 flag=0;
 func_005A48D8(&req,0,0x14);
 rep=Reply();
 if(func_00535F28(0,&flag))return *(unsigned short*)packet;
 if(D_0064B4A0==0 && flag==0)return *(unsigned short*)packet;
 unsigned char *p=packet+2;
 o+=2;
 while(p-packet<*(unsigned short*)packet){
  unsigned char *old=p;p+=2;func_00538F98(old,&hd.type);
  old=p;p+=2;func_00538F98(old,&hd.len);
  switch(hd.type){
  case 0x8001:{
   pr=Pair();
   unsigned short n=8;if(hd.len<8U)n=hd.len;
   func_005A4724(&pr,p,n);p+=n;
   if(n<hd.len)p+=hd.len-n;
   req.a=pr.a;req.b=pr.b;
   Conn *conn;
   clear_source(&src,0,0x70);
   int group=D_0064B47C->a;src.a=1;src.b=group;src.packed=0x208008C;src.block=D_0064B47C->block;
   src.v=2;
   if(D_0064B4A0){
    src.handle=*D_0064B4A0->id;
    src.tail=D_0064B4A4;
    conn=D_0064B4A0;
   }else{
    func_00530F98(&h);
    src.handle=h;
    src.tail=D_0064B47C->tail;
    conn=func_00535A18(0);
    if(conn==0)return *(unsigned short*)packet;
   }
   func_00531D40(&src.h1,conn);
   src.h2=conn->v150;
   old=o;o+=2;func_00538F70(old,0x8001);
   old=o;o+=2;func_00538F70(old,0x70);
   *(Source*)o=src;o+=0x70;
   break;
  }
  case 0x8002:
   func_005A4724(buf,p,hd.len);req.len=hd.len;req.buf=buf;p+=hd.len;break;
  }
 }
 if(D_0064B498){
  req.data=D_0064B49C;
  if(D_0064B498(&req,&rep)==0)return *(unsigned short*)packet;
  if(rep.len>0){
   if(rep.len>300)return *(unsigned short*)packet;
   unsigned char *q=o;o+=2;func_00538F70(q,0x8002);
   q=o;o+=2;func_00538F70(q,(unsigned short)rep.len);
   func_005A4724(o,rep.ptr,rep.len);
   o+=rep.len;
  }
 }
 unsigned short total=o-base;
 func_00531F40(0,D_0064B47C->id,0,0x1A,*(unsigned short*)base=total,base);
 return *(unsigned short*)packet;
}
