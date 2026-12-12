/* SPDX-License-Identifier: MPL-2.0 */
#include "../../app/dsp/jungle_voice.h"
#include <assert.h>
#include <math.h>
int main(void) {
    jb_voice_t v={0};
    unsigned i, wraps=0;
    float peak=0;
    for(i=0;i<4410;i++) assert(jb_voice_sample(&v)==0);
    jb_voice_note(&v,55,0.65f);
    for(i=0;i<44100;i++){
        float old=v.phase, x=jb_voice_sample(&v);
        assert(isfinite(x));
        if(v.phase<old) wraps++;
        if(fabsf(x)>peak) peak=fabsf(x);
    }
    assert(wraps>=54 && wraps<=55);
    assert(peak>0.02f && peak<=0.131f);
    jb_voice_off(&v);
    for(i=0;i<44100;i++) jb_voice_sample(&v);
    assert(fabsf(jb_voice_sample(&v))<0.00001f);
    return 0;
}
