/* SPDX-License-Identifier: MPL-2.0 */
#ifndef JUNGLE_PAD_H
#define JUNGLE_PAD_H
typedef struct {float phase[4],inc[4],env,gate,lp;} jb_pad_t;
static inline void jb_pad_chord(jb_pad_t *p,const float hz[4]){
 unsigned i;for(i=0;i<4;i++)p->inc[i]=(hz[i]>=20 && hz[i]<=4000)?hz[i]/44100.0f:0;
 p->gate=1;
}
static inline void jb_pad_off(jb_pad_t *p){p->gate=0;}
static inline float jb_pad_sample(jb_pad_t *p){
 unsigned i;float x=0;
 p->env+=(p->gate-p->env)*(p->gate?0.00015f:0.00005f);
 for(i=0;i<4;i++){
  float a=p->phase[i];
  if(p->inc[i]>0)x+=1-4*(a<0.5f?0.5f-a:a-0.5f);
  a+=p->inc[i];if(a>=1)a-=1;p->phase[i]=a;
 }
 p->lp+=(x*0.045f*p->env-p->lp)*0.025f;
 return p->lp;
}
#endif
