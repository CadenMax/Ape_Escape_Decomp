#include "ctx.h"
#include "sound.h"

typedef struct Unk8016F3F4 {
    u8 pad0[0x180];
    s32 unk180;
    s32 unk184;
    s32 unk188;
    s32 unk18C;
    u8 pad190[0x1AA - 0x190];
    s16 unk1AA;
    s16 unk1AC;
} Unk8016F3F4;

extern Unk8016F3F4 *D_8016F3F4_spuRegs;
extern SndCtl D_80170F00_sndCtl;
extern s16 D_8016E370_sndVoices[24][51];
extern s32 D_8016ED00_sndBanks[127][3];

extern void func_8011D5A8(void);
extern void func_8011D5B8(void);
extern void func_801292F4(s32);

void Snd_Shutdown_801273A4(void) {
    SndCtl *p = &D_80170F00_sndCtl;
    s16 i;
    s16 j;

    D_8016F3F4_spuRegs->unk18C = 0;
    D_8016F3F4_spuRegs->unk184 = 0;
    D_8016F3F4_spuRegs->unk180 = 0;
    D_8016F3F4_spuRegs->unk1AA = 0;
    D_8016F3F4_spuRegs->unk1AC = 0;
    func_8011D5A8();
    func_801292F4(p->spuEvent);
    func_8011D5B8();
    for (j = 0; j < 0x18; j++) {
        for (i = 0; i < 0x32; i++) {
            D_8016E370_sndVoices[j][i] = 0;
        }
    }
    for (j = 0; j < 0x7F; j++) {
        for (i = 0; i < 3; i++) {
            D_8016ED00_sndBanks[j][i] = 0;
        }
    }
}
