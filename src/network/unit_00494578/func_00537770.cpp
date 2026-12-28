/* compiler: ee-gcc2.96-as2004 */
#include "sync_entry.h"
typedef unsigned int u32;
typedef SyncPeerAddressBits Addr;
struct Packet { unsigned char kind,id,a,b; unsigned short port; short pad; int x8,xC; };
struct Util { char pad0[0x7c]; int (*format)(char *,Addr); };
extern Util *D_0064B4B0;
extern "C" SyncPeer *func_00535C88(SyncSession *,u32) throw();
extern "C" int func_00536568(int) throw() __attribute__((const));
extern "C" int func_00532588(void *, int, int, int, const void *);
extern "C" void *func_005A48D8(void *,int,u32);
extern "C" int func_00537770(SyncSession *ctx,int unused,int length,void *payload) {
 u32 len=length; Packet *p=(Packet *)payload;
 char name[16]; SyncPeerEvent info; unsigned char msg[4];
 if(!ctx) return 16;
 if(len>=64) return 16;
 SyncPeer *peer=func_00535C88(ctx,p->id);
 if(!peer) return -1;
 if(!peer->word20) return 16;
 SyncPeer *sess=ctx->localPeer;
 if(!sess) return 16;
 int kind=p->kind;
 peer->state=(SyncPeerState)kind;
 peer->word10=p->a;
 peer->word14=p->b;
 peer->port=p->port;
 if(kind==5) D_0064B4B4->f44(ctx,p->id);
 int state;
 if(ctx->onPeer && !peer->informed) {
  D_0064B4B0->format(name,peer->address.value);
  func_005A48D8(&info,0,24);
  int id=p->id;
  SyncPeerState peerKind=peer->state;
  void *user=ctx->peerContext;
  int xC=p->xC;
  info.id=id;
  info.context=user;
  info.wordC=xC;
  info.kind=peerKind;
  info.session=ctx;
  info.name=name;
  ctx->onPeer(&info);
  peer->informed=true;
  state=sess->state;
  if(state==3) {
   int index=ctx->id;
   peer->state=SYNC_PEER_0;
   msg[0]=state;
   msg[1]=func_00536568(index);
   msg[2]=sess->word10;
   msg[3]=sess->word14;
   func_00532588(ctx,p->id,21,4,msg);
   return 16;
  }
 } else state=sess->state;
 if(p->x8) peer->word1C=p->x8;
 switch(state) {
 case 3: D_0064B4B4->f98(ctx,p->id,p->a,p->b); break;
 case 5: if(p->kind==3) D_0064B4B4->fAC(ctx,p->id,p->a,p->b); break;
 case 0: break;
 case 1: break;
 case 2: break;
 case 4: break;
 default: break;
 }
 return 16;
}
