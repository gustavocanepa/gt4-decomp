/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "text_editor.h"
extern "C" void *func_005C15B0(int);
extern "C" char *func_004B9820(char *,const unsigned short *);
extern "C" void func_005C1628(void *) throw();
extern "C" signed char func_004B8550(TextEditor *obj,char *dst) {
 TextEditorGroup *r=&obj->groups[obj->active];
 for (;;) {
  int index=obj->cursor;
  int next;
  if (index<r->count) {
  next = index+1;
  obj->cursor=next;
  TextEditorEntry *e=&r->ents[index];
  if (r->x==2 && e->type==1) continue;
  unsigned short *buf=(unsigned short *)func_005C15B0(obj->n*2);
  int i;
  for (i=0;i<(short)e->end-(short)e->start;i++) {
   buf[i]=r->src[(short)e->start+i];
  }
  buf[(short)e->end-(short)e->start]=0;
  func_004B9820(dst,buf);
  func_005C1628(buf);
  return e->type;
  } else return 0;
 }
 return 0;
}
