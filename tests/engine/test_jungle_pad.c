/* SPDX-License-Identifier: MPL-2.0 */
#include "../../app/dsp/jungle_pad.h"
#include <assert.h>
#include <math.h>
int main(void){
 jb_pad_t p={0};const float hz[]={184.997f,220,277.183f,369.994f};
 unsigned i;float peak=0;
 assert(jb_pad_sample(&p)==0);
 jb_pad_chord(&p,hz);
 for(i=0;i<44100;i++){
  float x=jb_pad_sample(&p);assert(isfinite(x));if(fabsf(x)>peak)peak=fabsf(x);
 }
 assert(peak>0.01f && peak<=0.181f);
 assert(p.env>0.99f);
 jb_pad_off(&p);
 for(i=0;i<441000;i++)jb_pad_sample(&p);
 assert(fabsf(jb_pad_sample(&p))<0.00001f);
 return 0;
}
