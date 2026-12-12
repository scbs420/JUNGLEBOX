/* SPDX-License-Identifier: MPL-2.0 */
#ifndef JUNGLE_MIX_H
#define JUNGLE_MIX_H
#include <stdint.h>

/* Standalone routing prototype. Mono sources, shared CHOPPAH slot inputs.
 * Caller owns buffers; no allocation or effect state duplication. */
enum { JB_BREAKS, JB_DRUMS, JB_BASS, JB_PAD, JB_PLUCK, JB_ATMOS, JB_TRACKS };
enum { JB_SLOTS = 6 };
typedef struct {
    uint8_t level, wet, slot, mute;
} jb_track_t;

static inline void jb_mix_defaults(jb_track_t t[JB_TRACKS])
{
    unsigned k;
    for (k=0; k<JB_TRACKS; ++k)
        t[k]=(jb_track_t){100,100,0,0};
}

/* Sum one sample into dry bypass and six slot entry points.
 * Wet is a split, not an additive auxiliary send. No clipping here:
 * preserve headroom for the existing master limiter. */
static inline void jb_mix_sample(const jb_track_t t[JB_TRACKS],
    const float input[JB_TRACKS], float *dry, float slot[JB_SLOTS])
{
    unsigned k;
    *dry=0.0f;
    for(k=0;k<JB_SLOTS;++k) slot[k]=0.0f;
    for(k=0;k<JB_TRACKS;++k) {
        float v,w;
        unsigned at;
        if(t[k].mute) continue;
        v=input[k]*(float)(t[k].level>100?100:t[k].level)*0.01f;
        w=(float)(t[k].wet>100?100:t[k].wet)*0.01f;
        at=t[k].slot<JB_SLOTS?t[k].slot:JB_SLOTS-1;
        *dry+=v*(1.0f-w);
        slot[at]+=v*w;
    }
}
#endif
