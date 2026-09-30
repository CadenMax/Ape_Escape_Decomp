#include "ctx.h"
#include "sound.h"

typedef struct SpuRegs {
    u8 pad0[0x188];
    u16 unk188;
    u16 unk18A;
    u16 unk18C;
    u16 unk18E;
    u8 pad190[4];
    u16 unk194;
    u16 unk196;
    u16 unk198;
    u16 unk19A;
} SpuRegs;

typedef struct Prog {
    u8 pad0[4];
    u8 unk4;
} Prog;

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndCtl D_801806C0_sndCtl;
extern SpuRegs *D_8017EBB4_spuRegs;
extern u8 *D_8017EB94_sndSeqData;
extern Prog *D_8018070C_sndChannel;

extern void Snd_TickLock_80132B24(s32);
extern void Snd_FreeVoices_80131C4C(void);
extern void Snd_SelectSlot_8012EFDC(u8);
extern void Snd_ReadEvent_80131B7C(u8);
extern u8 Snd_LookupProgram_8012F084(u8);
extern void Snd_CtlModulation_8013041C(u8);
extern void Snd_CtlVibratoRate_801305FC(u8);
extern void Snd_CtlDataEntry_801312B8(u8);
extern void Snd_CtlVolume_801309E8(u8);
extern void Snd_CtlPan_80130D34(u8);
extern void Snd_CtlDamper_80131064(u8);
extern void Snd_CtlPortamento_80130834(u8);
extern void Snd_CtlSELoop_801311D8(u8);
extern void Snd_ReadDeltaTime_80131974(u8);
extern void Snd_CtlNrpnLsb_8013166C(u8);
extern void Snd_CtlNrpnMsb_801316F0(u8);
extern void Snd_EvPitchBend_80131808(u8);
extern void Snd_EvNoteOff_8012FAB0(u8);
extern void Snd_EvSENoteOn_8012D804(u8);
extern void Snd_EvNoteOn_8012DF84(u8);
extern void Snd_EvProgramChange_801303A4(u8);
extern void Snd_EvEndOfTrack_80130280(u8);
extern void Snd_EvTempo_80130358(u8);
extern void Snd_StepFades_80132328(u8);
extern void Snd_SpinDelay_8012EFB0(s32);
extern void Snd_UpdateVoices_8012E654(void);
extern void Snd_StepMasterFade_80132648(void);

void Snd_Tick_8012D298(void) {
    SndSeq *p;
    SndCtl *c;

    p = D_8017EBB8_sndSeqs;
    c = &D_801806C0_sndCtl;
    Snd_TickLock_80132B24(1);
    Snd_FreeVoices_80131C4C();
    for (c->curSeq = 0; c->curSeq < 0x18; c->curSeq++, p++) {
        if (p->playing == 1 || p->sePlaying == 1) {
            Snd_SelectSlot_8012EFDC(c->curSeq);
            while (p->wait == 0) {
                Snd_ReadEvent_80131B7C(c->curSeq);
                if (Snd_LookupProgram_8012F084(c->curSeq) == 0) {
                    p->pos += 3;
                    c->eventOk = 0;
                } else {
                    c->eventOk = 1;
                    switch (p->status & 0xF0) {
                    case 0xF0:
                        switch (p->data1) {
                        case 0x2F:
                            Snd_EvEndOfTrack_80130280(c->curSeq);
                            goto out;
                        case 0x51:
                            Snd_EvTempo_80130358(c->curSeq);
                            break;
                        }
                        break;
                    case 0xC0:
                        Snd_EvProgramChange_801303A4(c->curSeq);
                        break;
                    case 0xB0:
                        switch (p->data1) {
                        case 1:
                            Snd_CtlModulation_8013041C(c->curSeq);
                            break;
                        case 2:
                            Snd_CtlVibratoRate_801305FC(c->curSeq);
                            break;
                        case 6:
                            Snd_CtlDataEntry_801312B8(c->curSeq);
                            break;
                        case 7:
                            Snd_CtlVolume_801309E8(c->curSeq);
                            break;
                        case 10:
                            if (c->mono != 0) {
                                if (p->playing != 0) {
                                    D_8018070C_sndChannel->unk4 = D_8017EB94_sndSeqData[p->pos + 2];
                                    p->pos += 3;
                                } else {
                                    p->pos += 6;
                                }
                            } else {
                                Snd_CtlPan_80130D34(c->curSeq);
                            }
                            break;
                        case 64:
                            Snd_CtlDamper_80131064(c->curSeq);
                            break;
                        case 65:
                            Snd_CtlPortamento_80130834(c->curSeq);
                            break;
                        case 96:
                            Snd_CtlSELoop_801311D8(c->curSeq);
                            Snd_ReadDeltaTime_80131974(c->curSeq);
                            goto out;
                        case 98:
                            Snd_CtlNrpnLsb_8013166C(c->curSeq);
                            break;
                        case 99:
                            Snd_CtlNrpnMsb_801316F0(c->curSeq);
                            break;
                        }
                        break;
                    case 0xE0:
                        Snd_EvPitchBend_80131808(c->curSeq);
                        break;
                    case 0x80:
                        Snd_EvNoteOff_8012FAB0(c->curSeq);
                        break;
                    case 0xA0:
                        Snd_EvSENoteOn_8012D804(c->curSeq);
                        break;
                    case 0x90:
                        Snd_EvNoteOn_8012DF84(c->curSeq);
                        break;
                    }
                }
                Snd_ReadDeltaTime_80131974(c->curSeq);
            }
        out:
            if (c->eventOk != 0) {
                c->keyOnLo |= p->keyOnLo;
                c->keyOnHi |= p->keyOnHi;
                c->keyOffLo |= p->keyOffLo;
                c->keyOffHi |= p->keyOffHi;
                p->keyOnHi = 0;
                p->keyOnLo = 0;
                p->keyOffHi = 0;
                p->keyOffLo = 0;
                c->eventOk = 0;
            }
            if ((p->tempo != 0 || p->sePlaying == 1) && p->wait != 0) {
                p->wait--;
            }
            if (p->loopJump != 0) {
                p->status = p->loopStatus;
                p->runStatus = p->loopStatus;
                p->pos = p->loopPos;
                p->loopJump = 0;
                if (p->seLoop != 0) {
                    p->sePlaying = 1;
                    p->seLoop = 0;
                } else {
                    p->playing = 1;
                    p->wait = 0;
                }
            }
        }
        Snd_StepFades_80132328(c->curSeq);
    }
    D_8017EBB4_spuRegs->unk194 = c->noiseOnLo;
    D_8017EBB4_spuRegs->unk196 = c->noiseOnHi;
    D_8017EBB4_spuRegs->unk198 = c->reverbOnLo;
    D_8017EBB4_spuRegs->unk19A = c->reverbOnHi;
    if (c->keyOffLo + c->keyOffHi != 0) {
        D_8017EBB4_spuRegs->unk18C = c->keyOffLo;
        D_8017EBB4_spuRegs->unk18E = c->keyOffHi;
        Snd_SpinDelay_8012EFB0(2);
    }
    if (c->keyOnLo + c->keyOnHi != 0) {
        D_8017EBB4_spuRegs->unk188 = c->keyOnLo;
        D_8017EBB4_spuRegs->unk18A = c->keyOnHi;
    }
    c->keyOnHi = 0;
    c->keyOnLo = 0;
    c->keyOffHi = 0;
    c->keyOffLo = 0;
    Snd_UpdateVoices_8012E654();
    Snd_StepMasterFade_80132648();
    Snd_TickLock_80132B24(0);
}

