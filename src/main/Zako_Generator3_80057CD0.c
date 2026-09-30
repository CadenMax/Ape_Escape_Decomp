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
    s32 pos[3];
    Zako *z;
    s16 angle;
    u16 dist;
    u16 cx;
    u16 cz;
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
            z = &D_800E6A20_zako[D_800E7860_zakoGen.unk2];
            cx = z->homeX;
            cz = z->homeZ;
            if (D_800E7860_zakoGen.unk4 != D_800E7860_zakoGen.unk3) {
                rnd = D_800AE9D2_rand2 * 5 + 1;
                dist = (rnd >> 8) + 0x320;
                D_800AE9D2_rand2 = rnd;
            } else if (Player_WithinXZ_80057114((s16) cx, (s16) cz, z->areaRadius) != 0) {
                dist = z->areaRadius;
            } else if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->searchRadius) != 0) {
                cx = D_800EC2A0_player.posX;
                cz = D_800EC2A0_player.posZ;
                rnd = D_800AE9D2_rand2 * 5 + 1;
                dist = (rnd >> 8) + 0x64;
                D_800AE9D2_rand2 = rnd;
            } else {
                dist = (s16) z->searchRadius / 2;
            }
            pos[0] = (s16) cx + ((func_8002FB70(angle) * (s16) dist) >> 12);
            pos[2] = (s16) cz + ((func_8002FC40(angle) * (s16) dist) >> 12);
            pos[1] = Ground_GetHeight_80043420(pos[0], z->homeY, pos[2]);
            z->groundY = pos[1];
            z->flags.w |= 0x100;
            if (Zako_SpawnType_80056BE4(0x3D, (s32) pos, D_800E7860_zakoGen.unk2) != 0) {
                D_800E7860_zakoGen.unk1++;
            }
            D_800E7860_zakoGen.unk6 = 10;
            D_800E7860_zakoGen.unk4--;
        }
        D_800E7860_zakoGen.unk6--;
    }
}
