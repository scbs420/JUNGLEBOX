/* SPDX-License-Identifier: MPL-2.0 */
#ifndef JUNGLE_ATMOS_H
#define JUNGLE_ATMOS_H
#include <stdint.h>
typedef struct {uint32_t rng;float env,target,low,slow,phase;} jb_atmos_t;
static inline void jb_atmos_hit(jb_atmos_t *a,float velocity){
 a->target=velocity>=0 && velocity<=1?velocity:0;
}
static inline float jb_atmos_sample(jb_atmos_t *a){
 uint32_t r=a->rng?a->rng:1u;
 r^=r<<13;r^=r>>17;r^=r<<5;a->rng=r;
 float n=(float)(r>>8)*(2.0f/16777216.0f)-1.0f;
 a->phase+=0.000007f;if(a->phase>=1)a->phase-=1;
 float mod=1-2*(a->phase<0.5f?0.5f-a->phase:a->phase-0.5f);
 a->low+=(n-a->low)*(0.008f+0.04f*mod);
 a->slow+=(a->low-a->slow)*0.001f;
 a->env+=(a->target-a->env)*0.00008f;
 a->target*=0.99998f;
 return (a->low-a->slow)*a->env*0.25f;
}
#endif
