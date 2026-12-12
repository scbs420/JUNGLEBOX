/* SPDX-License-Identifier: MPL-2.0 */
#ifndef JUNGLE_HARMONY_H
#define JUNGLE_HARMONY_H
#include <stdint.h>
/* i, VImaj7, IIImaj7, VII; four voices, doubled root on triads. */
static inline uint8_t jh_note(uint8_t root,uint32_t bar,unsigned voice){
 static const uint8_t offsets[4][4]={{0,3,7,12},{8,12,15,19},{3,7,10,14},{10,14,17,22}};
 unsigned n=(root>105?105:root)+offsets[bar&3u][voice&3u];
 return (uint8_t)n;
}
static inline uint8_t jh_bass(uint8_t root,uint32_t bar){
 static const uint8_t offsets[]={0,8,3,10};
 return (uint8_t)((root>117?117:root)+offsets[bar&3u]);
}
#endif
