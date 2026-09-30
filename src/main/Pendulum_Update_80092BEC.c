#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
} Struct92BEC;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
} Struct92BEC_Out;

extern Game D_800EC410_game;
extern s32 D_800EC2C8_playerPosY;
extern RoomModel *D_800B4E24_roomModels;

extern s32 func_8002FC40(s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void Sound_PlaySEAt_80087AF8(s32, Struct92BEC_Out *);
extern void Gimmick_HazardBox_80091E04(s16, Struct92BEC_Out *, s32);

s32 Pendulum_Update_80092BEC(Struct92BEC *p) {
    SVECTOR sv;
    SVECTOR ofs;
    MATRIX mtx;
    Struct92BEC_Out box;
    s32 angle;

    sv.vz = 0;
    sv.vy = 0;
    sv.vx = 0;

    switch (p->unk2) {
    case 0:
        p->unk6++;
        if (p->unkA < (s16) p->unk6) {
            p->unk2 = 1;
            p->unk6 = 0;
            angle = p->unkE / 2;
        } else {
            angle = (-p->unkE / 2) * func_8002FC40(((s16) p->unk6 << 11) / p->unkA) / 4096;
        }
        break;
    case 1:
        p->unk6++;
        if (p->unkA < (s16) p->unk6) {
            p->unk2 = 0;
            p->unk6 = 0;
            angle = -p->unkE / 2;
        } else {
            angle = (p->unkE / 2) * func_8002FC40(((s16) p->unk6 << 11) / p->unkA) / 4096;
        }
        break;
    }

    if (p->unkC >= 0) {
        if (p->unk8 == 0) {
            sv.vx = angle;
        } else {
            sv.vz = angle;
        }
        func_8002FCE0(&sv, &mtx);
        sv.vx = 0;
        sv.vy = p->unk12;
        sv.vz = 0;
        func_800300D0(&mtx, &sv, &ofs);
        box.unk0 = D_800B4E24_roomModels[p->unkC].posX + ofs.vx;
        box.unk2 = D_800B4E24_roomModels[p->unkC].posY + ofs.vy;
        box.unk4 = D_800B4E24_roomModels[p->unkC].posZ + ofs.vz;
        box.unk6 = p->unk10;
        box.unk8 = p->unk10;
        box.unkA = p->unk10;
        Gimmick_HazardBox_80091E04(4, &box, p->unk10);
        *(MATRIX *)D_800B4E24_roomModels[p->unkC].mtx = mtx;
        if (p->unk6 == p->unkA / 2) {
            if (D_800EC410_game.room == 0x3C) {
                if (D_800EC2C8_playerPosY < -0xB00) {
                    Sound_PlaySEAt_80087AF8(0xB4, &box);
                }
            } else if (D_800EC410_game.room == 0x17) {
                Sound_PlaySEAt_80087AF8(0xB2, &box);
            }
        }
    }
    return 0;
}
