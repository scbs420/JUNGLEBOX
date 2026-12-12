/* SPDX-License-Identifier: MPL-2.0 */
#ifndef JUNGLE_DRUMS_H
#define JUNGLE_DRUMS_H
#include <stdint.h>
enum { JB_KICK=1, JB_SNARE=2, JB_CLOSED=4, JB_OPEN=8 };
typedef struct { float kick,snare,closed,open,phase,low; uint32_t rng; } jb_drums_t;
static inline void jb_drums_hit(jb_drums_t *d,unsigned mask){
 if(mask&JB_KICK){d->kick=1;d->phase=0;}
 if(mask&JB_SNARE)d->snare=1;
 if(mask&JB_OPEN)d->open=1;
 if(mask&JB_CLOSED){d->closed=1;d->open=0;}
}
static inline float jb_drums_sample(jb_drums_t *d){
 uint32_t r=d->rng?d->rng:1u;
 float noise,hp,tri,out;
 r^=r<<13;r^=r>>17;r^=r<<5;d->rng=r;
 noise=(float)(r>>8)*(2.0f/16777216.0f)-1.0f;
 d->low+=(noise-d->low)*0.15f;hp=noise-d->low;
 d->phase+=(45.0f+100.0f*d->kick)/44100.0f;
 if(d->phase>=1)d->phase-=1;
 tri=1-4*(d->phase<0.5f?0.5f-d->phase:d->phase-0.5f);
 out=0.32f*tri*d->kick+0.18f*noise*d->snare+hp*(0.08f*d->closed+0.07f*d->open);
 d->kick*=0.9994f;d->snare*=0.9991f;d->closed*=0.997f;d->open*=0.9997f;
 return out;
}
#endif
