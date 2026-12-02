/* Select one of the table entry's two eight-byte strings. If no table exists,
 * return null. If the entry is absent, return the output buffer unchanged. */
struct Entry { char first[8]; char second[8]; };
struct Table { int count; Entry entries[1]; };
struct Obj { char pad[0x54]; Table *table; };
extern "C" int func_00459260(unsigned int,int,int);
extern "C" void func_005A6AB0(void *, const void *, int) throw();
extern "C" char *func_004591C0(Obj *self,char *out,unsigned int kind,int flag,int extra) {
 if(!self->table) return 0;
 {
  int index=func_00459260(kind,flag,extra);
  Table *table=self->table;
  char *src;
  if(index<table->count) {
   src=table->entries[index].first;
   if(!flag) src=table->entries[index].second;
  } else src=0;
  if(src) {
   func_005A6AB0(out,src,8);
   out[8]=0;
  }
  return out;
 }
}
