#include "ctx.h"
#include "game.h"
#include "gadget.h"

typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;

typedef struct UnkB {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} UnkB;

typedef struct UnkA {
    s32 unk0;
} UnkA;

typedef struct MainStruct {
    UnkA *unk0; // 0x00
    s32 unk04; // 0x04
    s32 unk08; // 0x08
    s32 unk0C; // 0x0C
    s32 unk10; // 0x10
    UnkB *boneMats;                     // 0x14 MATRIX * per bone (Player.boneMats)
    s32 unk18[18]; // 0x18
    s32 unk60[2]; // 0x60
    s32 unk68[38]; // 0x68
    s16 unk100; // 0x100
} MainStruct;

typedef struct Unk800EC300 {
    s32 dir[2];                         // 0x00 Player.dir (0x800EC300 = player + 0x60)
    s32 up[38];                         // 0x08 Player.yAxis (player + 0x68)
} Unk800EC300;

extern Game D_800EC410_game;
extern Unk800EC300 D_800EC300_playerDir;
extern s32 D_800E7DC0_projVerts[];
extern Gadgets D_800F51E0_gadgets;
extern s16 D_800F5234_captureTimer;
extern s32 D_800F5194_captureModelPos[];

extern void Matrix_FromDirYAxis_80014AA4(s32 *, s32 *, UnkB *, s32);
extern void Anim_DecodeFrame_80014D90(MainStruct *);
extern void Model_BuildBoneMats_80015524(MainStruct *, s32);
extern void Model_ProjectVerts_80016A80(MainStruct *);
extern void Model_Draw_80017CF4(UnkEC410Entry *, s32 *, MainStruct *);
extern void Capture_Draw_8007BD98(void);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Player_PlaySE_800689CC(s32);
extern void Camera_StartCaptureShot_8004BCBC(void);
extern void Capture_StartEffects_8006C704(void *);
extern void Player_SetMode_8007B3D4(s32);

void Capture_Update_8007C300(void) {
    s32 *base;
    MainStruct *p;

    base = D_800EC300_playerDir.dir;
    p = (MainStruct *)((u8 *)base - 0x60);
    Matrix_FromDirYAxis_80014AA4(base, D_800EC300_playerDir.up, p->boneMats, 0);
    Anim_DecodeFrame_80014D90(p);
    Model_BuildBoneMats_80015524(p, 3);
    Model_ProjectVerts_80016A80(p);
    Model_Draw_80017CF4((UnkEC410Entry *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, p);
    Capture_Draw_8007BD98();
    if (D_800F5234_captureTimer >= 13) {
        if ((D_800F5234_captureTimer % 5) == 0) {
            Pad_Vibrate_8001418C(1, 0xC8, 3);
        }
    } else if (D_800F5234_captureTimer >= 4) {
        Pad_Vibrate_8001418C(0, 1, 1);
    }
    switch (D_800F5234_captureTimer) {
    case 0x26:
        Player_PlaySE_800689CC(5);
        Camera_StartCaptureShot_8004BCBC();
        Capture_StartEffects_8006C704(D_800F5194_captureModelPos);
        break;
    case 0x25:
        D_800EC410_game.freezeFlags |= 0xE;
        break;
    case 9:
        Player_PlaySE_800689CC(6);
        break;
    }
    D_800F51E0_gadgets.captureTimer--;
    if (D_800F51E0_gadgets.captureTimer == 0) {
        Player_SetMode_8007B3D4(0);
    }
}
