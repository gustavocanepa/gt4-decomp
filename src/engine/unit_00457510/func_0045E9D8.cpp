/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "car_collision.h"
using namespace CarCollision;
/* Original loop base is eight bytes before the current vertex. */
struct ContactView { char preceding[8]; Vertex vertex; };
static inline void scale(Vec2 *p,float f){p->x*=f;p->y*=f;}
static inline void add(Vec2 *p,Vec2 *v){float x=p->x+v->x;float y=p->y+v->y;p->x=x;p->y=y;}
static inline void sub(Vec2 *p,Vec2 *v){p->x-=v->x;p->y-=v->y;}
static inline float dot(Vec2 *a,Vec2 *b){return a->x*b->x+a->y*b->y;}
static inline float cross(Vec2 *a,Vec2 *b){return a->x*b->y-a->y*b->x;}
extern "C" void func_0045E9D8(Body *self){
 Vec2 off,edge;
 if(self->active){
 for(int i=0;i<8;i++){
 ContactView *c=(ContactView *)((char *)self+i*0x44);
 int flags=c->vertex.flags;
 if(flags&2){
 Body *other=&self->bodies[c->vertex.carIndex];
 int index=c->vertex.edgeIndex;
 Vec2 *a=&other->vertices[index].world;
 Vec2 *b=&other->vertices[(index+1)&7].world;
 float ox=c->vertex.world.x-a->x,oy=c->vertex.world.y-a->y;off.x=ox;off.y=oy;
 Vec2 *pe=&edge;
 float xx=b->x-a->x,yy=b->y-a->y;
 pe->x=xx;edge.y=yy;

 float inv=1.0f/dot(&edge,&edge);
 float t=dot(&off,&edge)*inv;
 if(t<0.0f || t>1.0f){c->vertex.flags=flags&~2;}
 else {
 if(cross(&off,&edge)>0.0f){c->vertex.flags=flags&~2;}
 else {Vec2 delta; Vec2 *d=&delta;float dx=edge.x*t-off.x,dy=edge.y*t-off.y;d->x=dx;delta.y=dy;d->x*=0.5f;delta.y*=0.5f;add(&self->position,d);sub(&other->position,d);}
 Vec2 *velocity=&self->velocity; Vec2 delta=*velocity; Vec2 *d=&delta;
 Vec2 *ov=&other->velocity;d->x-=ov->x;delta.y-=ov->y;
 float dx=d->x,dy=delta.y;
 float ex=pe->x,ey=edge.y;
 if(dx*ey-dy*ex<0.0f){
 float u=(dx*ex+dy*ey)*inv;
 pe->x*=u;edge.y*=u;pe->x-=d->x;edge.y-=delta.y;pe->x*=0.5f;edge.y*=0.5f;float vx=velocity->x+pe->x,vy=velocity->y+edge.y;velocity->x=vx;velocity->y=vy;ov->x-=pe->x;ov->y-=edge.y;
 }
 }
 }
 }
 }
}
