/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 6 of 164 instructions differ. Not part of the build. */
/* D100 policy ruling: the start index `first` is reused as the constant 1 stored to 0x30/0x1F/0x25/0x20 (a reused unrelated local, rejected); with literal 1 stores the draft is 40 of 164 (the rules count that figure). */
/* D199 ruling: the D100 literal-1 form (40) still reuses vol for t->b2 and then t->x (a reused unrelated
 * local) and keeps single-use y and b7 block locals; with all three inlined the clean form is 47 of 164
 * (work/r294/1cf0_strict.cpp). The rules count 47. */
typedef int s32; typedef unsigned int u32; typedef long s64; typedef short s16; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
#define F(p,t,o) (*(t*)((char*)(p)+(o)))
struct Request { char p0[0x40]; };
struct Tone { u8 a,b,c,d,flags; char p5[8]; u8 v; char pE[2]; };
struct Track { s8 b0,b1,b2,b3; s8 b4,b5,b6,b7; s8 b8,b9; char pA[2]; int x; int y; u8 *prog; Tone *tones; };
struct Owner { char p0[8]; s64 id; int key; s16 x,y; char p18[12]; int f24; char p28[8]; void *p30; char p34[0x34]; Track tracks[1]; };
extern "C" u32 func_005599D0(void*,Tone*);
extern "C" void func_0055A8B0(Owner*,void*,int,int,int,void*,Tone*);
extern "C" void func_0055CFE8(Request*,s64);
extern "C" void *func_0055D1C0(Request*);
extern "C" void func_0055D5F0(void*,int);
extern "C" void func_0055D630(void*,int);
extern "C" void func_00611CF0(Owner *self,int index,int note,int arg3) {
    Request req;
    Track *t=&self->tracks[index];
    int once=0;
    u8 *prog=t->prog;
    Tone *tone=t->tones;
    int delta,first,last,i;
    void *voice; int vol;
    if(!prog) return;
    if(!t->b2) return;
    if(!t->b3) return;
    if(t->b9) return;
    delta=note-prog[6];
    if(delta<0) return;
    if(prog[0]==0xFF) {
        if(prog[7]<note) return;
        last=delta;
        first=last;
    } else {
        first=0;
        if(prog[0]&0x80) {
            once=1;
            last=prog[0]-0x80;
        } else {
            last=prog[0];
        }
    }
    tone+=first;
    for(i=first;i<=last;i++,tone++) {
        first=1;
        if((note<tone->a || tone->b<note) && prog[0]!=0xFF) continue;
        if(func_005599D0(self->p30,tone)>0x1FFFFF) return;
        func_0055CFE8(&req,self->id);
        voice=func_0055D1C0(&req);
        if(!voice) return;
        F(voice,int,0x30)=first;
        F(voice,int,0x40)=0;
        F(voice,int,0x34)=0;
        vol=t->b2;
        F(voice,u8,0x1f)=first;
        F(voice,int,0x58)=vol;
        F(voice,int,0x5c)=t->b3;
        {
        int y; vol=t->x; y=t->y;
        F(voice,s16,0x64)=vol;
        F(voice,s16,0x66)=y;
        }
        F(voice,int,0x6c)=tone->v;
        F(voice,int,0x70)=t->b4;
        if((tone->flags&128) || t->b8 || self->f24) F(voice,u8,0x25)=first;
        if((tone->flags&32) || (F(t,u32,4)&0xFFFF00)) {func_0055D630(voice,t->b5); func_0055D5F0(voice,t->b6);}
        { int b7=t->b7;
        F(voice,u8,0x20)=first;
        F(voice,int,0x88)=b7; }
        func_0055A8B0(self,voice,index,note,arg3,prog,tone);
        if(!once) return;
    }
}
