struct Field{char pad[0x28];signed char flag;};
struct Owner{char pad[0x10];int p;};
extern "C" void mGame__initHandleFromCast(void*,void*);
extern "C" void mGameHandle__destroy(void*,int);
extern "C" void adhoc__boxInt(void*,int);
extern "C" void HInt__dtor(void*,int);
extern "C" void RefCounter__retain(int);
extern "C" void RefCounter__release(int);
extern "C" void MGame__isSuspended(int*out,void *arg1,int,void*){int buf[4];int nv,old;int p;mGame__initHandleFromCast(buf,arg1);p=*(int*)((char*)buf[0]+0x10)+0x38BF8;mGameHandle__destroy(buf,2);adhoc__boxInt(buf,((Field*)p)->flag!=0);if(out!=buf){nv=buf[0];if(nv)RefCounter__retain(nv);old=*out;if(old)RefCounter__release(old);*out=nv;}HInt__dtor(buf,2);}
