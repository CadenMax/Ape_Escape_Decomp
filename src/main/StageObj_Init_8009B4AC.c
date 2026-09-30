#include "ctx.h"
#include "game.h"
#include "stageobj.h"

typedef struct UnkHeader {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
} UnkHeader;

extern Game D_800EC410_game;
extern StageObj *D_800B4E84_stageObj;
extern void *D_800B4E80_boatRiddenCb;
extern void *D_800B4E88_tankRiddenCb;
extern void *D_800B4E8C_boatIdleCb;
extern void *D_800B4E90_tankIdleCb;
extern u8 D_800E9D20_boneMats[];
extern u8 D_80141128[];
extern u8 D_8014085C[];
extern u8 D_801431B0[];
extern u8 D_801428E4[];
extern u8 D_80143F38[];
extern u8 D_801433F0[];
extern u8 D_801423AC[];
extern u8 D_8014186C[];
extern u8 D_8014163C[];
extern u8 D_80140AFC[];

extern StageObj *Mem_BumpAlloc_8008C298(s32);
extern void Model_Bind_80015AE0(void *, void *);
extern void Model_BindRigid_80015D30(void *, void *);

void StageObj_Init_8009B4AC(void *arg0x, s32 arg1) {
    UnkHeader *arg0 = arg0x;
    StageObj *o;

    o = Mem_BumpAlloc_8008C298(0xAC);
    D_800B4E84_stageObj = o;
    Model_Bind_80015AE0(o, (u32 *)arg0 + arg0->unk4);
    o->dir.vy = 0;
    o->dir.vx = 0;
    o->dir.vz = 0x1000;
    o->up.vz = 0;
    o->up.vx = 0;
    o->up.vy = 0x1000;
    o->animData = (s32)((u32 *)arg0 + (arg0->unk8 + 1));
    o->boneMats = (s32)D_800E9D20_boneMats;
    o->remountDelay = 0;
    switch (D_800EC410_game.level) {
    case 21:
        D_800B4E90_tankIdleCb = D_80141128;
        D_800B4E88_tankRiddenCb = D_8014085C;
        break;
    case 22:
        D_800B4E90_tankIdleCb = D_801431B0;
        D_800B4E88_tankRiddenCb = D_801428E4;
        D_800B4E8C_boatIdleCb = D_80143F38;
        D_800B4E80_boatRiddenCb = D_801433F0;
        break;
    case 4:
    case 33:
        D_800B4E8C_boatIdleCb = D_801423AC;
        D_800B4E80_boatRiddenCb = D_8014186C;
        break;
    case 12:
        D_800B4E8C_boatIdleCb = D_8014163C;
        D_800B4E80_boatRiddenCb = D_80140AFC;
        break;
    }
    if (arg1 == 1) {
        Model_BindRigid_80015D30(o->extra.subModel, (u32 *)arg0 + arg0->unkC);
        o->hp = 6;
    }
}
