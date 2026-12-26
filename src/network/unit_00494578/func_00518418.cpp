#include "stream_record.h"
static inline int distance(char *end,char *start) { return end-start; }
struct Packet { unsigned char id,a,b,c,d,pad; short x,y,n; };
extern "C" StreamRecord *func_00515EE8(unsigned int) throw();
extern "C" int func_00538710(void *,int *);
extern "C" int func_00538418(void *,int);
extern "C" int func_00538630(void *,unsigned char **);
extern "C" void *func_005A4724(void *,const void *,unsigned);
extern "C" int func_00518418(char *out,int id,int n) {
 struct Packet pkt;
 StreamRecord *p;
 int result=0;
 int flag;
 unsigned char *data;
 data=0;
 flag=0;
 if(!out) return result;
 if(n<=0) return result;
 p=func_00515EE8(id);
 if(!p) return 0;
 pkt.id=id;
 pkt.a=p->viaHost;
 pkt.b=p->type;
 pkt.c=p->attribute1;
 pkt.d=p->buffered;
 pkt.x=distance(p->end,p->base);
 pkt.y=distance(p->cursor,p->base);
 pkt.n=n;
 func_005A4724(out,&pkt,12);
 if(func_00538710(&p->stream,&flag)!=0) return 0;
 if(flag) {
  if(func_00538418(&p->stream,1)!=0) return 0;
  func_005A4724(p->base,p->stream.data,p->stream.capacity);
 }
 if(func_00538630(&p->stream,&data)!=0) return 0;
 func_005A4724(out+12,data,n);
 return n+12;
}
