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

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndCtl D_80170F00_sndCtl;
extern SpuRegs *D_8016F3F4_spuRegs;
extern u8 *D_8016F3D4_sndSeqData;
extern Prog *D_80170F4C_sndChannel;

extern void Snd_TickLock_80127004(s32);
extern void Snd_FreeVoices_8012612C(void);
extern void Snd_SelectSlot_801234BC(u8);
extern void Snd_ReadEvent_8012605C(u8);
extern u8 Snd_LookupProgram_80123564(u8);
extern void Snd_CtlModulation_801248FC(u8);
extern void Snd_CtlVibratoRate_80124ADC(u8);
extern void Snd_CtlDataEntry_80125798(u8);
extern void Snd_CtlVolume_80124EC8(u8);
extern void Snd_CtlPan_80125214(u8);
extern void Snd_CtlDamper_80125544(u8);
extern void Snd_CtlPortamento_80124D14(u8);
extern void Snd_CtlSELoop_801256B8(u8);
extern void Snd_ReadDeltaTime_80125E54(u8);
extern void Snd_CtlNrpnLsb_80125B4C(u8);
extern void Snd_CtlNrpnMsb_80125BD0(u8);
extern void Snd_EvPitchBend_80125CE8(u8);
extern void Snd_EvNoteOff_80123F90(u8);
extern void Snd_EvSENoteOn_80121CE4(u8);
extern void Snd_EvNoteOn_80122464(u8);
extern void Snd_EvProgramChange_80124884(u8);
extern void Snd_EvEndOfTrack_80124760(u8);
extern void Snd_EvTempo_80124838(u8);
extern void Snd_StepFades_80126808(u8);
extern void Snd_SpinDelay_80123490(s32);
extern void Snd_UpdateVoices_80122B34(void);
extern void Snd_StepMasterFade_80126B28(void);

void Snd_Tick_80121778(void) {
    SndSeq *p;
    SndCtl *c;

    p = D_8016F3F8_sndSeqs;
    c = &D_80170F00_sndCtl;
    Snd_TickLock_80127004(1);
    Snd_FreeVoices_8012612C();
    for (c->curSeq = 0; c->curSeq < 0x18; c->curSeq++, p++) {
        if (p->playing == 1 || p->sePlaying == 1) {
            Snd_SelectSlot_801234BC(c->curSeq);
            while (p->wait == 0) {
                Snd_ReadEvent_8012605C(c->curSeq);
                if (Snd_LookupProgram_80123564(c->curSeq) == 0) {
                    p->pos += 3;
                    c->eventOk = 0;
                } else {
                    c->eventOk = 1;
                    switch (p->status & 0xF0) {
                    case 0xF0:
                        switch (p->data1) {
                        case 0x2F:
                            Snd_EvEndOfTrack_80124760(c->curSeq);
                            goto out;
                        case 0x51:
                            Snd_EvTempo_80124838(c->curSeq);
                            break;
                        }
                        break;
                    case 0xC0:
                        Snd_EvProgramChange_80124884(c->curSeq);
                        break;
                    case 0xB0:
                        switch (p->data1) {
                        case 1:
                            Snd_CtlModulation_801248FC(c->curSeq);
                            break;
                        case 2:
                            Snd_CtlVibratoRate_80124ADC(c->curSeq);
                            break;
                        case 6:
                            Snd_CtlDataEntry_80125798(c->curSeq);
                            break;
                        case 7:
                            Snd_CtlVolume_80124EC8(c->curSeq);
                            break;
                        case 10:
                            if (c->mono != 0) {
                                if (p->playing != 0) {
                                    D_80170F4C_sndChannel->unk4 = D_8016F3D4_sndSeqData[p->pos + 2];
                                    p->pos += 3;
                                } else {
                                    p->pos += 6;
                                }
                            } else {
                                Snd_CtlPan_80125214(c->curSeq);
                            }
                            break;
                        case 64:
                            Snd_CtlDamper_80125544(c->curSeq);
                            break;
                        case 65:
                            Snd_CtlPortamento_80124D14(c->curSeq);
                            break;
                        case 96:
                            Snd_CtlSELoop_801256B8(c->curSeq);
                            Snd_ReadDeltaTime_80125E54(c->curSeq);
                            goto out;
                        case 98:
                            Snd_CtlNrpnLsb_80125B4C(c->curSeq);
                            break;
                        case 99:
                            Snd_CtlNrpnMsb_80125BD0(c->curSeq);
                            break;
                        }
                        break;
                    case 0xE0:
                        Snd_EvPitchBend_80125CE8(c->curSeq);
                        break;
                    case 0x80:
                        Snd_EvNoteOff_80123F90(c->curSeq);
                        break;
                    case 0xA0:
                        Snd_EvSENoteOn_80121CE4(c->curSeq);
                        break;
                    case 0x90:
                        Snd_EvNoteOn_80122464(c->curSeq);
                        break;
                    }
                }
                Snd_ReadDeltaTime_80125E54(c->curSeq);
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
        Snd_StepFades_80126808(c->curSeq);
    }
    D_8016F3F4_spuRegs->unk194 = c->noiseOnLo;
    D_8016F3F4_spuRegs->unk196 = c->noiseOnHi;
    D_8016F3F4_spuRegs->unk198 = c->reverbOnLo;
    D_8016F3F4_spuRegs->unk19A = c->reverbOnHi;
    if (c->keyOffLo + c->keyOffHi != 0) {
        D_8016F3F4_spuRegs->unk18C = c->keyOffLo;
        D_8016F3F4_spuRegs->unk18E = c->keyOffHi;
        Snd_SpinDelay_80123490(2);
    }
    if (c->keyOnLo + c->keyOnHi != 0) {
        D_8016F3F4_spuRegs->unk188 = c->keyOnLo;
        D_8016F3F4_spuRegs->unk18A = c->keyOnHi;
    }
    c->keyOnHi = 0;
    c->keyOnLo = 0;
    c->keyOffHi = 0;
    c->keyOffLo = 0;
    Snd_UpdateVoices_80122B34();
    Snd_StepMasterFade_80126B28();
    Snd_TickLock_80127004(0);
}

