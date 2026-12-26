#include "stream_record.h"
extern "C" int func_005385B0(void*,unsigned*);
extern "C" void*func_005A4724(void*,const void*,unsigned);
extern "C" int func_00538228(void *ring,const char*src,unsigned size){ByteStream *s=(ByteStream *)ring;unsigned avail=0;int result=2;if(s&&src&&size){int r=func_005385B0(s,&avail);if(r)return r;if(avail>=size){unsigned tail=s->capacity-s->tail;if(tail>=size){func_005A4724(s->data+s->tail,src,size);s->used+=size;s->tail+=size;if(s->tail==s->capacity)s->tail=0;}else{size-=tail;func_005A4724(s->data+s->tail,src,tail);s->used+=tail;func_005A4724(s->data,src+tail,size);unsigned total=s->used;s->tail=size;s->used=total+size;}result=0;}else result=200;}return result;}
