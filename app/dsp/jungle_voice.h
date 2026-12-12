/* SPDX-License-Identifier: MPL-2.0 */
#ifndef JUNGLE_VOICE_H
#define JUNGLE_VOICE_H
/* Audio-thread-owned monophonic oscillator with smoothed gate and low-pass.
 * Frequency is supplied by caller in Hz. No heap or library math. */
typedef struct { float phase, inc, env, gate, lp, velocity; } jb_voice_t;
static inline void jb_voice_note(jb_voice_t *v,float hz,float velocity)
{
    if (!(hz>=20.0f && hz<=8000.0f)) return;
    v->inc=hz/44100.0f;
    v->velocity=velocity>=0.0f && velocity<=1.0f?velocity:0.0f;
    v->gate=1.0f;
}
static inline void jb_voice_off(jb_voice_t *v){v->gate=0.0f;}
static inline float jb_voice_sample(jb_voice_t *v)
{
    float x;
    v->env+=(v->gate*v->velocity-v->env)*(v->gate?0.005f:0.001f);
    v->phase+=v->inc;
    if(v->phase>=1.0f)v->phase-=1.0f;
    x=2.0f*v->phase-1.0f;
    v->lp+=(x-v->lp)*0.08f;
    return v->lp*v->env*0.2f;
}
#endif
