/* SPDX-License-Identifier: MPL-2.0 */
#include "../../app/dsp/jungle_harmony.h"
#include <assert.h>
int main(void){
 static const unsigned expected[4][4]={{30,33,37,42},{38,42,45,49},{33,37,40,44},{40,44,47,52}};
 unsigned b,v;
 for(b=0;b<4;b++){
  assert(jh_bass(30,b)==expected[b][0]);
  for(v=0;v<4;v++){
   assert(jh_note(30,b,v)==expected[b][v]);
   assert(jh_note(30,b+4,v)==expected[b][v]);
   assert(jh_note(255,b,v)<=127);
  }
 }
 return 0;
}
