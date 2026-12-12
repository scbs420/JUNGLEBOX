/* SPDX-License-Identifier: MPL-2.0 */
#include "../../app/dsp/jungle_voice.h"
#include "../../app/dsp/jungle_drums.h"
#include "../../app/dsp/jungle_pad.h"
#include "../../app/dsp/jungle_pluck.h"
#include "../../app/dsp/jungle_atmos.h"
#include "../../app/dsp/jungle_gen.h"
#include <assert.h>
#include <math.h>
int main(void){
 jb_voice_t b={0};jb_drums_t d={0};jb_pad_t p={0};
 jb_pluck_t l={0};jb_atmos_t a={0};jg_state_t g;
 const float chord[4]={184.997f,220,277.183f,369.994f};
 float peak[5]={0};unsigned i,t;
 jg_init(&g,43);
 for(t=0;t<JG_TRACKS;t++){jg_generate(&g,t);g.mode[t]=JG_EVOLVE;}
 for(i=0;i<44100u*60u;i++){
  if(i%6615u==0){
   unsigned s=(i/6615u)&15u;
   if(s==0){for(t=0;t<JG_TRACKS;t++)jg_evolve(&g,t);jb_pad_chord(&p,chord);}
   jb_drums_hit(&d,g.step[JG_DRUM][s].drums);
   if(g.step[JG_BASS][s].note)jb_voice_note(&b,46.2493f,0.65f);else jb_voice_off(&b);
   if(g.step[JG_PLUCK][s].note)jb_pluck_hit(&l,369.994f,0.7f);
   if(g.step[JG_ATMOS][s].note)jb_atmos_hit(&a,0.8f);
  }
  float x[5]={jb_voice_sample(&b),jb_drums_sample(&d),jb_pad_sample(&p),jb_pluck_sample(&l),jb_atmos_sample(&a)};
  float sum=0;
  for(t=0;t<5;t++){assert(isfinite(x[t]));if(fabsf(x[t])>peak[t])peak[t]=fabsf(x[t]);sum+=x[t];}
  assert(isfinite(sum) && fabsf(sum)<2.0f);
 }
 for(t=0;t<5;t++)assert(peak[t]>0.0001f);
 return 0;
}
