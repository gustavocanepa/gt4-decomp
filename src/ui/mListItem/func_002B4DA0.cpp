struct Item { int count; void *vt; int object; };
extern "C" {
void mWidgetHandle__destroy(void *,int);
void mWidget__initHandleFromCast(void *,void *);
Item *func_002B49B8(void *,unsigned int) throw();
int mListBox__get_total_item_count(void *) throw();
void func_002B4FD8(void *,int,int,int);
int ui__readWordAt0xBC(void *);
void RefHandle__destroy_00309378(void *,int);
void *func_0030BA08(void *,int);
}
extern "C" int func_002B4DA0(void *self,int index,int arg) {
 int sp[4]; int tmp[4];
 int result=0;
 if(index>=0 && index<mListBox__get_total_item_count(self)) {
  result=func_002B49B8(self,index)->object;
  if(result==0 && arg!=0) {
   int *hold=tmp;
   int object=ui__readWordAt0xBC(self);
   func_0030BA08(hold,object);
   mWidget__initHandleFromCast(sp,hold);
   RefHandle__destroy_00309378(hold,2);
   result=sp[0];
   func_002B4FD8(self,index,arg,result);
   mWidgetHandle__destroy(sp,2);
  }
 }
 return result;
}
