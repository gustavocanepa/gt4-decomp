/* compiler: ee-gcc2.96-no-strict-aliasing */
struct S { char pad[0xc0]; int cols; };
struct Size { char pad[8]; float w, h; };
extern "C" void *func_00206868(void*);
extern "C" int func_002073D8(void*,void*);
extern "C" void func_00263B80(void*,float*,float*);
extern "C" int func_00266368(void*);
extern "C" int func_00266398(void*);
extern "C" void *func_0025C300(void*);
extern "C" float func_00200EA8(void*);
extern "C" float func_00200EB8(void*);
extern "C" float func_00200EC8(void*);
extern "C" float func_00200ED8(void*);
extern "C" void mWidget__getWindowSize(void*,float*,float*);
extern "C" Size *func_0025BF60(void*);
extern "C" float func_002B8590(void*);
extern "C" float func_002B85A0(void*);
extern "C" void func_00263C40(void*);
extern "C" int func_002663C8(void*);
extern "C" int func_002663F8(void*);
extern "C" int func_00266338(void*);
extern "C" void func_0025B538(void*,float,float,float,float);
extern "C" float mWidget__getWindowW(void*);
extern "C" void func_00207378(void*,void*,void*);
extern "C" void mMBox__doRenderChildren(S *self,void *ctx) {
 float colW[100];
 float rowH[100];
 int colE[100];
 int rowE[100];
 float h,w;
 int rows=0;
 rowH[rows]=0.0f;
 rowE[rows]=0;
 void *child=func_00206868(self);
 int nc=0;
 int nr=0;
 int col=0;
 for(;child;child=func_0025C300(child)) {
  if(func_002073D8(self,child)) {
   if(col==self->cols) {
    col=0;
    rows++;
    rowH[rows]=0.0f;
    rowE[rows]=0;
   }
   if(rows==0) {
    colW[col]=0.0f;
    colE[col]=0;
   }
   func_00263B80(child,&h,&w);
   if(colW[col]<h) colW[col]=h;
   if(func_00266368(child)) colE[col]=1;
   if(w>rowH[rows]) rowH[rows]=w;
   if(func_00266398(child)) rowE[rows]=1;
   col++;
  }
 }
 if(col==self->cols) rows++;
 int i;
 for(i=0;i<col;i++) if(colE[i]) nc++;
 for(i=0;i<rows;i++) if(rowE[i]) nr++;
 float extraW=0.0f;
 float l=func_00200EA8(self);
 float r=func_00200EB8(self);
 float t=func_00200EC8(self);
 func_00200ED8(self);
 mWidget__getWindowSize(self,&w,&h);
 Size *m=func_0025BF60(self);
 if(nc>0) extraW=(w-m->w)/(float)nc;
 float extraH=0.0f;
 if(nr>0) extraH=(h-m->h)/(float)nr;
 float hs;
 if(col>=2) hs=func_002B8590(self); else hs=0.0f;
 float vs;
 if(rows>=2) vs=func_002B85A0(self); else vs=0.0f;
 float top=t;
 float left=l;
 float right=w-r;
 child=func_00206868(self);
 int c=0;
 int row=0;
 if(child) {
  do {
   func_00263C40(child);
   if(func_002073D8(self,child)) {
    float dy=0.0f;
    float dx=0.0f;
    mWidget__getWindowSize(child,&w,&h);
    float cw=colW[c];
    float rh=rowH[row];
    if(colE[c]) {
     cw+=extraW;
     if(func_002663C8(child)) w=cw; else dx=(cw-w)*0.5f;
    }
    if(rowE[row]) {
     rh=rowH[row]+extraH;
     if(func_002663F8(child)) h=rh; else dy=(rh-h)*0.5f;
    }
    if(func_00266338(child)) {
     func_0025B538(child,(right-cw)+dx,top+dy,w,h);
     right-=cw+hs;
    } else {
     func_0025B538(child,left+dx,top+dy,w,h);
     left+=cw+hs;
    }
    c++;
    if(c==self->cols) {
     c=0;
     right=mWidget__getWindowW(self)-r;
     left=l;
     row++;
     top+=rh+vs;
    }
   }
   func_00207378(self,ctx,child);
   child=func_0025C300(child);
  } while(child);
 }
}
