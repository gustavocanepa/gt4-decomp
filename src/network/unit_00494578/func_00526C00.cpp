/* Points slot `slot` of the entry named by the key at its record, counts the use, and
   (when func_00528600 returns 0) sends a 4-byte message 7 with the entry index through
   func_00527488. Twin of func_00526D28 (prefix) plus the Request::add tail of func_00525190. */
struct Key { unsigned char a, b, index, d; };
struct Rec { char pad[0x44]; };
struct Entry { Rec **items; char pad[0xC]; int uses; char pad2[4]; };
struct Obj { char p[0x84]; Rec *recs; Entry *entries; };
struct Message { unsigned short code; unsigned char index; unsigned char pad; };
struct Part { void *ptr; int len; };
struct Request {
 Part parts[8]; int size, count;

 void add(void * const p,const int n) { parts[count].ptr=p; parts[count].len=n; size+=n; ++count; }
};
extern "C" void func_00523D48(Obj*,unsigned short*);
extern "C" int func_00528600(Obj*,Entry*,unsigned short);
extern "C" int func_00525648(int,int);
extern "C" int func_00527488(Obj*,Rec*,int,Request*);
extern "C" int func_00526C00(Obj *o, unsigned short slot, Key *kp) {
 Key k=*kp;
 Message msg;
 Request req;
 unsigned short cur;
 func_00523D48(o,&cur);
 if (o->entries) {
  Entry *e=(Entry *)(k.index*0x18+(int)o->entries);
  Rec **values=e->items;
  if (values[cur]) {
   Rec *records=o->recs;
   int n=e->uses;
   values[slot]=records+slot;
   n++;
   e->uses=n;
   int r=func_00528600(o,e,cur);
   if (r) return r;
   msg.code=func_00525648(7,4);
   msg.index=k.index;
   req.count=0; req.size=0;
   req.add(&msg,4);
   r=func_00527488(o,&o->recs[slot],0xf000,&req);
   if (r) return r;
  }
 }
 return 0;
}
