#include "ctx.h"
#include "game.h"
#include "stageobj.h"

typedef struct UnkHeader {
    u16 unk0;
    u16 unk2;
    u16 modelOfs;                       // word offset of the model
    u16 unk6;
    u16 animOfs;                        // word offset of the animation data (minus 1)
    u16 unkA;
    u16 subModelOfs;                    // word offset of the kind-1 second model
    u16 unkE;
} UnkHeader;

extern Game D_800EC410_game;
extern StageObj *D_800B4E84_stageObj;
extern void *D_800B4E80_boatRiddenCb;
extern void *D_800B4E88_tankRiddenCb;
extern void *D_800B4E8C_boatIdleCb;
extern void *D_800B4E90_tankIdleCb;
extern u8 D_800E9D20_boneMats[];
extern u8 D_80141128_specterFactoryTankIdle[];
extern u8 D_8014085C_specterFactoryTankRidden[];
extern u8 D_801431B0_tvTowerTankIdle[];
extern u8 D_801428E4_tvTowerTankRidden[];
extern u8 D_80143F38_tvTowerBoatIdle[];
extern u8 D_801433F0_tvTowerBoatRidden[];
extern u8 D_801423AC_jungleRiverBoatIdle[];
extern u8 D_8014186C_jungleRiverBoatRidden[];
extern u8 D_8014163C_icicleCaveBoatIdle[];
extern u8 D_80140AFC_icicleCaveBoatRidden[];

extern StageObj *Mem_BumpAlloc_8008C298(s32);
extern void Model_Bind_80015AE0(void *, void *);
extern void Model_BindRigid_80015D30(void *, void *);

void StageObj_Init_8009B4AC(void *data, s32 kind) {
    UnkHeader *hdr = data;
    StageObj *o;

    o = Mem_BumpAlloc_8008C298(0xAC);
    D_800B4E84_stageObj = o;
    Model_Bind_80015AE0(o, (u32 *)hdr + hdr->modelOfs);
    o->dir.vy = 0;
    o->dir.vx = 0;
    o->dir.vz = 0x1000;
    o->yAxis.vz = 0;
    o->yAxis.vx = 0;
    o->yAxis.vy = 0x1000;
    o->animData = (s32)((u32 *)hdr + (hdr->animOfs + 1));
    o->boneMats = (s32)D_800E9D20_boneMats;
    o->remountDelay = 0;
    switch (D_800EC410_game.level) {
    case 21:
        D_800B4E90_tankIdleCb = D_80141128_specterFactoryTankIdle;
        D_800B4E88_tankRiddenCb = D_8014085C_specterFactoryTankRidden;
        break;
    case 22:
        D_800B4E90_tankIdleCb = D_801431B0_tvTowerTankIdle;
        D_800B4E88_tankRiddenCb = D_801428E4_tvTowerTankRidden;
        D_800B4E8C_boatIdleCb = D_80143F38_tvTowerBoatIdle;
        D_800B4E80_boatRiddenCb = D_801433F0_tvTowerBoatRidden;
        break;
    case 4:
    case 33:
        D_800B4E8C_boatIdleCb = D_801423AC_jungleRiverBoatIdle;
        D_800B4E80_boatRiddenCb = D_8014186C_jungleRiverBoatRidden;
        break;
    case 12:
        D_800B4E8C_boatIdleCb = D_8014163C_icicleCaveBoatIdle;
        D_800B4E80_boatRiddenCb = D_80140AFC_icicleCaveBoatRidden;
        break;
    }
    if (kind == 1) {
        Model_BindRigid_80015D30(o->extra.subModel, (u32 *)hdr + hdr->subModelOfs);
        o->hp = 6;
    }
}
