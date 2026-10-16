#include "ctx.h"

typedef struct Unk8013E034 {
    u8 unk00[0x70];
    u8 unk70;
    u8 unk71[0xC];
    u8 unk7D;
} Unk8013E034;

extern s32 D_80142728_loopSE;
extern s32 Sound_StopSE_80088144(Unk8013E034 *arg0, s32 arg1);

// se is the SE number (0xB1 / 0xB2 from BossUpdate) despite its pointer type; the handle is not reset to -1.
s32 SpecterLand_Room46Boss_LoopSEStop_8013DF60(Unk8013E034 *se) {
    if (D_80142728_loopSE != -1) {
        Sound_StopSE_80088144(se, D_80142728_loopSE);
    }
}
