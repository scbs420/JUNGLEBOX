/* SPDX-License-Identifier: MPL-2.0 */
#include "../../app/dsp/jungle_mix.h"
#include <assert.h>
#include <math.h>
static void eq(float a,float b){assert(fabsf(a-b)<0.00001f);}
int main(void){
 jb_track_t t[JB_TRACKS]; float x[JB_TRACKS]={1,2,3,4,5,6}, dry,s[JB_SLOTS];
 unsigned k;
 jb_mix_defaults(t);
 jb_mix_sample(t,x,&dry,s); eq(dry,0); eq(s[0],21);
 for(k=0;k<JB_TRACKS;k++){t[k].slot=k;t[k].wet=50;}
 jb_mix_sample(t,x,&dry,s); eq(dry,10.5f);
 for(k=0;k<JB_TRACKS;k++)eq(s[k],x[k]*0.5f);
 t[JB_BASS].mute=1; t[JB_PAD].level=50;
 jb_mix_sample(t,x,&dry,s); eq(dry,8); eq(s[JB_BASS],0); eq(s[JB_PAD],1);
 t[JB_ATMOS].slot=255;t[JB_ATMOS].wet=255;
 jb_mix_sample(t,x,&dry,s);eq(s[5],6);eq(dry,5);
 return 0;
}
