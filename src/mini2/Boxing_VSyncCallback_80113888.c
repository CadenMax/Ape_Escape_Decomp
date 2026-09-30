#include "ctx.h"
typedef struct { s32 unk0[5]; } StructC;
typedef struct { s32 unk0[23]; } StructD;
extern volatile u16 D_800BCF2C;
extern s16 D_800BCE94;
extern void *D_800BCE4C;
extern volatile u16 D_800BCF24;
extern StructC D_8016A478[];
extern StructD D_8016A4D0[];
extern s32 func_801196E4(s32);
extern void func_80119F14(StructC *);
extern void func_80119D48(StructD *);
extern void func_80119CD8(void *);
extern void Boxing_UpdateBgmFade_80112224(void);
extern void Snd_Tick_80121778(void);
void Boxing_VSyncCallback_80113888(void) {
    if (func_801196E4(1) == 0) {
        if (D_800BCF2C & 4) {
            func_80119F14(&D_8016A478[D_800BCE94]);
            func_80119D48(&D_8016A4D0[D_800BCE94]);
            func_80119CD8(D_800BCE4C);
            D_800BCF2C &= ~4;
        } else if (D_800BCF2C & 8) {
            D_800BCF24++;
            func_80119F14((D_800BCF24 & 0x10) ? &D_8016A478[0] : &D_8016A478[1]);
        }
    }
    Boxing_UpdateBgmFade_80112224();
    if (D_800BCF2C & 2) {
        Snd_Tick_80121778();
    }
}
