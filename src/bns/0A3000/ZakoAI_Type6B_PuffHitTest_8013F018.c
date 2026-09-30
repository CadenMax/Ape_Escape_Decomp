#include "ctx.h"
#include "zako.h"

typedef struct Unk8013F018 {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ u8  unk06[0xC];
    /* 0x12 */ s8  unk12;
} Unk8013F018;

extern Zako D_800E6A20_zako[];
extern s32 D_800EC2C8_playerPosY;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Zako_AddHitSphere_8005815C(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type6B_PuffHitTest_8013F018(Unk8013F018 *arg0) {
    Zako *temp_s1;
    s16 temp_a3;
    s32 var_v0;

    temp_s1 = &D_800E6A20_zako[arg0->unk12];
    if (Player_WithinXZ_80057114(arg0->unk00, arg0->unk04, 0xC8) != 0) {
        temp_a3 = arg0->unk02;
        var_v0 = (temp_a3 - D_800EC2C8_playerPosY) + 0x7D;
        if (var_v0 < 0) {
            var_v0 = -var_v0;
        }
        if (var_v0 < 0xC9) {
            Zako_AddHitSphere_8005815C(temp_s1, 0x64, arg0->unk00, temp_a3, arg0->unk04, 0x201, 0x202);
        }
    }
}
