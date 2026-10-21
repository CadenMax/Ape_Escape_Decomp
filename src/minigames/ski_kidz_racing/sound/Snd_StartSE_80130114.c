#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndCtl D_801806C0_sndCtl;
extern u8 *Snd_FindSEData_80130000(u8, u8, u8);

s16 Snd_StartSE_80130114(s32 bank, s32 prog, s32 key) {
    SndSeq *base = D_8017EBB8_sndSeqs;
    SndCtl *ctrl = &D_801806C0_sndCtl;
    SndSeq *p;
    u8 *data;
    s16 ret = -1;
    s16 i;

    data = Snd_FindSEData_80130000(bank, prog, key);
    if (data != 0) {
    p = base;
    for (i = 0; i < 0x18; i++, p++) {
        if ((*(s32 *)&p->loaded & 0xFF00FF) == 0) {
            p->seActive = 1;
            p->sePlaying = 1;
            p->playing = 0;
            p->wait = 0;
            p->seDone = 0;
            p->data = data;
            p->pos = 0;
            p->bank = bank;
            p->seProg = prog;
            p->seKey = key;

            if (ctrl->seReverb != 0) {
                p->seReverb = 1;
                ctrl->seReverb = 0;
            }

            p->seLoop = 0;
            p->loopCount = 0;
            p->loopJump = 0;
            p->volScaleR = 0;
            p->volScaleL = 0;
            p->seScaled = 0;

            if (ctrl->sePending != 0) {
                p->seScaled = 1;
                p->volScaleL = ctrl->seVolL;
                p->volScaleR = ctrl->seVolR;
                p->pitchScale = ctrl->sePitch;
                ctrl->sePitch = 0;
                ctrl->seVolR = 0;
                ctrl->seVolL = 0;
                ctrl->sePending = 0;
            }

            ret = i;
            break;
        }
    }
    }

    return ret;
}
