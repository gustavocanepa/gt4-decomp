/* compiler: ee-gcc2.96-no-strict-aliasing */
struct S { char pad[0xc0]; int cols; };
struct Size { char pad[8]; float w, h; };
extern "C" void *ui__readWordAt0xA4_00206868(void*);
extern "C" int func_002073D8(void*,void*);
extern "C" void func_00263B80(void*,float*,float*);
extern "C" int ui__testBit3At0x9C(void*);
extern "C" int ui__testBit4At0x9C(void*);
extern "C" void *ui__readWordAt0x5C_0025C300(void*);
extern "C" float ui__readFloatAt0xB0(void*);
extern "C" float ui__readFloatAt0xB4_00200EB8(void*);
extern "C" float ui__readFloatAt0xB8_00200EC8(void*);
extern "C" float ui__readFloatAt0xBC(void*);
extern "C" void mWidget__getWindowSize(void*,float*,float*);
extern "C" Size *ui__add0x44ToInput_0025BF60(void*);
extern "C" float ui__readFloatAt0xC4_002B8590(void*);
extern "C" float ui__readFloatAt0xC8_002B85A0(void*);
extern "C" void func_00263C40(void*);
extern "C" int ui__testBit5At0x9C(void*);
extern "C" int ui__testBit6At0x9C(void*);
extern "C" int ui__testBit2At0x9C(void*);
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
 void *child=ui__readWordAt0xA4_00206868(self);
 int nc=0;
 int nr=0;
 int col=0;
 for(;child;child=ui__readWordAt0x5C_0025C300(child)) {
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
   if(ui__testBit3At0x9C(child)) colE[col]=1;
   if(w>rowH[rows]) rowH[rows]=w;
   if(ui__testBit4At0x9C(child)) rowE[rows]=1;
   col++;
  }
 }
 if(col==self->cols) rows++;
 int i;
 for(i=0;i<col;i++) if(colE[i]) nc++;
 for(i=0;i<rows;i++) if(rowE[i]) nr++;
 float extraW=0.0f;
 float l=ui__readFloatAt0xB0(self);
 float r=ui__readFloatAt0xB4_00200EB8(self);
 float t=ui__readFloatAt0xB8_00200EC8(self);
 ui__readFloatAt0xBC(self);
 mWidget__getWindowSize(self,&w,&h);
 Size *m=ui__add0x44ToInput_0025BF60(self);
 if(nc>0) extraW=(w-m->w)/(float)nc;
 float extraH=0.0f;
 if(nr>0) extraH=(h-m->h)/(float)nr;
 float hs;
 if(col>=2) hs=ui__readFloatAt0xC4_002B8590(self); else hs=0.0f;
 float vs;
 if(rows>=2) vs=ui__readFloatAt0xC8_002B85A0(self); else vs=0.0f;
 float top=t;
 float left=l;
 float right=w-r;
 child=ui__readWordAt0xA4_00206868(self);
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
     if(ui__testBit5At0x9C(child)) w=cw; else dx=(cw-w)*0.5f;
    }
    if(rowE[row]) {
     rh=rowH[row]+extraH;
     if(ui__testBit6At0x9C(child)) h=rh; else dy=(rh-h)*0.5f;
    }
    if(ui__testBit2At0x9C(child)) {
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
   child=ui__readWordAt0x5C_0025C300(child);
  } while(child);
 }
}
