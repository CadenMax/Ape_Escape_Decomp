#include "ctx.h"

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[0x64];
} Obj;

extern u16 D_800BCEC0;
extern s32 D_800BCE34;
extern s32 D_800BCE30;
extern s32 D_800BCF10[2];
extern s16 D_80179D58[];
extern Obj D_80141E30[];
extern s16 D_800BCE48;
extern s32 D_800BCD50;
extern s16 D_800BCF58;
extern s16 D_800BCF56;
extern s16 D_800BCF54;
extern s16 D_800BCF66;
extern s32 Ski_Rand_8011EF80(void);

void Ski_InitCameras_80117480(void) {
    s16 i;
    s16 r;

    D_800BCE34 = 0x2000;
    D_800BCE30 = 0x2000;
    if (D_800BCEC0 & 0x400) {
        for (i = 0; i < 2; i++) {
            D_800BCF10[i] = D_80141E30[D_80179D58[i]].unk18;
        }
    } else {
        D_800BCF10[0] = D_80141E30[D_800BCE48].unk18;
    }
    if (D_800BCEC0 & 0x20) {
        if (D_800BCD50 != 0) {
            D_800BCF58 = 0;
            D_800BCD50 = 0;
        } else {
            r = Ski_Rand_8011EF80() & 0xFF;
            D_800BCF58 = r % 5;
        }
    } else {
        D_800BCF58 = D_800BCE48;
    }
    D_800BCF56 = -1;
    D_800BCF54 = -1;
    D_800BCF66 = 0;
}
