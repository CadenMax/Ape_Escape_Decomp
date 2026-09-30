#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 unk6;
} Unk800E7860;

typedef struct {
    u8 pad0[0x12];
    u8 unk12;
} Unk800E7890;

extern Unk800E7860 D_800E7860_zakoGen;
extern Unk800E7890 D_800E7890_zakoCtl;
extern Zako D_800E6A20_zako[];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;

extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern s32 Zako_SpawnType_80056BE4(s32 arg0, s32 arg1, s32 arg2);
extern s32 Player_WithinXZ_80057114(s32, s32, s16);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);

void Zako_Generator3_80057CD0(void) {
    s32 sp[3];
    Zako *m;
    s16 angle;
    u16 var_s1;
    u16 var_s3;
    u16 var_s4;
    u16 rnd;

    if (D_800E7890_zakoCtl.unk12 == 1) {
        if (D_800E7860_zakoGen.unk4 == 0) {
            rnd = D_800AE9D0_rand1 * 5 + 1;
            D_800E7860_zakoGen.unk6 = 0;
            D_800E7860_zakoGen.unk4 = 2;
            D_800AE9D0_rand1 = rnd;
            D_800E7860_zakoGen.unk3 = (rnd >> 8) % D_800E7860_zakoGen.unk4;
        }
        D_800E7890_zakoCtl.unk12 = 0;
    }

    if (D_800E7860_zakoGen.unk4 != 0) {
        if (D_800E7860_zakoGen.unk6 == 0) {
            rnd = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = rnd;
            angle = (((rnd >> 8) << 12) / 255) % 4096;
            m = &D_800E6A20_zako[D_800E7860_zakoGen.unk2];
            var_s3 = m->homeX;
            var_s4 = m->homeZ;
            if (D_800E7860_zakoGen.unk4 != D_800E7860_zakoGen.unk3) {
                rnd = D_800AE9D2_rand2 * 5 + 1;
                var_s1 = (rnd >> 8) + 0x320;
                D_800AE9D2_rand2 = rnd;
            } else if (Player_WithinXZ_80057114((s16) var_s3, (s16) var_s4, m->areaRadius) != 0) {
                var_s1 = m->areaRadius;
            } else if (Player_WithinXZ_80057114(m->homeX, m->homeZ, m->searchRadius) != 0) {
                var_s3 = D_800EC2A0_player.posX;
                var_s4 = D_800EC2A0_player.posZ;
                rnd = D_800AE9D2_rand2 * 5 + 1;
                var_s1 = (rnd >> 8) + 0x64;
                D_800AE9D2_rand2 = rnd;
            } else {
                var_s1 = (s16) m->searchRadius / 2;
            }
            sp[0] = (s16) var_s3 + ((func_8002FB70(angle) * (s16) var_s1) >> 12);
            sp[2] = (s16) var_s4 + ((func_8002FC40(angle) * (s16) var_s1) >> 12);
            sp[1] = Ground_GetHeight_80043420(sp[0], m->homeY, sp[2]);
            m->groundY = sp[1];
            m->flags.w |= 0x100;
            if (Zako_SpawnType_80056BE4(0x3D, (s32) sp, D_800E7860_zakoGen.unk2) != 0) {
                D_800E7860_zakoGen.unk1++;
            }
            D_800E7860_zakoGen.unk6 = 10;
            D_800E7860_zakoGen.unk4--;
        }
        D_800E7860_zakoGen.unk6--;
    }
}
