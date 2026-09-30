#include "ctx.h"
#include "sound.h"

typedef struct Unk1934 {
    char pad0[0x180];
    s32 unk180;
    s32 unk184;
    s32 unk188;
    s32 unk18C;
    char pad190[0x1AA - 0x190];
    s16 unk1AA;
    s16 unk1AC;
} Unk1934;

extern Unk1934 *D_800E1934_spuRegs;
extern SndCtl D_800F7680_sndCtl;
extern s16 D_800E08B0_sndVoices[24][51];
extern s32 D_800E1240_sndBanks[127][3];

extern void func_8002F230(void);
extern void func_8002F250(void);
extern void func_8002F5F0(s32);

void Snd_Shutdown_800A17F8(void) {
    SndCtl *p;
    u16 i;
    u16 j;

    p = &D_800F7680_sndCtl;
    D_800E1934_spuRegs->unk18C = 0;
    D_800E1934_spuRegs->unk184 = 0;
    D_800E1934_spuRegs->unk180 = 0;
    D_800E1934_spuRegs->unk1AA = 0;
    D_800E1934_spuRegs->unk1AC = 0;
    func_8002F230();
    func_8002F5F0(p->spuEvent);
    func_8002F250();

    for (i = 0; i < 24; i++) {
        for (j = 0; j < 50; j++) {
            D_800E08B0_sndVoices[i][j] = 0;
        }
    }
    for (i = 0; i < 127; i++) {
        for (j = 0; j < 3; j++) {
            D_800E1240_sndBanks[i][j] = 0;
        }
    }
}
