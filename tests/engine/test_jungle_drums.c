/* SPDX-License-Identifier: MPL-2.0 */
#include "../../app/dsp/jungle_drums.h"
#include <assert.h>
#include <math.h>
int main(void){
 unsigned masks[]={JB_KICK,JB_SNARE,JB_CLOSED,JB_OPEN};
 unsigned k,i;
 for(k=0;k<4;k++){
  jb_drums_t d={0};float peak=0;
  assert(jb_drums_sample(&d)==0);
  jb_drums_hit(&d,masks[k]);
  for(i=0;i<4410;i++){
   float x=jb_drums_sample(&d);
   assert(isfinite(x));if(fabsf(x)>peak)peak=fabsf(x);
  }
  assert(peak>0.01f && peak<1);
  for(i=0;i<44100;i++)jb_drums_sample(&d);
  assert(fabsf(jb_drums_sample(&d))<0.00001f);
 }
 jb_drums_t d={0};jb_drums_hit(&d,JB_OPEN);jb_drums_hit(&d,JB_CLOSED);
 assert(d.open==0 && d.closed==1);
 return 0;
}
