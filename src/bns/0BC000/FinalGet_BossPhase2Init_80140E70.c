#include "ctx.h"

typedef struct Unk80142338 {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0x18];
    s16 unk44;
    s16 unk46;
    u8 pad48[0x2C];
    u8 unk74[8];
    s8 unk7C;
    s8 unk7D;
    s8 unk7E;
    s8 unk7F;
    u8 pad80[6];
    s16 unk86;
    u8 pad88[6];
    s16 unk8E;
    s16 unk90;
    s16 unk92;
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Unk80142338;

extern Unk80142338 D_80142338_boss;
extern s8 D_80142322_orbLaunchSE;

extern void FinalGet_BindModel_8013D000(s32, Unk80142338 *, u8 *);
extern void FinalGet_OrbsClear_8013FFFC(void);

void FinalGet_BossPhase2Init_80140E70(void) {
    FinalGet_BindModel_8013D000(1, &D_80142338_boss, D_80142338_boss.unk74);
    D_80142338_boss.unk28 = -0xA00;
    D_80142338_boss.unk7E = 5;
    D_80142338_boss.unk7C = 1;
    D_80142338_boss.unk92 = 0xF;
    D_80142338_boss.unk8E = 0x78;
    D_80142338_boss.unk94 = -0x100;
    D_80142338_boss.unk98 = -0x100;
    D_80142338_boss.unk44 = 0x80;
    D_80142338_boss.unk86 = 0;
    D_80142338_boss.unk90 = 0;
    D_80142338_boss.unk9E = 0;
    D_80142338_boss.unk9C = 0;
    D_80142338_boss.unk96 = 0;
    D_80142338_boss.unk46 = 0x100;
    FinalGet_OrbsClear_8013FFFC();
    D_80142322_orbLaunchSE = 0;
}
