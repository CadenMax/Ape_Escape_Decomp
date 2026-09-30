#include "ctx.h"
#include "game.h"

typedef struct State {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[4];
    s16 unk8;
    u8 padA[2];
    u8 unkC;
    u8 unkD;
} State;

typedef struct Src {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    u8 padC[0x14];
} Src;

typedef struct Obj {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0xB];
    u8 unk71;
    u8 pad72[6];
    s16 unk78;
    u8 pad7A;
    u8 unk7B;
    u8 pad7C[0x24];
    s32 unkA0;
    s32 unkA4;
    u8 padA8[0x5];
    u8 unkAD;
    u8 unkAE;
    u8 unkAF;
    u8 padB0[2];
    s16 unkB2;
    u8 padB4[6];
    u8 unkBA;
    u8 padBB;
    s32 unkBC;
    u8 padC0[4];
} Obj;

typedef struct Obj2 {
    u8 pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
} Obj2;

extern State D_80143EF8_bossCtl;
extern Game D_800EC410_game;
extern u8 D_800AF920_stageActorOff;
extern s16 D_800E6A7E_zako0Status[];
extern Obj D_80143D70_bossActors[];

extern s32 Save_ProgressByte_8009648C(s32);
extern void TVTower_BindActorModel_8013D1F0(s32, Obj *, u8 *);
extern void TVTower_SetActorAnim_80140948(Obj *, s32);
extern void Collision_Set_80071EA4(s32, s32 *, Obj *);
extern void TVTower_Boss_InitDrones_8013F68C(void);
extern void TVTower_Boss_InitBomb_8013F130(void);
extern void TVTower_Boss_ClearGroundWaves_8013ECF4(void);
extern void TVTower_ClearDebris_8013D52C(void);
extern void TVTower_LoopSEAInit_8013DB98(void);
extern void TVTower_LoopSEBInit_8013DC00(void);

void TVTower_Boss_Init_8013DC68(void) {
    State *st;
    Src *hdr;
    Src *src;
    Obj *o;
    s32 i;

    st = &D_80143EF8_bossCtl;
    st->unkC = 1;
    hdr = D_800EC410_game.zakoData;
    if (Save_ProgressByte_8009648C(0) == 5) {
        D_800AF920_stageActorOff = 1;
        return;
    }
    i = 0;
    o = D_80143D70_bossActors;
    D_800E6A7E_zako0Status[0] = 0;
    st->unk3 = 0;
    st->unk2 = 0;
    st->unk8 = 0;
    st->unkD = 0;
    src = (Src *)((u8 *)D_800EC410_game.zakoData + hdr->unk8);
    for (; i < 2; i++, o++) {
        TVTower_BindActorModel_8013D1F0(i, o, (u8 *)o + 0x74);
        o->unk24 = src[i].unk2;
        o->unk28 = src[i].unk4;
        o->unk2C = src[i].unk6;
        o->unk78 = 0;
        o->unkA0 = 0;
        o->unkA4 = 0;
        o->unkB2 = 0x3C;
        o->unkAF = 6;
        o->unkBC = 0;
        o->unk7B = 0;
        o->unkBA = 0;
        o->unk60 = 0x1000;
        o->unk62 = 0;
        o->unk64 = 0;
        if (src[i].unk0 == 0xC8) {
            o->unk71 = 0;
            TVTower_SetActorAnim_80140948(o, 2);
            o->unkAD = 0;
            o->unkAE = 0;
            Collision_Set_80071EA4(5, &o->unk24, o);
            ((Obj2 *)o)->unk48 = 1;
            ((Obj2 *)o)->unk4A = -0x7EFE;
            ((Obj2 *)o)->unk44 = 0x4E2;
            ((Obj2 *)o)->unk46 = 0x300;
        }
    }
    TVTower_Boss_InitDrones_8013F68C();
    TVTower_Boss_InitBomb_8013F130();
    TVTower_Boss_ClearGroundWaves_8013ECF4();
    TVTower_ClearDebris_8013D52C();
    TVTower_LoopSEAInit_8013DB98();
    TVTower_LoopSEBInit_8013DC00();
}
