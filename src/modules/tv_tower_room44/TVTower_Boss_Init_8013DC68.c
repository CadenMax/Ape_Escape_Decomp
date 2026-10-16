#include "ctx.h"
#include "game.h"
#include "tvtowerboss.h"

typedef struct Src {
    u16 type;                           // ZakoSpawn.type (0xC8 = the boss)
    s16 x;                              // ZakoSpawn.x: spawn position
    s16 y;                              // ZakoSpawn.y
    s16 z;                              // ZakoSpawn.z
    s32 spawnsOfs;                      // .ZED header +8: file offset of the spawn entries; read only through hdr (Src doubles as the header view); in a spawn entry this offset is ZakoSpawn.searchRadius, unused here
    u8 padC[0x14];
} Src;

extern TVBossCtl D_80143EF8_bossCtl;
extern Game D_800EC410_game;
extern u8 D_800AF920_stageActorOff;
extern s16 D_800E6A7E_zako0Status[];
extern TVBossActor D_80143D70_bossActors[];

extern s32 Save_ProgressByte_8009648C(s32);
extern void TVTower_BindActorModel_8013D1F0(s32, TVBossActor *, TVBossAnimRange **);
extern void TVTower_SetActorAnim_80140948(TVBossActor *, s32);
extern void Collision_Set_80071EA4(s32, s32 *, TVBossActor *);
extern void TVTower_Boss_InitDrones_8013F68C(void);
extern void TVTower_Boss_InitBomb_8013F130(void);
extern void TVTower_Boss_ClearGroundWaves_8013ECF4(void);
extern void TVTower_ClearDebris_8013D52C(void);
extern void TVTower_LoopSEAInit_8013DB98(void);
extern void TVTower_LoopSEBInit_8013DC00(void);

void TVTower_Boss_Init_8013DC68(void) {
    TVBossCtl *st;
    Src *hdr;
    Src *src;
    TVBossActor *o;
    s32 i;

    st = &D_80143EF8_bossCtl;
    st->waiting = 1;
    hdr = D_800EC410_game.zakoData;
    if (Save_ProgressByte_8009648C(0) == 5) {
        D_800AF920_stageActorOff = 1;
        return;
    }
    i = 0;
    o = D_80143D70_bossActors;
    D_800E6A7E_zako0Status[0] = 0;
    st->camKickTime = 0;
    st->pushTime = 0;
    st->timer = 0;
    st->itemDropped = 0;
    src = (Src *)((u8 *)D_800EC410_game.zakoData + hdr->spawnsOfs);
    for (; i < 2; i++, o++) {
        TVTower_BindActorModel_8013D1F0(i, o, &o->anims);
        o->posX = src[i].x;
        o->posY = src[i].y;
        o->posZ = src[i].z;
        o->animIdx = 0;
        o->pitch = 0;
        o->roll = 0;
        o->timer = 0x3C;
        o->hp = 6;
        o->frameCount = 0;
        o->missiles = 0;
        o->hidden = 0;
        o->dir.vx = 0x1000;
        o->dir.vy = 0;
        o->dir.vz = 0;
        if (src[i].type == 0xC8) {
            o->state = 0;
            TVTower_SetActorAnim_80140948(o, 2);
            o->dead = 0;
            o->hitCooldown = 0;
            Collision_Set_80071EA4(5, &o->posX, o);
            o->hitWord = 1;
            o->collFlags = -0x7EFE;
            o->radius = 0x4E2;
            o->height = 0x300;
        }
    }
    TVTower_Boss_InitDrones_8013F68C();
    TVTower_Boss_InitBomb_8013F130();
    TVTower_Boss_ClearGroundWaves_8013ECF4();
    TVTower_ClearDebris_8013D52C();
    TVTower_LoopSEAInit_8013DB98();
    TVTower_LoopSEBInit_8013DC00();
}
