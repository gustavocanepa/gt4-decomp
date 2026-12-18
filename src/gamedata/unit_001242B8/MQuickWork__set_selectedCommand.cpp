struct Rep{int len,cap,ref,sel;};struct Str{char*p;};
extern char D_0068DEA8[];
extern "C" void mQuickWork__initHandleFromCast(void*,void*);
extern "C" void mQuickWorkHandle__destroy(void*,int);
extern "C" void hString__initHandleFromCast(void*,void*);
extern "C" void hStringHandle__destroy(void*,int);
extern "C" Str*adhoc__add0x10ToInput_00314920(int);
extern "C" void func_001279E8(void*,const char*);
static inline const char*c_str(Str*s){int len=((Rep*)s->p)[-1].len;if(len==0)return D_0068DEA8;s->p[len]=0;return s->p;}
extern "C" void MQuickWork__set_selectedCommand(void*,void*arg1,int,void*args){
  int buf0[4],buf1[4];int*ps;int self;
  mQuickWork__initHandleFromCast(buf0,arg1);
  ps=buf1;
  hString__initHandleFromCast(ps,args);
  self=buf0[0];
  func_001279E8((void*)self,c_str(adhoc__add0x10ToInput_00314920(*ps)));
  hStringHandle__destroy(ps,2);
  mQuickWorkHandle__destroy(buf0,2);
}
