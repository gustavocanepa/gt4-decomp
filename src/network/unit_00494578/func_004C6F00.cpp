/* compiler: ee-gcc2.96-nogcse */
#include "conversion_candidate.h"

extern "C" {
void func_004C8C38(ConversionContext *,void *);
int func_004C8ED0(unsigned short *);
void func_004C9428(unsigned *,unsigned *,unsigned *);
}
extern "C" int func_004C6F00(ConversionContext *ctx,unsigned short *text,unsigned *values,unsigned *initial,Candidate **out,Entry *last) {
 unsigned allowed[10];
 Candidate *head;
 Run *list;
 head=0;
 int err=func_004C7B38(ctx,text,initial,0,&head,last);
 if(err<0) {func_004C8B50(ctx,head);return err;}
 err=func_004C0D00(ctx,text,initial,&list);
 if(err<0) {func_004C8BB0(ctx,list);func_004C8B50(ctx,head);return err;}
 func_004C8ED0(text);
 Run *run=list;
 while(run) {
 Prefix *prefix=run->u.prefix;
 func_004C9428(allowed,values,prefix->allowed);
 err=func_004C7B38(ctx,text+run->length,allowed,prefix,&head,last);
 if(err<0) {func_004C8B50(ctx,head);func_004C8BB0(ctx,list);return err;}
 list=run->next;
 func_004C8C38(ctx,prefix);
 func_004C8C38(ctx,run);
 run=list;
 }
 Candidate *first=head;
 Candidate *saved=first;
 Candidate *cur=first->next;
 int rank=first->rank;
 if(cur) {
 do {
 int v=cur->rank;
 cur=cur->next;
 rank=rank<v?v:rank;
 } while(cur);
 }
 if(rank<0) rank=(short)(rank*2); else rank=(short)(rank/2);
 Candidate *prev=0;
 cur=saved;
 if(cur) {
 do {
 Candidate *next=cur->next;
 if(cur->rank<rank) {
 if(!prev) head=next; else prev->next=next;
 if(cur->second)func_004C8C38(ctx,cur->second);
 func_004C8C38(ctx,cur);
 }else prev=cur;
 cur=next;
 } while(cur);
 first=head;
 }
 *out=first;
 return 0;
}
