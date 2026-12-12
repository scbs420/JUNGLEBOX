/* SPDX-License-Identifier: MPL-2.0 */
#include "../../app/dsp/jungle_gen.h"
#include <assert.h>
#include <string.h>
int main(void){
 jg_state_t a,b;unsigned t,i;
 jg_init(&a,43);jg_init(&b,43);
 for(t=0;t<JG_TRACKS;t++){jg_generate(&a,t);jg_generate(&b,t);}
 assert(memcmp(a.step,b.step,sizeof a.step)==0);
 assert(a.step[JG_DRUM][0].drums&1);
 assert(a.step[JG_BASS][0].note);
 for(t=JG_BASS;t<JG_TRACKS;t++)for(i=0;i<16;i++){
  unsigned n=a.step[t][i].note;
  if(n)assert((1u<<((n-a.root)%12))&0x5adu);
 }
 a.mode[JG_BASS]=JG_FREEZE;
 jg_generate(&a,JG_BASS);jg_evolve(&a,JG_BASS);
 assert(memcmp(a.step[JG_BASS],b.step[JG_BASS],sizeof a.step[0])==0);
 a.mode[JG_BASS]=JG_EVOLVE;a.mutation=0;jg_evolve(&a,JG_BASS);
 assert(memcmp(a.step[JG_BASS],b.step[JG_BASS],sizeof a.step[0])==0);
 return 0;
}
