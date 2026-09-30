#include "ctx.h"
#include "sound.h"

typedef struct UnkStruct8017EBB4 {
    u8 pad0[0x180];
    s32 unk180;
    s32 unk184;
    s32 unk188;
    s32 unk18C;
    u8 pad190[0x1A];
    s16 unk1AA;
    s16 unk1AC;
} UnkStruct8017EBB4;

extern UnkStruct8017EBB4 *D_8017EBB4_spuRegs;
extern SndCtl D_801806C0_sndCtl;
extern s16 D_8017DB30_sndVoices[24][51];
extern s32 D_8017E4C0_sndBanks[127][3];

extern void func_80129058(void);
extern void func_80129068(void);
extern void func_80134E14(s32 arg0);

void Snd_Shutdown_80132EC4(void) {
    s16 i;
    s16 j;
    SndCtl *p;
    UnkStruct8017EBB4 *q;

    p = &D_801806C0_sndCtl;
    q = D_8017EBB4_spuRegs;
    q->unk18C = 0;
    q->unk184 = 0;
    q->unk180 = 0;
    q->unk1AA = 0;
    q->unk1AC = 0;
    func_80129058();
    func_80134E14(p->spuEvent);
    func_80129068();

    for (j = 0; j < 24; j++) {
        for (i = 0; i < 50; i++) {
            D_8017DB30_sndVoices[j][i] = 0;
        }
    }

    for (j = 0; j < 127; j++) {
        for (i = 0; i < 3; i++) {
            D_8017E4C0_sndBanks[j][i] = 0;
        }
    }
}
