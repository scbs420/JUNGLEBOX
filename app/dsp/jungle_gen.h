/* SPDX-License-Identifier: MPL-2.0 */
#ifndef JUNGLE_GEN_H
#define JUNGLE_GEN_H
#include <stdint.h>
enum { JG_DRUM, JG_BASS, JG_PAD, JG_PLUCK, JG_ATMOS, JG_TRACKS };
enum { JG_MANUAL, JG_GENERATE, JG_EVOLVE, JG_FREEZE };
typedef struct { uint8_t note, gate, velocity, drums; } jg_step_t;
typedef struct { uint32_t rng; uint8_t density, mutation, variation, root, length, mode[JG_TRACKS]; jg_step_t step[JG_TRACKS][32]; } jg_state_t;
static inline uint32_t jg_rand(jg_state_t *g){
 uint32_t x=g->rng?g->rng:1u; x^=x<<13;x^=x>>17;x^=x<<5;return g->rng=x;
}
static inline unsigned jg_pct(jg_state_t *g){return jg_rand(g)%100u;}
static inline void jg_init(jg_state_t *g,uint32_t seed){
 unsigned t,i; *g=(jg_state_t){0};g->rng=seed;g->density=43;g->mutation=30;g->variation=29;g->root=33;g->length=16;
 for(t=0;t<JG_TRACKS;t++){g->mode[t]=JG_GENERATE;for(i=0;i<32;i++)g->step[t][i]=(jg_step_t){0};}
}
static inline void jg_cell(jg_state_t *g,unsigned t,unsigned i){
 static const uint8_t minor[]={0,2,3,5,7,8,10};
 jg_step_t s={0};unsigned density=g->density>100?100:g->density;
 unsigned degree=jg_pct(g)<g->variation?jg_rand(g)%7u:0;
 if(t==JG_DRUM){
  if(i%16==0 || (i%4==2 && jg_pct(g)<density))s.drums|=1;
  if(i%8==4 || (i%4==3 && jg_pct(g)<g->variation/4))s.drums|=2;
  if(i%2==0 && jg_pct(g)<density)s.drums|=4;
  if(i%8==3 && jg_pct(g)<g->variation)s.drums|=8;
 }else{
  unsigned chance=t==JG_PAD?density/4:t==JG_ATMOS?density/5:density;
  if((t==JG_PAD && i%4!=0)|| (t==JG_ATMOS && i%4!=0))chance=0;
  if(jg_pct(g)<chance || (t==JG_BASS && i==0)){
   s.note=(uint8_t)((g->root>72?72:g->root)+minor[degree]+(t==JG_BASS?0:t==JG_PAD?24:36));
   s.gate=t==JG_PAD?4:1;s.velocity=(uint8_t)(80+jg_rand(g)%41u);
  }
 }
 g->step[t][i]=s;
}
/* Call from control thread; publish complete pattern at a safe boundary. */
static inline void jg_generate(jg_state_t *g,unsigned t){
 unsigned i,n=g->length>32?32:g->length;
 if(t>=JG_TRACKS || g->mode[t]==JG_FREEZE || g->mode[t]==JG_MANUAL)return;
 for(i=0;i<n;i++)jg_cell(g,t,i);
}
static inline void jg_evolve(jg_state_t *g,unsigned t){
 unsigned i,n=g->length>32?32:g->length;
 if(t>=JG_TRACKS || g->mode[t]!=JG_EVOLVE)return;
 for(i=0;i<n;i++)if(jg_pct(g)<g->mutation)jg_cell(g,t,i);
}
#endif
