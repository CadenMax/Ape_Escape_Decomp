// libsnd.h: Sony's Psy-Q libsnd constants the game's own sound driver uses, under the SDK's own names and values,
// copied from Psy-Q's LIBSND.H (~/ape-tools/psyq/v45/INCLUDE). The driver (src/game/sound/snd.c and its MINI1 /
// MINI2 copies) is the game's, not Sony's, but it reads Sony's SEQ data-entry numbering: every case of
// Snd_CtlDataEntry does what Sony's name says (attack, decay, sustain and release rates and levels into the voice's
// ADSR words, the linear / exponential pairs by the 0x8000 / 0x20 mode bit, the reverb type, depth, feedback and
// delay through Snd_SetReverbType / Depth / Feedback / Delay). Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef LIBSND_H
#define LIBSND_H

// Data entry (NRPN) parameter numbers: SndSeq.nrpnParam. Sony's 0-3 (DE_PRIORITY, DE_MODE, DE_LIMITL, DE_LIMITH)
// are left out: the driver handles 0 as plain data, not as a priority.
#define DE_ADSR_AR_L 4
#define DE_ADSR_AR_E 5
#define DE_ADSR_DR 6
#define DE_ADSR_SL 7
#define DE_ADSR_SR_L 8
#define DE_ADSR_SR_E 9
#define DE_ADSR_RR_L 10
#define DE_ADSR_RR_E 11
#define DE_ADSR_SR 12
#define DE_VIB_TIME 13
#define DE_PORTA_DEPTH 14
#define DE_REV_TYPE 15
#define DE_REV_DEPTH 16
#define DE_ECHO_FB 17
#define DE_ECHO_DELAY 18
#define DE_DELAY 19

#endif // LIBSND_H
