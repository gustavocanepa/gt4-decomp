/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spark_particle.h"
extern "C" void GT4Model__BinStreamWriter__writeFloat(int,float);
extern "C" void GT4Model__BinStreamWriter__write8(int,int);
extern "C" void GT4Model__BinStreamWriter__write8u(int,int);
static inline const int &minimum(const int &a,const int &b) { return b<a?b:a; }
static inline const int &maximum(const int &a,const int &b) { return a<b?b:a; }
extern "C" void SparkParticle__write(SparkParticle *s,int stream) {
 GT4Model__BinStreamWriter__writeFloat(stream,s->pos.x);
 GT4Model__BinStreamWriter__writeFloat(stream,s->pos.y);
 GT4Model__BinStreamWriter__writeFloat(stream,s->pos.z);
 GT4Model__BinStreamWriter__write8(stream,maximum(minimum((int)(s->vel.x*4.0f),127),-128));
 GT4Model__BinStreamWriter__write8(stream,maximum(minimum((int)(s->vel.y*4.0f),127),-128));
 GT4Model__BinStreamWriter__write8(stream,maximum(minimum((int)(s->vel.z*4.0f),127),-128));
 GT4Model__BinStreamWriter__write8u(stream,maximum(minimum((int)(s->size*256.0f/0x1.47ae14p-6f),255),0));
 GT4Model__BinStreamWriter__write8u(stream,maximum(minimum((int)(s->life*256.0f*0.5f),255),0));
}
