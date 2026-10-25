#include "ctx.h"
#include "boxer.h"

extern s16 D_80135D00_frameCount;
extern s32 D_80135D04_options;
extern u16 D_80135D08_gameFlags;
extern s16 D_80135D2C_downTimer;
extern s16 D_80135DD0_crowdLevel;
extern s16 D_80135DD6_crowdFadeRate;
extern s16 D_80135DDC_crowdVoices[3];
extern s16 D_8012E354_sinTable[];
extern Boxer D_80146380_boxers[];
extern s16 Boxing_Rand_80111D38(void);
extern s16 Boxing_PlaySEPan_801120A0(s16 idx, s16 volL, s16 volR, s16 pitch);
extern void Snd_SetSEVolScale_801291F8(s16 seq, s16 volL, s16 volR);

void Boxing_UpdateCrowdNoise_8010D8FC(void) {
    s16 i;
    s16 t;
    s16 idx;
    s16 dx;
    s16 dy;
    s16 ax;
    s16 ay;
    u16 pad;

    if (D_80135DD6_crowdFadeRate != 0) {
        D_80135DD0_crowdLevel += D_80135DD6_crowdFadeRate;
        if (D_80135DD0_crowdLevel < 0) {
            D_80135DD0_crowdLevel = 0;
        }

        if (D_80135DD0_crowdLevel > 0x600) {
            D_80135DD0_crowdLevel = 0x600;
        }
    } else {
        pad = D_80135D08_gameFlags;
        if (pad & 0x100) {
            if ((pad & 0x700) == 0x500) {
                D_80135DD0_crowdLevel += (0x400 - D_80135DD0_crowdLevel) >> 6;
            } else {
                D_80135DD0_crowdLevel += (0xC0 - D_80135DD0_crowdLevel) >> 6;
            }
        } else if (pad & 0x8C0) {
            if (D_80135D2C_downTimer >= 0x1C3) {
                D_80135DD0_crowdLevel += (0x600 - D_80135DD0_crowdLevel) >> 5;
            } else {
                D_80135DD0_crowdLevel += (0x400 - D_80135DD0_crowdLevel) >> 5;
            }
        } else {
            i = (D_80146380_boxers[0].health + D_80146380_boxers[1].health) >> 4;
            if (i < 0x100) {
                i = 0x100;
            }

            t = ((0x2000 / i) << 4) + 0x80;
            D_80135DD0_crowdLevel += (t - D_80135DD0_crowdLevel) >> 5;
        }
    }

    for (i = 0; i < 3; i++) {
        if (D_80135DDC_crowdVoices[i] < 0) {
            D_80135DDC_crowdVoices[i]++;
            if (D_80135DDC_crowdVoices[i] == 0) {
                D_80135DDC_crowdVoices[i] = Boxing_PlaySEPan_801120A0(0xE, 0, 0, (Boxing_Rand_80111D38() & 0xFF) + 0xF80);
            }
        } else {
            idx = (D_80135D00_frameCount << i) + i * 96;
            dx = (D_8012E354_sinTable[idx & 0x3FF] * D_80135DD0_crowdLevel) / 128;
            ax = dx;

            if (dx < 0) {
                ax = -dx;
            }

            dy = (D_8012E354_sinTable[(idx + 0x100) & 0x3FF] * D_80135DD0_crowdLevel) / 128;
            ay = dy;

            if (dy < 0) {
                ay = -dy;
            }

            ax += 0x200;
            ay += 0x200;

            if (!(D_80135D04_options & 1)) {
                ax = ay = (ax + ay) >> 1;
            }

            Snd_SetSEVolScale_801291F8(D_80135DDC_crowdVoices[i], ax, ay);
        }
    }
}
