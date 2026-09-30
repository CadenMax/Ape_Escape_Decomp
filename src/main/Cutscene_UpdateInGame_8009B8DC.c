#include "ctx.h"
#include "cd.h"

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Sub4;

typedef struct {
    Sub4 unk0;
    u32 unk4;
    u8 unk8[0x10];
} Struct10;

typedef struct {
    Sub4 unk0;
    u32 unk4;
    u32 unk8;
} StructC2;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4;
} StructF5B60;

extern StructF5B60 D_800F5B60_cutsceneReq;
extern s32 D_800F4E90_hudPanelFlags;
extern CdManager D_800E3950_cd;

extern void Player_SetMode_8007B3D4(s32 arg0);
extern void Cd_FilePos_80012C0C(Struct10 *arg0, u16 arg1);
extern void Cd_Queue_80012360(s32 arg0, void *arg1, void *arg2, s32 arg3);
extern void Cutscene_DrawBars_8009BAA8(s32 arg0, s32 arg1, s16 arg2);
extern void func_801372A8(s32 arg0);

void Cutscene_UpdateInGame_8009B8DC(void) {
    StructC2 req;
    Struct10 pos;
    s32 state;
    s32 h;
    s32 h2;

    state = D_800F5B60_cutsceneReq.unk0;
    switch (state) {
    case 0:
        break;
    case 1:
        D_800F4E90_hudPanelFlags = 0;
        if (D_800F5B60_cutsceneReq.unk1 == 0) {
            Player_SetMode_8007B3D4(0xB);
            if (D_800E3950_cd.state == 0) {
                Cd_FilePos_80012C0C(&pos, 0x180);
                req.unk0 = pos.unk0;
                req.unk4 = 0x80136000;
                req.unk8 = pos.unk4 >> 11;
                Cd_Queue_80012360(0xE, &D_800E3950_cd.mode, D_800E3950_cd.result, 0);
                Cd_Queue_80012360(2, &req, D_800E3950_cd.result, 0);
                Cd_Queue_80012360(0x20, &req, D_800E3950_cd.result, (s32) &D_800F5B60_cutsceneReq.unk2);
                D_800F5B60_cutsceneReq.unk1 = state;
                D_800F5B60_cutsceneReq.unk4 = 0;
            }
        } else {
            h = D_800F5B60_cutsceneReq.unk4;
            if (h < 0xF0) {
                h += 0x10;
                D_800F5B60_cutsceneReq.unk4 = h;
            }
            Cutscene_DrawBars_8009BAA8(0x1E, 0x1E, D_800F5B60_cutsceneReq.unk4);
            if (D_800F5B60_cutsceneReq.unk2 != 0) {
                func_801372A8(D_800F5B60_cutsceneReq.unk3);
                D_800F5B60_cutsceneReq.unk0 = 2;
                D_800F5B60_cutsceneReq.unk4 = 0xF0;
                Cutscene_DrawBars_8009BAA8(0x1E, 0x1E, 0xF0);
            }
        }
        break;
    case 2:
        h2 = D_800F5B60_cutsceneReq.unk4;
        if (h2 > 0) {
            h2 -= 0x10;
            D_800F5B60_cutsceneReq.unk4 = h2;
            Cutscene_DrawBars_8009BAA8(0x1E, 0x1E, h2);
        } else {
            *(s32 *) &D_800F5B60_cutsceneReq = 0;
            D_800F4E90_hudPanelFlags = 0x32;
            Player_SetMode_8007B3D4(0);
        }
        break;
    }
}
