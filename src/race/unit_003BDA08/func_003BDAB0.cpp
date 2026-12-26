struct Pair { int a,b; };
struct Obj { Pair items[18]; };
extern int D_0062023C;
extern "C" unsigned int func_005724B0(void *, unsigned int, unsigned int);
struct Heap;
extern "C" void *func_005725A8(Heap *heap, unsigned size, unsigned align);
extern "C" void func_003BDAB0(char *o,unsigned int start,unsigned int size) {
 int off=0x80;
 char *second=o+4;
 func_005724B0(o,start,size);
 for (int i=0;i<2;i++,off+=8) {
 *(int *)(o+off)=(int)func_005725A8((Heap *)o,D_0062023C,0x10);
 *(int *)(second+off)=(int)func_005725A8((Heap *)o,0x53d0,0x10);
 }
}
