#include "ctx.h"
#include "game.h"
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
} Struct7860;

extern Struct7860 D_800E7860;
extern Zako D_800E6A20_zako[];
extern Player D_800EC2A0_player;
extern Game D_800EC410;
extern u16 D_800AE9D0;
extern u16 D_800AE9D2;

extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern s32 Zako_SpawnType_80056BE4(s32 arg0, s32 arg1, s32 arg2);

void Zako_Generator2_80057A48(void) {
    Zako *p;
    s32 angle;

    if (D_800E7860.unk6 != 0) {
        D_800E7860.unk6--;
    }
    if (D_800E7860.unk1 < 3 && D_800E7860.unk6 == 0) {
        p = &D_800E6A20_zako[D_800E7860.unk2];
        angle = Vec_Length_80046638(D_800EC2A0_player.posX - p->homeX, 0, D_800EC2A0_player.posZ - p->homeZ);
        if (p->type == 0x2E && Zako_SpawnType_80056BE4(p->type, 0, D_800E7860.unk2) != 0) {
            D_800AE9D2 = D_800AE9D2 * 5 + 1;
            D_800E7860.unk6 = (((D_800AE9D2 >> 8) * 15) >> 7) + 0x1E;
            D_800E7860.unk1++;
        } else if (angle < p->searchRadius && p->areaRadius < angle &&
                   Zako_SpawnType_80056BE4(p->type, 0, D_800E7860.unk2) != 0) {
            if (D_800EC410.room == 0x2C) {
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                D_800E7860.unk6 = (D_800AE9D0 >> 8) + 0xF0;
            } else {
                D_800E7860.unk6 = 0;
            }
            D_800E7860.unk1++;
        }
    }
}
