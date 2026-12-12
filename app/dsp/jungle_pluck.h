/* SPDX-License-Identifier: MPL-2.0 */
#ifndef JUNGLE_PLUCK_H
#define JUNGLE_PLUCK_H
typedef struct {float phase,inc,env,lp;} jb_pluck_t;
static inline void jb_pluck_hit(jb_pluck_t *p,float hz,float velocity){
 if(hz<20 || hz>4000 || velocity<0 || velocity>1)return;
 p->inc=hz/44100.0f;p->env=velocity;
}
static inline float jb_pluck_sample(jb_pluck_t *p){
 float a=p->phase,x=1-4*(a<0.5f?0.5f-a:a-0.5f);
 p->phase+=p->inc;if(p->phase>=1)p->phase-=1;
 p->lp+=(x*p->env*0.16f-p->lp)*0.12f;
 p->env*=0.9995f;
 return p->lp;
}
#endif
