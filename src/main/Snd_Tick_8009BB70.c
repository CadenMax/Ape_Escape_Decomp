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

extern SndSeq D_800F5B80_sndSeqs[];
extern SndCtl D_800F7680_sndCtl;
extern SpuRegs *D_800E1934_spuRegs;
extern u8 *D_800E1914_sndSeqData;
extern Prog *D_800B4EA0_sndChannel;

extern void Snd_TickLock_800A1458(s32);
extern void Snd_FreeVoices_800A056C(void);
extern void Snd_SelectSlot_8009D8A8(u8);
extern void Snd_ReadEvent_800A049C(u8);
extern u8 Snd_LookupProgram_8009D950(u8);
extern void Snd_CtlModulation_8009ED28(u8);
extern void Snd_CtlVibratoRate_8009EF08(u8);
extern void Snd_CtlDataEntry_8009FBE8(u8);
extern void Snd_CtlVolume_8009F2F8(u8);
extern void Snd_CtlPan_8009F648(u8);
extern void Snd_CtlDamper_8009F988(u8);
extern void Snd_CtlPortamento_8009F140(u8);
extern void Snd_CtlSELoop_8009FB08(u8);
extern void Snd_ReadDeltaTime_800A029C(u8);
extern void Snd_CtlNrpnLsb_8009FF94(u8);
extern void Snd_CtlNrpnMsb_800A0018(u8);
extern void Snd_EvPitchBend_800A0130(u8);
extern void Snd_EvNoteOff_8009E3BC(u8);
extern void Snd_EvSENoteOn_8009C0DC(u8);
extern void Snd_EvNoteOn_8009C85C(u8);
extern void Snd_EvProgramChange_8009ECB0(u8);
extern void Snd_EvEndOfTrack_8009EB8C(u8);
extern void Snd_EvTempo_8009EC64(u8);
extern void Snd_StepFades_800A0C44(u8);
extern void Snd_SpinDelay_8009D87C(s32);
extern void Snd_UpdateVoices_8009CEF8(void);
extern void Snd_StepMasterFade_800A0F64(void);

void Snd_Tick_8009BB70(void) {
    SndSeq *p;
    SndCtl *c;

    p = D_800F5B80_sndSeqs;
    c = &D_800F7680_sndCtl;
    Snd_TickLock_800A1458(1);
    Snd_FreeVoices_800A056C();
    for (c->curSeq = 0; c->curSeq < 0x18; c->curSeq++, p++) {
        if (p->playing == 1 || p->sePlaying == 1) {
            Snd_SelectSlot_8009D8A8(c->curSeq);
            while (p->wait == 0) {
                Snd_ReadEvent_800A049C(c->curSeq);
                if (Snd_LookupProgram_8009D950(c->curSeq) == 0) {
                    p->pos += 3;
                    c->eventOk = 0;
                } else {
                    c->eventOk = 1;
                    switch (p->status & 0xF0) {
                    case 0xF0:
                        switch (p->data1) {
                        case 0x2F:
                            Snd_EvEndOfTrack_8009EB8C(c->curSeq);
                            goto out;
                        case 0x51:
                            Snd_EvTempo_8009EC64(c->curSeq);
                            break;
                        }
                        break;
                    case 0xC0:
                        Snd_EvProgramChange_8009ECB0(c->curSeq);
                        break;
                    case 0xB0:
                        switch (p->data1) {
                        case 1:
                            Snd_CtlModulation_8009ED28(c->curSeq);
                            break;
                        case 2:
                            Snd_CtlVibratoRate_8009EF08(c->curSeq);
                            break;
                        case 6:
                            Snd_CtlDataEntry_8009FBE8(c->curSeq);
                            break;
                        case 7:
                            Snd_CtlVolume_8009F2F8(c->curSeq);
                            break;
                        case 10:
                            if (c->mono != 0) {
                                if (p->playing != 0) {
                                    D_800B4EA0_sndChannel->unk4 = D_800E1914_sndSeqData[p->pos + 2];
                                    p->pos += 3;
                                } else {
                                    p->pos += 6;
                                }
                            } else {
                                Snd_CtlPan_8009F648(c->curSeq);
                            }
                            break;
                        case 64:
                            Snd_CtlDamper_8009F988(c->curSeq);
                            break;
                        case 65:
                            Snd_CtlPortamento_8009F140(c->curSeq);
                            break;
                        case 96:
                            Snd_CtlSELoop_8009FB08(c->curSeq);
                            Snd_ReadDeltaTime_800A029C(c->curSeq);
                            goto out;
                        case 98:
                            Snd_CtlNrpnLsb_8009FF94(c->curSeq);
                            break;
                        case 99:
                            Snd_CtlNrpnMsb_800A0018(c->curSeq);
                            break;
                        }
                        break;
                    case 0xE0:
                        Snd_EvPitchBend_800A0130(c->curSeq);
                        break;
                    case 0x80:
                        Snd_EvNoteOff_8009E3BC(c->curSeq);
                        break;
                    case 0xA0:
                        Snd_EvSENoteOn_8009C0DC(c->curSeq);
                        break;
                    case 0x90:
                        Snd_EvNoteOn_8009C85C(c->curSeq);
                        break;
                    }
                }
                Snd_ReadDeltaTime_800A029C(c->curSeq);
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
        Snd_StepFades_800A0C44(c->curSeq);
    }
    D_800E1934_spuRegs->unk194 = c->noiseOnLo;
    D_800E1934_spuRegs->unk196 = c->noiseOnHi;
    D_800E1934_spuRegs->unk198 = c->reverbOnLo;
    D_800E1934_spuRegs->unk19A = c->reverbOnHi;
    if (c->keyOffLo + c->keyOffHi != 0) {
        D_800E1934_spuRegs->unk18C = c->keyOffLo;
        D_800E1934_spuRegs->unk18E = c->keyOffHi;
        Snd_SpinDelay_8009D87C(2);
    }
    if (c->keyOnLo + c->keyOnHi != 0) {
        D_800E1934_spuRegs->unk188 = c->keyOnLo;
        D_800E1934_spuRegs->unk18A = c->keyOnHi;
    }
    c->keyOnHi = 0;
    c->keyOnLo = 0;
    c->keyOffHi = 0;
    c->keyOffLo = 0;
    Snd_UpdateVoices_8009CEF8();
    Snd_StepMasterFade_800A0F64();
    Snd_TickLock_800A1458(0);
}
