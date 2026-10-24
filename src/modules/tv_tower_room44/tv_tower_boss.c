// tv_tower_boss.c: the TV Tower boss (room 0x44), 0x8013D1F0-0x80143250, TVTower_BindActorModel_8013D1F0 ..
// TVTower_Boss_Update_80140D60 in address order (47 functions). One of the developers' original files, recovered
// from the link layout: it starts right after the data of the object before it (0x8013D1A0-0x8013D1F0): this linker
// places each object's rodata, data and bss right behind its code, as Sony's LIBMCX objects in bns.00E000 show, so
// data between two runs of code ends an object; it runs to the end of the module's code, where the data begins
// (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 12 of its function starts could begin an
// object unseen (16-aligned, no padding before them); none of them shows anything either way, so it is one file as
// far as the layout shows. The file name is ours: no string in the module names a source file. It builds in 2 parts
// (docs/build.md), because no single setting of this build reproduces the whole file: most of it with GCC 2.8.1 -O2
// -G0 -mhard-float and gas; TVTower_Boss_Update_80140D60: GCC 2.8.1 -O2 -G0 -mhard-float with maspsx.
#include "ctx.h"
#include "game.h"
#include "roomgrid.h"
#include "player.h"
#include "tvtowerboss.h"
#include "inline_n.h"

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct Header {
    s32 unk0;
    s32 unk4;
    s32 spawnsOfs;                      // .ZED header +8: file offset of the spawn entries
} Header;

typedef struct Elem {
    s32 pad[6];
    s32 modelOfs;                       // .ZED offset of this entry's model data
    s32 animOfs;                        // .ZED offset of this entry's animation block (u16 count, then the {start, end} table)
} Elem;

typedef struct Obj {
    u8 pad[0x18];
    void *animData;                     // object header animData (player.h 0x18): the data after the anim table
} Obj;

typedef struct Model {
    u8 pad0[8];
    u16 colourCount;                    // colour count (Model_BindAuto Hdr.colourCount)
    u16 unkA;
    u32 colours[1];                     // CVECTOR colour words after the header (+0xC), lit by the GTE
} Model;

typedef struct Actor {
    Model *model;                       // model header (object header +0x00)
    s32 unk4;
    s32 prims;                          // polygon list passed to Model_EmitPrims
} Actor;

typedef struct Scratch {
    u32 cols[240];                      // colours the prim emitters read (scratchpad 0x1F800000): GTE-lit model colours, plus the tint when nonzero
    s16 fogScale;                       // scratchpad draw block +0x3C0
    s16 fogStart;                       // scratchpad draw block +0x3C2
    s16 clutOffset;                     // scratchpad draw block +0x3C4 (0 here)
    s16 uvOffset;                       // scratchpad draw block +0x3C6 (0 here)
    u8 pad3C8[0x2C];
    u8 emitFlags;                       // scratchpad draw block +0x3F4 (6 here, as Model_DrawWithClut)
} Scratch;

typedef struct AddAttackShapeObj {
    s32 x;
    s32 y;
    s32 z;
    s32 moveX;                          // CollisionShape.moveX (not used here)
    s32 moveY;                          // CollisionShape.moveY (not used here)
    s32 moveZ;                          // CollisionShape.moveZ (not used here)
    s32 unk18;
    s32 unk1C;
    s16 radius;                         // CollisionShape.radius (the radius parameter)
    s16 height;                         // CollisionShape.height (not written here)
    s16 unk24;
    s16 flags;                          // CollisionShape.flags (the collFlags parameter)
} AddAttackShapeObj;

typedef struct Emitter {
    AddAttackShapeObj *obj;
    s16 x;
    s16 y;
    s16 z;
} Emitter;

typedef struct SparkSrc {
    u16 x;
    u16 y;
    u16 z;
} SparkSrc;

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
    u32 c2;
    u32 xy2;
} PolyG3;

typedef struct {
    Tag tag;
    u32 code;
} Tpage;

typedef struct {
    SVECTOR v[3];
    u8 pad[8];
} Tri;

typedef struct {
    MATRIX m;
    MATRIX base;
    SVECTOR rot;
    Tri tri[4];
    u32 sxy[3];
    s32 otz;
} UpdateDebrisScratch;

typedef struct Src {
    u16 type;                           // ZakoSpawn.type (0xC8 = the boss)
    s16 x;                              // ZakoSpawn.x: spawn position
    s16 y;                              // ZakoSpawn.y
    s16 z;                              // ZakoSpawn.z
    s32 spawnsOfs;                      // .ZED header +8: file offset of the spawn entries; read only through hdr (Src doubles as the header view); in a spawn entry this offset is ZakoSpawn.searchRadius, unused here
    u8 padC[0x14];
} Src;

typedef struct SpawnStreaks8Actor {
    char pad[0x74];
    s32 unk74;
} SpawnStreaks8Actor;

typedef struct {
    u32 addr:24;
    u32 len:8;
} P_TAG;

typedef struct {
    P_TAG tag;
    u32 code;
    u32 xy;
    u32 wh;
} MY_TILE;

typedef struct {
    P_TAG tag;
    u32 code;
} MY_DR_MODE;

typedef struct Entity {
    u16 x;
    u16 y;
    u16 z;
} Entity;

typedef struct Vec3s {
    u16 x;
    u16 y;
    u16 z;
} Vec3s;

typedef struct {
    Tag tag;
    u32 tpage;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
} LineG2T;

typedef struct {
    u8 data[0x4078];
} Buffer;

typedef struct Tbl {
    s16 f0;
    s16 f1;
    s16 f2;
    s16 f3;
} Tbl;

typedef struct Q {
    s32 a[4];
} Q;

typedef struct Cam {
    s16 cx;
    s16 cy;
    s16 cz;
    s16 pad6;
    s16 tx;
    s16 ty;
    s16 tz;
    s16 padE;
    s16 px;
    s16 py;
    s16 pz;
} Cam;

typedef struct Rect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    u8 pad[0x24];
    s16 unk24;
} Hit;

extern Game D_800EC410_game;
extern u8 *D_80143D50_actorModels[];
extern u16 *D_80143D60_actorAnims[];
extern Player D_800EC2A0_player;
extern TVBossDebris D_80143F08_debris[];
extern u16 D_800AE9D0_rand1;
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern s16 D_800EC388_playerCookies;
extern u8 D_800F5281_slingAmmoFlash;
extern s32 D_801442C8_loopSEA;
extern s32 D_801442CC_loopSEB;
extern TVBossCtl D_80143EF8_bossCtl;
extern u8 D_800AF920_bossOff;
extern s16 D_800E6A7E_zako0Status[];
extern TVBossActor D_80143D70_bossActors;
extern u8 D_80143718_effectScripts[];
extern TVBossMissile D_801442D0_missiles[];
extern VECTOR T_80143250;
extern u8 D_800F4D00_itemModel1[];
extern u8 D_800E7DC0_projVerts[];
extern TVBossStreak D_80144370_chargeStreaks[];
extern u32 D_80143A9C_chargeStreakColors[];
extern MATRIX D_800E9F80_boneMat19[2];
extern TVBossGroundWave D_80144570_groundWaves[];
extern Tbl D_80143AA4_groundWaveParams[];
extern TVBossBomb D_80144598_bomb[];
extern u8 D_800B1CB4_ringTemplates[];
extern u8 D_801439F4_bombBlastRings[];
extern Q D_80143260_bombScale;
extern TVBossDrone D_80143AF0_drones[];
extern u8 D_801438A4_droneBurstRing[];
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69D6_camSlingshotAim;
extern u8 D_80143F04_waitingFlag;
extern u8 D_80143F05_itemDropped;
extern u8 D_80143850_frontRing[];
extern SVECTOR D_80143AC4_divePoints[];
extern u8 D_80143754_shakeRing[];
extern u8 D_801437A8_explodeRings[];
extern u8 D_8014394C_chargeRings[];
extern u8 D_801438F8_groundWaveRing[];

extern void Model_BindAuto_80015BC0(Obj *, void *);
extern void Model_EmitPrims_800180D8(s32 *, s32, s32 *);
extern AddAttackShapeObj *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, VECTOR *, TVBossDrone *);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void Items_Drop_80083B78(s32, s32, s32, s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32 arg0, s32 arg1);
extern s32 Save_ProgressByte_8009648C(s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32 arg0);
extern void *memset(void *, int, int);
extern void Shadow_Draw_8001F624(VECTOR *, s32, s32, s32);
extern void Matrix_FromDir_8001486C(SVECTOR *, MATRIX *);
extern void ScaleMatrix(MATRIX *, void *);
extern void Model_ProjectRigid_800161E0(void *, MATRIX *, void *);
extern void Model_Draw_80017CF4(void *, void *, void *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixZ(s32, MATRIX *);
extern void Matrix_RotateY_80014770(s32, MATRIX *);
extern s32 RotTransPers(SVECTOR *, s32 *, s32 *, s32 *);
extern void Model_PoseBones_800157A0(TVBossActor *, s32);
extern void Model_ProjectVerts_80016A80(TVBossActor *);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, SVECTOR *);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void Target_Add_8007CDE8(SVECTOR *);
extern void Collision_Remove_80072078(VECTOR *);
extern void Target_Remove_8007CE24(SVECTOR *);
extern s32 rsin(s32);
extern s32 rcos(s32);
extern void Camera_FollowStep_80049614(void *, s32);
extern void Slingshot_AimMarker_8004AF98(void *);
extern void Camera_EaseAt_80047578(void *, s32, s32, s32);
extern void Camera_EaseEye_80047484(void *, s32, s32, s32);
extern void Camera_AddShift_80047740(s32, s32, s32);
extern Hit *Collision_GetShape_800721D0(s32);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void Player_SetMode_8007B3D4(s32);
extern void Camera_EndSlingshotAim_8004B530(void);
extern u32 SquareRoot0(s32);
extern void RotMatrixY(s32, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);

void TVTower_Boss_ClearGroundWaves_8013ECF4(void);
void TVTower_Boss_InitBomb_8013F130(void);
void TVTower_Boss_InitDrones_8013F68C(void);
void TVTower_SetActorAnim_80140948(TVBossActor *obj, s32 anim);
void TVTower_Boss_StartTakeoff_8014097C(TVBossActor *self);

// ---- Models and attack shapes ---------------------------------------------

void TVTower_BindActorModel_8013D1F0(s32 idx, Obj *obj, void **animOut) {
    Header *h;
    Elem *e;
    u16 *p;
    u8 *q;
    u8 *base;

    h = D_800EC410_game.zakoData;
    base = (u8 *)h + h->spawnsOfs;
    D_80143D50_actorModels[idx] = (u8 *)h + ((Elem *)(base + (idx * 0x20)))->modelOfs;
    e = (Elem *)(base + (idx * 0x20));
    D_80143D60_actorAnims[idx] = p = (u16 *)((u8 *)D_800EC410_game.zakoData + e->animOfs);
    q = (u8 *)p + 4;
    *animOut = q;
    obj->animData = q + (*p * 4);
    Model_BindAuto_80015BC0(obj, D_80143D50_actorModels[idx]);
}

void TVTower_EmitModelTinted_8013D290(s32 *ot, s32 *verts, Actor *actor, s32 tint) {
    Scratch *sp = (Scratch *)0x1F800000;
    s32 temp = actor->prims;
    s32 i;
    u32 *src;
    u32 *dst;

    if (tint == 0) {
        dst = sp->cols;
        src = actor->model->colours;

        for (i = 0; i < actor->model->colourCount; i++) {
            gte_ldirv(0x1000, 0, 0);
            gte_ldrgb(&src[i]);
            gte_cc();
            gte_strgb(&dst[i]);
        }
    } else {
        dst = sp->cols;
        src = actor->model->colours;

        for (i = 0; i < actor->model->colourCount; i++) {
            gte_ldirv(0x800, 0, 0);
            gte_ldrgb(&src[i]);
            gte_cc();
            gte_strgb(&dst[i]);
            dst[i] += tint;
        }
    }

    sp->uvOffset = 0;
    sp->clutOffset = 0;
    sp->emitFlags = 6;
    sp->fogScale = D_800EC060_roomGrid.fogScale;
    sp->fogStart = D_800EC060_roomGrid.fogStart;
    Model_EmitPrims_800180D8(ot, temp, verts);
}

void TVTower_AddAttackShape_8013D3EC(Emitter *em, s32 owner, s32 radius, s16 hitWord, s16 collFlags) {
    s32 dx;
    s32 dz;
    AddAttackShapeObj *obj;

    dx = D_800EC2A0_player.posX - em->x;
    dz = D_800EC2A0_player.posZ - em->z;
    if (((dx * dx) + (dz * dz)) > 0x24000) {
        em->obj = 0;
        return;
    }

    obj = Collision_AllocShape_80072280();
    em->obj = obj;
    if (obj != 0) {
        obj->x = em->x;
        em->obj->y = em->y;
        em->obj->z = em->z;
        em->obj->radius = radius;
        em->obj->unk24 = hitWord | 1;
        em->obj->flags = collFlags;
        Collision_Set_80071EA4(7, (VECTOR *)em->obj, (TVBossDrone *)owner);
    }
}

void TVTower_AddAttackShapeNoAttack_8013D500(int a0, int a1, int a2, s16 a3) {
    TVTower_AddAttackShape_8013D3EC((Emitter *)a0, a1, a2, 0, (s16)a3);
}

// ---- Debris ---------------------------------------------------------------

void TVTower_ClearDebris_8013D52C(void) {
    s32 i;

    for (i = 79; i >= 0; i--) {
        D_80143F08_debris[i].life = 0;
    }
}

void TVTower_SpawnDebris_8013D554(SparkSrc *src) {
    s32 i;
    u16 x;
    u16 y;
    u16 z;

    x = src->x;
    y = src->y;
    z = src->z;

    for (i = 79; i >= 0; i--) {
        D_80143F08_debris[i].life = ((RND() >> 8) & 0x1F) + 0x28;
        D_80143F08_debris[i].x = x + (((RND() >> 8) - 0x80) * 2);
        D_80143F08_debris[i].y = y - (((RND() >> 8) - 0x80) * 2);
        D_80143F08_debris[i].z = z + (((RND() >> 8) - 0x80) * 2);
        D_80143F08_debris[i].vx = ((s32) ((RND() >> 8) - 0x80)) / 2;
        D_80143F08_debris[i].vy = -((RND() >> 8) & 0x3F) - 0x20;
        D_80143F08_debris[i].vz = ((s32) ((RND() >> 8) - 0x80)) / 2;
    }
}

void TVTower_UpdateDebris_8013D6BC(void) {
    UpdateDebrisScratch *sp = (UpdateDebrisScratch *)0x1F800000;
    TVBossDebris *p;
    PolyG3 *prim;
    Tag *ot;
    s32 i;
    s32 v;

    sp->base = D_800E7980_viewMatrix;
    prim = (PolyG3 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    v = 0x18;
    sp->tri[0].v[0].vx = -v;
    sp->tri[0].v[0].vy = -v;
    sp->tri[0].v[0].vz = 0;
    sp->tri[0].v[1].vx = v;
    sp->tri[0].v[1].vy = -v;
    sp->tri[0].v[1].vz = 0;
    sp->tri[0].v[2].vx = 0;
    sp->tri[0].v[2].vy = v;
    sp->tri[0].v[2].vz = 0;
    sp->tri[1].v[0].vx = -v * 2;
    sp->tri[1].v[0].vy = -v * 2;
    sp->tri[1].v[0].vz = 0;
    sp->tri[1].v[1].vx = v * 2;
    sp->tri[1].v[1].vy = -v * 2;
    sp->tri[1].v[1].vz = 0;
    sp->tri[1].v[2].vx = 0;
    sp->tri[1].v[2].vy = v * 2;
    sp->tri[1].v[2].vz = 0;
    sp->tri[2].v[0].vx = -v / 3;
    sp->tri[2].v[0].vy = -v * 2;
    sp->tri[2].v[0].vz = 0;
    sp->tri[2].v[1].vx = v / 3;
    sp->tri[2].v[1].vy = -v * 2;
    sp->tri[2].v[1].vz = 0;
    sp->tri[2].v[2].vx = 0;
    sp->tri[2].v[2].vy = v * 3;
    sp->tri[2].v[2].vz = 0;
    sp->tri[3].v[0].vx = -v / 2;
    sp->tri[3].v[0].vy = -v / 2;
    sp->tri[3].v[0].vz = 0;
    sp->tri[3].v[1].vx = v / 2;
    sp->tri[3].v[1].vy = -v / 2;
    sp->tri[3].v[1].vz = 0;
    sp->tri[3].v[2].vx = 0;
    sp->tri[3].v[2].vy = v / 2;
    sp->tri[3].v[2].vz = 0;

    for (i = 79; i >= 0; i--) {
        p = &D_80143F08_debris[i];
        if (p->life != 0) {
            p->life--;
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            p->vy += 3;
            sp->rot.vx = p->life << 7;
            sp->rot.vy = p->life << 7;
            sp->rot.vz = p->life << 7;
            RotMatrixZYX(&sp->rot, &sp->m);
            sp->m.t[0] = p->x;
            sp->m.t[1] = p->y;
            sp->m.t[2] = p->z;
            CompMatrix(&sp->base, &sp->m, &sp->m);
            SetRotMatrix(&sp->m);
            SetTransMatrix(&sp->m);
            gte_ldv3c(&sp->tri[i & 3]);
            gte_rtpt();
            gte_stsxy3c(sp->sxy);
            gte_stszotz(&sp->otz);

            if ((u32)(sp->otz - 1) < 0xFFF) {
                prim->tag.len = 6;
                prim->c0 = 0x32808080;
                prim->c1 = 0x404040;
                prim->c2 = 0;
                prim->xy0 = sp->sxy[0];
                prim->xy1 = sp->sxy[1];
                prim->xy2 = sp->sxy[2];
                prim->tag.addr = ot[sp->otz].addr;
                ot[sp->otz].addr = (u32)prim;
                prim++;
            }
        }
    }

    ((Tpage *)prim)->tag.len = 1;
    ((Tpage *)prim)->code = 0xE1000200;
    ((Tpage *)prim)->tag.addr = ot[0].addr;
    ot[0].addr = (u32)prim;
    prim = (PolyG3 *)((Tpage *)prim + 1);
    D_800EC410_game.prim = prim;
}

// ---- Rumble and item drop -------------------------------------------------

void TVTower_VibrateHit_8013DA8C(void) {
    Pad_Vibrate_8001418C(1, 0xC8, 0xA);
}

void TVTower_VibrateWeak_8013DAB4(void) {
    Pad_Vibrate_8001418C(1, 0x3C, 2);
}

void TVTower_VibrateStrong_8013DADC(void) {
    Pad_Vibrate_8001418C(1, 0x78, 2);
}

void TVTower_Boss_DropItem_8013DB04(s32 pos) {
    s32 item;
    u32 r;

    item = 1;

    if (D_800EC388_playerCookies >= 3) {
        r = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = r;

        if ((r >> 8) & 1) {
            item = 6;

            if (D_800EC410_game.slingFlashMax == D_800F5281_slingAmmoFlash) {
                item = 3;
            }
        }
    }

    Items_Drop_80083B78(item, pos, 3, 0);
}

// ---- Looping sounds -------------------------------------------------------

void TVTower_LoopSEAInit_8013DB98(void) {
    D_801442C8_loopSEA = -1;
}

void TVTower_LoopSEAStart_8013DBA8(s32 se) {
    D_801442C8_loopSEA = Sound_PlayLooped_800879B8(0, se);
}

void TVTower_LoopSEAStop_8013DBD0(s32 sound) {
    if (D_801442C8_loopSEA != -1) {
        Sound_StopSE_80088144(sound, D_801442C8_loopSEA);
    }
}

void TVTower_LoopSEBInit_8013DC00(void) {
    D_801442CC_loopSEB = -1;
}

void TVTower_LoopSEBStart_8013DC10(s32 se) {
    D_801442CC_loopSEB = Sound_PlayLooped_800879B8(0, se);
}

void TVTower_LoopSEBStop_8013DC38(s32 sound) {
    if (D_801442CC_loopSEB != -1) {
        Sound_StopSE_80088144(sound, D_801442CC_loopSEB);
    }
}

// ---- Init -----------------------------------------------------------------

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
        D_800AF920_bossOff = 1;
        return;
    }

    i = 0;
    o = ((TVBossActor *)&D_80143D70_bossActors);
    D_800E6A7E_zako0Status[0] = 0;
    st->camKickTime = 0;
    st->pushTime = 0;
    st->timer = 0;
    st->itemDropped = 0;
    src = (Src *)((u8 *)D_800EC410_game.zakoData + hdr->spawnsOfs);

    for (; i < 2; i++, o++) {
        TVTower_BindActorModel_8013D1F0(i, (Obj *)o, (void **)&o->anims);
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
            Collision_Set_80071EA4(5, (VECTOR *)&o->posX, (TVBossDrone *)o);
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

// ---- Missiles -------------------------------------------------------------

void TVTower_SpawnStreaks8_8013DE24(SpawnStreaks8Actor *pos, s32 arg1, s32 arg2) {
    s32 i;

    i = 8;
    do {
        Effect_SpawnFrom_8006974C(0xCE, (SVECTOR *)pos, (void *)D_80143718_effectScripts, 0);
        i -= 1;
    } while (i > 0);
}

void TVTower_Boss_LaunchMissile_8013DE7C(TVBossMissilePos *src) {
    TVBossMissile *p;
    s32 i;

    for (i = 7; i >= 0; i--) {
        p = &D_801442D0_missiles[i];
        if (p->pos.active == 0) {
            { TVBossMissilePos *d = &D_801442D0_missiles[i].pos; *d = *src; }
            p->pos.active = 1;
            p->pos.timer = 0x10;
            p->state = 0;
            p->shape = 0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vel.vx = ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vel.vz = ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vel.vy = (D_800AE9D0_rand1 >> 9) + 0x60;
            return;
        }
    }
}

void TVTower_Boss_UpdateMissiles_8013DF68(void *owner) {
    MATRIX m;
    SVECTOR d;
    VECTOR v2;
    VECTOR v;
    TVBossMissile *p;
    s32 i;
    u32 t;

    for (i = 7; i >= 0; i--) {
        p = &D_801442D0_missiles[i];
        if (p->pos.active == 0) {
            continue;
        }

        p->pos.timer--;

        switch (p->state) {
        case 0:
            p->vel.vx = p->vel.vx * 7 / 8;
            p->vel.vy = p->vel.vy * 3 / 4;
            p->vel.vz = p->vel.vz * 7 / 8;

            if (p->pos.timer == 0) {
                p->state = 1;
                p->pos.timer = 0x12;
            }
            break;
        case 1:
            d.vx = D_800EC2A0_player.posX - p->pos.vx;
            d.vy = D_800EC2A0_player.posY - p->pos.vy;
            d.vz = D_800EC2A0_player.posZ - p->pos.vz;
            VectorNormalSS(&d, &d);

            if (p->pos.timer == 0) {
                p->state = 2;
                p->pos.timer = 0xB4;
                p->vel.vx = d.vx / 128;
                p->vel.vy = d.vy / 128;
                p->vel.vz = d.vz / 128;
                Effect_Spawn_80069918(0x27, (SVECTOR *)&D_801442D0_missiles[i].pos);
            } else {
                p->vel.vx = d.vx / 256;
                p->vel.vy = d.vy / 256;
                p->vel.vz = d.vz / 256;
            }
            break;
        case 2:
            if (p->pos.timer == 0 || p->pos.vy >= -0x1020 ||
                (p->shape != 0 && ((t = p->shape->contact >> 28) == 6 || t == 10 || t == 11))) {
                p->pos.active = 0;
                p->pos.vy = -0x1020;
                Effect_Spawn_80069918(0x102, (SVECTOR *)&D_801442D0_missiles[i].pos);
                Camera_Shake_80048A20(0);
                Sound_PlaySE_800878D0(0x4D);

                if (D_80143EF8_bossCtl.itemDropped == 0 && !(((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 1)) {
                    TVTower_Boss_DropItem_8013DB04((s32)&D_801442D0_missiles[i].pos);
                    D_80143EF8_bossCtl.itemDropped = 1;
                }
            }
            break;
        }

        if (p->pos.active != 0) {
            TVTower_AddAttackShapeNoAttack_8013D500((int)p, (int)owner, 0x50, 0x200);

            if (p->pos.timer & 1) {
                Effect_Spawn_80069918(5, (SVECTOR *)&D_801442D0_missiles[i].pos);
            }

            p->pos.vx += p->vel.vx;
            p->pos.vy += p->vel.vy;
            p->pos.vz += p->vel.vz;
        }
    }

    for (i = 7; i >= 0; i--) {
        p = &D_801442D0_missiles[i];
        if (p->pos.active != 0) {
            memset(&v, 0, 16);
            v.vx = p->pos.vx;
            v.vy = p->pos.vy;
            v.vz = p->pos.vz;
            v2 = v;
            Shadow_Draw_8001F624(&v2, -0x1010, 0x80, 0);
            Matrix_FromDir_8001486C((SVECTOR *)&D_801442D0_missiles[i].vel, &m);
            v = T_80143250;
            ScaleMatrix(&m, &v);
            m.t[0] = p->pos.vx;
            m.t[1] = p->pos.vy;
            m.t[2] = p->pos.vz;
            CompMatrix((MATRIX *)((u8 *)&D_800E7980_viewMatrix), &m, &m);
            Model_ProjectRigid_800161E0(D_800F4D00_itemModel1, &m, D_800E7DC0_projVerts);
            Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, D_800F4D00_itemModel1);
        }
    }
}

// ---- Charge effect --------------------------------------------------------

void TVTower_ScreenTint_8013E464(u32 color) {
    u8 *p;
    u32 *ot;

    p = D_800EC410_game.prim;
    ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ((MY_TILE *)p)->tag.len = 3;
    ((MY_TILE *)p)->code = color | 0x62000000;
    ((MY_TILE *)p)->wh = 0x01000180;
    ((MY_TILE *)p)->xy = 0;
    ((P_TAG *)p)->addr = ((P_TAG *)ot)->addr;
    ((P_TAG *)ot)->addr = (u32)p;
    p += sizeof(MY_TILE);
    ((MY_DR_MODE *)p)->tag.len = 1;
    ((MY_DR_MODE *)p)->code = 0xE1000220;
    ((P_TAG *)p)->addr = ((P_TAG *)ot)->addr;
    ((P_TAG *)ot)->addr = (u32)p;
    p += sizeof(MY_DR_MODE);
    D_800EC410_game.prim = p;
}

void TVTower_Boss_StartChargeEffect_8013E53C(Entity *pos, s32 color) {
    Vec3s d;
    TVBossStreak *p;
    s32 i;
    s32 life;

    i = 0x1F;
    p = D_80144370_chargeStreaks;
    life = 0x10;

    for (; i >= 0; i--, p++) {
        p->life = life;
        p->color = color;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->asEffect = (D_800AE9D0_rand1 >> 8) & 1;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->delay = (D_800AE9D0_rand1 >> 8) & 0xF;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->x = pos->x + (((D_800AE9D0_rand1 >> 8) - 0x80) * 8);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->y = pos->y + (((D_800AE9D0_rand1 >> 8) - 0x80) * 8);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->z = pos->z - ((D_800AE9D0_rand1 >> 8) * 4);
        d.x = pos->x - p->x;
        d.y = pos->y - p->y;
        d.z = pos->z - p->z;
        p->vx = (s16)d.x / 16;
        p->vy = (s16)d.y / 16;
        p->vz = (s16)d.z / 16;
    }
}

void TVTower_Boss_UpdateChargeEffect_8013E6E4(void) {
    SVECTOR v;
    u32 sxy0[1];
    s32 otz;
    u32 sxy1[1];
    TVBossStreak *p;
    LineG2T *prim;
    Tag *ot;
    s32 i;

    for (i = 31, p = D_80144370_chargeStreaks; i >= 0; i--, p++) {
        if (p->life != 0) {
            if (p->delay != 0) {
                p->delay--;
            } else {
                p->life--;
                p->x += p->vx;
                p->y += p->vy;
                p->z += p->vz;
            }
        }
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    prim = (LineG2T *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    for (i = 31, p = D_80144370_chargeStreaks; i >= 0; i--, p++) {
        if (p->life != 0 && p->delay == 0) {
            gte_ldv0(p);
            gte_rtps();
            gte_stsxy(sxy0);
            gte_stszotz(&otz);

            if ((u32)(otz - 1) >= 0xFFF) {
                break;
            }

            if (p->asEffect == 0) {
                v.vx = p->x - p->vx * 8;
                v.vy = p->y - p->vy * 8;
                v.vz = p->z - p->vz * 8;
                gte_ldv0(&v);
                gte_rtps();
                gte_stsxy(sxy1);
                prim->tag.len = 5;
                prim->tpage = 0xE100023C;
                prim->c0 = D_80143A9C_chargeStreakColors[p->color] | 0x52000000;
                prim->xy0 = sxy0[0];
                prim->c1 = 0;
                prim->xy1 = sxy1[0];
                prim->tag.addr = ot[otz].addr;
                ot[otz].addr = (u32)prim;
                prim++;
            } else {
                Effect_SpawnFrom_8006974C(p->color + 0xD1, (SVECTOR *)p, D_80143718_effectScripts, 0);
            }
        }
    }

    D_800EC414_gamePrim = (u8 *)prim;
}

// ---- Drawing --------------------------------------------------------------

s32 TVTower_DrawActorModel_8013E9C8(TVBossActor *actor, void *scale, s32 tint, s32 arg3) {
    SVECTOR pos;
    s32 screen;
    s32 flags;
    s32 depth;
    s16 x;
    s16 y;

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    pos.vx = actor->posX;
    pos.vy = actor->posY;
    pos.vz = actor->posZ;
    depth = RotTransPers(&pos, &screen, &flags, &flags);
    x = screen;
    y = screen >> 16;

    if (x < -0x80 || x > 0x200 ||
        y < -0x80 || y > 0x180 || depth > 0x1000 || depth <= 0) {
        return 0;
    }

    if (arg3 == 0) {
        Matrix_FromDir_8001486C(&actor->dir, actor->boneMats);
        ScaleMatrix(actor->boneMats, scale);
        Model_PoseBones_800157A0(actor, 3);
    } else {
        TVBossActor *other = &D_80143D70_bossActors;
        Matrix_Identity_8004639C((MATRIX *)0x1F800018);
        RotMatrixZ(other->roll, (MATRIX *)0x1F800018);
        Matrix_FromDir_8001486C(&actor->dir, actor->boneMats);
        CompMatrix(actor->boneMats, (MATRIX *)0x1F800018, actor->boneMats);
        ScaleMatrix(actor->boneMats, scale);
        Model_PoseBones_800157A0(other, 3);
        Matrix_RotateY_80014770(D_800EC410_game.frame * 773, &D_800E9F80_boneMat19[0]);
        Matrix_RotateY_80014770(D_800EC410_game.frame * 773, &D_800E9F80_boneMat19[1]);
    }

    Model_ProjectVerts_80016A80(actor);
    TVTower_EmitModelTinted_8013D290((s32 *)((Buffer *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot), (s32 *)&D_800E7DC0_projVerts, (Actor *)actor, tint);
    return 0;
}

void TVTower_Boss_Draw_8013EBC8(void) {
    VECTOR scale;
    TVBossActor *e;
    TVBossActor *e2;
    s32 flags;
    s32 t;

    e = &((TVBossActor *)&D_80143D70_bossActors)[0];
    e2 = &((TVBossActor *)&D_80143D70_bossActors)[1];

    if (e->hidden != 0) {
        return;
    }

    scale.vx = 0x1000;
    scale.vy = 0x1000;
    scale.vz = 0x1000;
    flags = 0;

    if (e->hp == 2) {
        t = e->frameCount & 0xF;
        if (t >= 8) {
            t = 0xF - t;
        }

        flags = (t << 4) | 0x10000;
    } else if (e->hp < 2) {
        t = e->frameCount & 7;
        if (t >= 4) {
            t = 7 - t;
        }

        flags = (t << 5) | 0x10000;
    }

    TVTower_DrawActorModel_8013E9C8(e, &scale, flags, 1);

    e2->posY = -0x1080;
    e2->posX = e->posX;
    e2->posZ = e->posZ;
    e2->dir = e->dir;
    scale.vy = 0x1000;
    e2->dir.vy = 0;
    scale.vx = e->posY + 0x1E00;
    scale.vz = scale.vx;
    TVTower_DrawActorModel_8013E9C8(e2, &scale, 0, 0);
}

// ---- Ground waves ---------------------------------------------------------

void TVTower_Boss_ClearGroundWaves_8013ECF4(void) {
    s32 i;
    TVBossGroundWave *p;

    i = 1;
    p = D_80144570_groundWaves;

    while (i >= 0) {
        p->state = 0;
        i--;
        p++;
    }
}

void TVTower_Boss_StartGroundWaves_8013ED18(s16 *pos) {
    TVBossGroundWave *e;
    Tbl *t;
    s32 i;
    u16 r;

    if (D_80144570_groundWaves[0].state == 0) {
        i = 1;
        e = D_80144570_groundWaves;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        r = D_800AE9D0_rand1 >> 8;
        t = &D_80143AA4_groundWaveParams[(r * 3) >> 8];
        do {
            e->state = 1;
            e->x = pos[0];
            e->y = pos[1];
            e->z = pos[2];
            e->vx = t->f0;
            e->vy = t->f1;
            e->vz = t->f2;
            e->unkB = 0;
            t++;
            e++;
            i--;
        } while (i >= 0);

        Camera_Shake_80048A20(1);
        Sound_PlaySE_800878D0(0x8F);
        Sound_PlaySE_800878D0(0x95);
        D_80143EF8_bossCtl.camKick = -0xBE;
        D_80143EF8_bossCtl.camKickTime = 0xF;
    }
}

void TVTower_Boss_UpdateGroundWaves_8013EE1C(void *owner) {
    SVECTOR v;
    TVBossGroundWave *p;
    s32 i;
    s32 n;
    s32 played;

    played = 0;
    i = 1;
    p = D_80144570_groundWaves;
    for (; i >= 0; i--, p++) {
        if (p->state == 0) {
            continue;
        }

        p->x += p->vx;
        p->y += p->vy;
        p->z += p->vz;

        switch (p->state) {
        case 1:
            p->vx = p->vx * 31 / 32;
            p->vy += 5;

            if (p->y >= -0x1020) {
                p->y = -0x1020;
                p->vx = 0;
                p->vy = 0;
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                p->vz = -0x30 - ((D_800AE9D0_rand1 >> 8) & 0x1F);
                p->state = 2;
                Sound_PlaySE_800878D0(0x94);
            }

            Effect_SpawnFrom_8006974C(0xCF, (SVECTOR *)&p->x, D_80143718_effectScripts, 0);
            Effect_SpawnPuff_8006D5A8((SVECTOR *)&p->x);
            break;
        case 2:
            Camera_Shake_80048A20(0);

            if (p->z < -0x200) {
                p->state = 0;
            }

            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            for (n = ((D_800AE9D0_rand1 >> 8) & 1) + 1; n >= 0; n--) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.vx = p->x + (((D_800AE9D0_rand1 >> 8) - 0x80) << 2);
                v.vy = p->y;
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.vz = p->z;
                Effect_SpawnFrom_8006974C(((D_800AE9D0_rand1 >> 8) & 1) + 0xCF, (SVECTOR *)&v, D_80143718_effectScripts, 0);
            }

            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            if (((D_800AE9D0_rand1 >> 8) & 0x1F) == 0 && played == 0) {
                played = 1;
                Sound_PlaySE_800878D0(0x95);
            }

            p->x -= 0x280;
            TVTower_AddAttackShape_8013D3EC((Emitter *)p, (s32)owner, 0x100, 0x200, 0x200);
            p->x += 0x280;
            TVTower_AddAttackShape_8013D3EC((Emitter *)p, (s32)owner, 0x100, 0x200, 0x200);
            p->x += 0x280;
            TVTower_AddAttackShape_8013D3EC((Emitter *)p, (s32)owner, 0x100, 0x200, 0x200);
            p->x -= 0x280;
            break;
        }
    }
}

// ---- Bomb -----------------------------------------------------------------

void TVTower_Boss_InitBomb_8013F130(void) {
    s32 i;
    TVBossBomb *e;

    i = 0;
    e = D_80144598_bomb;

    while (i < 1) {
        TVTower_BindActorModel_8013D1F0(3, (Obj *)e, (void **)&e->anims);
        e->state = 0;
        i++;
        e++;
    }
}

TVBossBomb *TVTower_Boss_ClearBomb_8013F190(void)
{
    TVBossBomb *entry = D_80144598_bomb;
    s32 i;

    for (i = 0; i < 1; i++, entry++) {
        entry->state = 0;
    }

    return entry;
}

void TVTower_Boss_DropBomb_8013F1B4(SVECTOR *pos) {
    s32 i;
    TVBossBomb *p;

    p = D_80144598_bomb;

    for (i = 0; i < 1; i++) {
        if (p->state == 0) {
            p->state = 1;
            p->posX = pos->vx;
            p->posY = pos->vy;
            p->posZ = pos->vz;
            p->velX = 0;
            p->velY = 0;
            p->velZ = 0;
            p->timer = 0;
            Effect_Spawn_80069918(0x113, pos);
            return;
        }

        p++;
    }
}

void TVTower_Boss_UpdateBomb_8013F240(void) {
    SVECTOR v;
    Q m;
    TVBossBomb *e;
    s32 i;
    s32 j;
    s32 c;

    i = 0;
    e = D_80144598_bomb;
    for (; i <= 0; i++, e++) {
        if (e->state == 0) {
            continue;
        }

        switch (e->state) {
        case 1:
            e->posX += e->velX;
            e->posY += e->velY;
            e->posZ += e->velZ;
            e->velY += 3;
            v.vx = e->posX;
            v.vy = e->posY;
            v.vz = e->posZ;
            Effect_Spawn_80069918(5, &v);

            if (e->posY >= -0x107F) {
                e->velY = -0x19;
                e->posY = -0x1080;
                e->state = 2;
                v.vy = -0x1000;

                for (j = 0; j < 30; j++) {
                    Effect_SpawnFrom_8006974C(0xD6, &v, D_80143718_effectScripts, 0);
                }

                Effect_SpawnRings_800702E4(&v, D_800B1CB4_ringTemplates, 1, 4, 0);
                Camera_Shake_80048A20(1);
                Sound_PlaySE_800878D0(0x9C);
            }
            break;
        case 2:
            e->posX += e->velX;
            e->posY += e->velY;
            e->posZ += e->velZ;
            e->velY += 5;
            v.vx = e->posX;
            v.vy = e->posY;
            v.vz = e->posZ;

            if (e->posY >= -0x107F) {
                e->posY = -0x1080;
                v.vy = -0x1000;

                for (j = 0; j < 16; j++) {
                    Effect_SpawnFrom_8006974C(0xD6, &v, D_80143718_effectScripts, 0);
                }

                e->velY = -e->velY / 3;
                if (e->velY >= -0x13) {
                    e->state = 3;
                    e->timer = 0;
                }
            }
            break;
        case 3:
            v.vx = e->posX;
            v.vy = -0x1080;
            v.vz = e->posZ;

            if (e->timer >= 0x2E) {
                for (j = 0; j < 60; j++) {
                    Effect_SpawnFrom_8006974C(0xD5, &v, D_80143718_effectScripts, 0);
                }

                Effect_SpawnGlow_8006EDD8(&v, 0, 0x578, 0);
                Effect_SpawnGlow_8006EDD8(&v, 0, 0x384, 4);
                Effect_SpawnRings_800702E4(&v, D_801439F4_bombBlastRings, 1, 6, 0);
                Effect_SpawnRings_800702E4(&v, D_801439F4_bombBlastRings + 0x54, 1, 0, 0);
                Effect_Spawn_80069918(0x109, &v);
                Sound_PlaySE_800878D0(0x80);
                Sound_PlaySE_800878D0(0x6C);
                Sound_PlaySE_800878D0(0x95);
                Camera_Shake_80048A20(2);
                e->state = 4;
                e->timer = 0;
            }
            break;
        case 4:
            if (e->timer >= 0x29) {
                e->state = 0;
            }
            break;
        }

        e->timer++;

        if ((u32)(e->state - 1) < 3) {
            e->animFrame = 0;
            m = D_80143260_bombScale;
            c = 0;

            if (e->state == 3 && (e->timer & 1)) {
                c = 0x141E80;
            }

            e->dir.vx = 0;
            e->dir.vy = 0;
            e->dir.vz = 0x1000;
            TVTower_DrawActorModel_8013E9C8((TVBossActor *)e, (void *)&m, c, 0);
            Shadow_Draw_8001F624((VECTOR *)&e->posX, -0x1010, 0x100, 0);
        }
    }
}

// ---- Drones ---------------------------------------------------------------

void TVTower_Boss_InitDrones_8013F68C(void) {
    s32 i;
    TVBossDrone *p;

    i = 3;
    p = D_80143AF0_drones;
    do {
        TVTower_BindActorModel_8013D1F0(2, (Obj *)p, (void **)&p->anims);
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}

void TVTower_Boss_LaunchDrones_8013F6EC(SVECTOR *pos) {
    TVBossDrone *p;
    s32 i;
    s32 type;

    type = 0;
    p = D_80143AF0_drones;
    for (i = 0; i < 4; i++, p++) {
        p->state = 1;
        p->delay = i * 30;
        p->shape = 0;
        p->pos.vx = pos->vx;
        p->pos.vy = pos->vy;
        p->pos.vz = pos->vz;
        p->bobAngle = 0;
        p->circleAngle = 0;
        p->timer = 0;
        p->vel.pad = 0;
        p->mode = type;
        p->hp = 2;

        switch (type) {
        case 0:
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vel.vx = ((D_800AE9D0_rand1 >> 8) & 0x3F) - 0x20;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vel.vx = 0;
            p->vel.vy = ((D_800AE9D0_rand1 >> 8) & 0x3F) - 0x20;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vel.vy = 0;
            p->vel.vz = -12 - ((D_800AE9D0_rand1 >> 8) & 0xF);
            p->limit = 0xFF;
            break;
        case 1:
            p->limit = 0xF0;
            p->bouncing = 0;
            p->vel.vx = 0;
            p->vel.vy = 7;
            p->vel.vz = -0x18;
            break;
        }

        p->animFrame = 0;
        type = 1;
    }
}

void TVTower_Boss_DroneBurst_8013F838(s32 pos) {
    ((void (*)(s32))TVTower_SpawnStreaks8_8013DE24)(pos);
    ((void (*)(s32))TVTower_SpawnStreaks8_8013DE24)(pos);
    Effect_Spawn_80069918(0x112, (SVECTOR *)pos);
    Effect_SpawnFrom_8006974C(0xD4, (SVECTOR *)pos, D_80143718_effectScripts, 0);
    Effect_SpawnGlow_8006EDD8((SVECTOR *)pos, 1, 0x200, 0);
    Effect_SpawnRings_800702E4((SVECTOR *)pos, D_801438A4_droneBurstRing, 1, 0, (SVECTOR *)0);
}

// Four lockable (Target_Add) flying objects with 2 hits each: the first homes on Spike, the others circle and then bounce inside x +-0x600, z -0x200..0xA00.
void TVTower_Boss_UpdateDrones_8013F8B8(void) {
    VECTOR sc;
    SVECTOR v;
    SVECTOR d;
    SVECTOR r;
    SVECTOR r2;
    TVBossDrone *o;
    s32 i;
    s32 c;
    u16 t;

    for (i = 3, o = D_80143AF0_drones; i >= 0; i--, o++) {
        if (o->state == 0) {
            continue;
        }

        if (o->delay != 0) {
            o->delay--;
            continue;
        }

        v.vx = o->pos.vx;
        v.vy = o->pos.vy;
        v.vz = o->pos.vz;
        sc.vx = 0x1000;
        sc.vy = 0x1000;
        sc.vz = 0x1000;

        if (o->state == 1) {
            TVTower_Boss_DroneBurst_8013F838((s32)&v);
            Camera_Shake_80048A20(1);
            Sound_PlaySE_800878D0(0x8F);
            o->state = 2;
            Collision_Set_80071EA4(5, &o->pos, o);
            o->collFlags = 0x200;
            o->hitWord = 1;
            o->radius = 0x80;
            o->height = 0x80;
            Target_Add_8007CDE8(&o->cur);
        } else if (o->state == 3) {
            sc.vx = 0x1000 - o->timer * 512;
            sc.vy = o->timer * 2048 + 0x1000;
            sc.vz = 0x1000 - o->timer * 512;
            o->pos.vy += 0x40;

            if (o->timer >= 8) {
                o->state = 0;
                Collision_Remove_80072078(&o->pos);
                Target_Remove_8007CE24(&o->cur);
            }
        } else {
            o->pos.vx += o->vel.vx;
            o->pos.vy += o->vel.vy;
            o->pos.vz += o->vel.vz;

            if (o->timer > o->limit || (o->shape != 0 && (o->shape->contact >> 28) == 6)) {
                TVTower_Boss_DroneBurst_8013F838((s32)&v);
                o->timer = 0;
                o->state = 3;
                Sound_PlaySE_800878D0(0x90);
            } else if (o->state == 2 && (o->contact >> 28) == 0xB) {
                Effect_Spawn_80069918(0x113, &v);

                if (--o->hp == 0) {
                    TVTower_Boss_DroneBurst_8013F838((s32)&v);
                    o->timer = 0;
                    o->state = 3;
                    Sound_PlaySE_800878D0(0x90);
                    Sound_PlaySE_800878D0(0x6E);

                    if (D_80143EF8_bossCtl.itemDropped == 0 && !((RAND() >> 8) & 1)) {
                        TVTower_Boss_DropItem_8013DB04((s32)&v);
                        D_80143EF8_bossCtl.itemDropped = 1;
                    }
                } else {
                    o->state = 4;
                    Effect_Spawn_80069918(0x113, &v);
                    o->vel.pad = 0x14;
                    o->vel.vx = o->pos.vx - D_800EC2A0_player.posX;
                    o->vel.vy = 0;
                    o->vel.vz = o->pos.vz - D_800EC2A0_player.posZ;
                    VectorNormalSS(&o->vel, &o->vel);
                    o->vel.vy = -0x20;
                    o->vel.vx >>= 5;
                    o->vel.vz >>= 5;
                    Sound_PlaySE_800878D0(0x60);
                }
            }

            Effect_SpawnFrom_8006974C(0xD3, &v, D_80143718_effectScripts, 0);

            if (o->state == 4) {
                o->vel.vx = o->vel.vx * 7 / 8;
                o->vel.vy = o->vel.vy * 7 / 8;
                o->vel.vz = o->vel.vz * 7 / 8;

                if (--o->vel.pad == 0) {
                    o->state = 2;
                }
            } else {
                o->pos.vy += rsin(o->bobAngle) >> 8;
                o->bobAngle = (o->bobAngle + 0xE3) % 4096;
            }

            if (o->vel.pad < 2) {
                switch (o->mode) {
                case 0:
                    d.vx = D_800EC2A0_player.posX - o->pos.vx;
                    d.vy = D_800EC2A0_player.posY - o->pos.vy;
                    d.vz = D_800EC2A0_player.posZ - o->pos.vz;

                    if (VectorNormalSS(&d, &d) > 0x100000 && o->limit == 0xFF) {
                        o->limit = 0xF0;
                    }

                    o->vel.vx = (o->vel.vx * 31 >> 5) + (d.vx >> 10);
                    o->vel.vy = (o->vel.vy * 31 >> 5) + (d.vy >> 10);
                    o->vel.vz = (o->vel.vz * 31 >> 5) + (d.vz >> 10);
                    o->vel.vx = o->vel.vx < -0x1C ? -0x1C : (o->vel.vx > 0x1C ? 0x1C : o->vel.vx);
                    o->vel.vy = o->vel.vy < -0x10 ? -0x10 : (o->vel.vy > 0x10 ? 0x10 : o->vel.vy);
                    o->vel.vz = o->vel.vz < -0x1C ? -0x1C : (o->vel.vz > 0x1C ? 0x1C : o->vel.vz);

                    if ((o->timer & 0x1F) == 0 && ((RAND() >> 8) & 1)) {
                        Sound_PlaySE_800878D0(0x96);
                    }
                    break;
                case 1:
                    o->pos.vx += rcos(o->circleAngle) >> 8;
                    o->pos.vy += o->vel.vy;
                    o->pos.vz += rsin(o->circleAngle) >> 8;
                    o->circleAngle = (o->circleAngle + 0x71) % 4096;

                    if (o->vel.pad == 1 || (o->pos.vz < 0xA8C && o->bouncing == 0)) {
                        o->bouncing = 1;
                        o->vel.vy = 0;
                        o->vel.vx = ((RAND() >> 8) & 0x7F) - 0x40;
                        o->vel.vz = -((RAND() >> 8) & 0x3F) - 8;
                        Sound_PlaySE_800878D0(0x96);
                    }

                    if (o->bouncing != 0) {
                        if (o->pos.vx < -0x600) {
                            o->pos.vx = -0x600;
                            o->vel.vx = -o->vel.vx;
                        }

                        if (o->pos.vx > 0x600) {
                            o->pos.vx = 0x600;
                            o->vel.vx = -o->vel.vx;
                        }

                        if (o->pos.vz < -0x200) {
                            o->pos.vz = -0x200;
                            o->vel.vz = -o->vel.vz;
                        }

                        if (o->pos.vz > 0xA00) {
                            o->pos.vz = 0xA00;
                            o->vel.vz = -o->vel.vz;
                        }
                    }
                    break;
                }
            }
        }

        o->timer++;
        o->cur.vx = o->pos.vx;
        o->cur.vy = o->pos.vy;
        o->cur.vz = o->pos.vz;

        if (o->state == 2) {
            if (ABS(D_800EC2A0_player.posX - o->pos.vx) < 0x200 && ABS(D_800EC2A0_player.posZ - o->pos.vz) < 0x200) {
                TVTower_AddAttackShapeNoAttack_8013D500((int)&o->shape, (int)o, 0x50, 0x200);
            }
        }

        if (o->hp == 1 && (o->timer & 3) == 0) {
            memset(&r2, 0, 8);
            t = (RAND() >> 8) + 0xFF80;
            r2.vx = o->pos.vx + t;
            r2.vy = o->pos.vy - (RAND() >> 8);
            t = (RAND() >> 8) + 0xFF80;
            r2.vz = o->pos.vz + t;
            r = r2;
            Effect_Spawn_80069918(7, &r);
            Effect_SpawnPuff_8006D5A8(&r);
        }

        {
            TVBossAnimRange *a = o->anims;
            if (a->end < ++o->animFrame) {
                o->animFrame = a->start;
            }
        }

        c = 0;

        if (o->hp == 1) {
            if (o->timer & 1) {
                c = 0x141E80;
            }
        } else if (o->vel.vx | o->vel.vy | o->vel.vz) {
            VectorNormalSS(&o->vel, &o->dir);
        }

        TVTower_DrawActorModel_8013E9C8((TVBossActor *)o, (void *)&sc, c, 0);
        Shadow_Draw_8001F624(&o->pos, -0x1010, 0x80, 0);
    }
}

// ---- Camera ---------------------------------------------------------------

void TVTower_Boss_Camera_801402D8(void *cam) {
    SVECTOR v;
    Cam *e = (Cam *)0x1F800000;
    TVBossActor *o = &D_80143D70_bossActors;
    TVBossBomb *p;
    TVBossCtl *st;
    u8 k;

    if (D_800EC2A0_player.posZ < -0xA5A) {
        Camera_FollowStep_80049614(cam, 0);
        return;
    }

    e->px = D_800EC2A0_player.posX;
    e->py = D_800EC2A0_player.posY - 0x80;
    e->pz = D_800EC2A0_player.posZ;
    e->tx = (o->posX + e->px * 3) / 4;
    e->ty = -0x1200;
    e->tz = (o->posZ + e->pz * 3) / 4;
    v.vx = e->tx - e->px;
    v.vy = 0;
    v.vz = e->tz - e->pz;
    VectorNormalSS(&v, &v);
    e->cx = e->px - v.vx / 4 * 3;
    e->cy = o->posY - 0x3E8;
    e->cz = e->pz - v.vz / 4 * 3;
    k = o->state;
    if (k < 4) {
        e->cx = e->px - v.vx / 2;
        e->cy = o->posY - 0x76C;
        e->cz = e->pz - (s16)(v.vz / 2 + 0x200);
    } else if (k == 13 || k == 14) {
        v.vx = -e->px;
        v.vy = 0;
        v.vz = 0x400 - e->pz;
        VectorNormalSS(&v, &v);
        e->tx = e->px + (v.vx >> 1);
        e->ty = e->py - 0xC8;
        e->tz = e->pz + (v.vz >> 1);
        e->cx = e->px - (v.vx >> 1);
        e->cy = e->py - 0x118;
        e->cz = e->pz - (v.vz >> 1);
    } else if (k == 10 || k == 11 || k == 12 || k == 15 || k == 16 || k == 21) {
        e->ty = o->posY + 0x640;
        e->cy = e->py;
        e->cx = e->px - v.vx / 3;
        e->cz = e->pz - v.vz / 3;
    } else if (k == 20 || k == 22) {
        e->cx = e->px + v.vz / 2;
        e->cz = e->pz - v.vx / 2;
        e->ty = o->posY;
        e->cy = e->py - 0x17C;
    }

    p = ((TVBossBomb *)&D_80144598_bomb);
    if (p->state != 0) {
        v.vy = 0;
        v.vx = p->posX - e->px;
        v.vz = p->posZ - e->pz;
        VectorNormalSS(&v, &v);
        e->tx = p->posX;
        e->ty = e->py - 0xC8;
        e->tz = p->posZ;
        e->cx = e->px - (v.vx >> 1);
        e->cy = e->py - 0x400;
        e->cz = e->pz - (v.vz >> 1);
    }

    if (e->ty > -0x1200) {
        e->ty = -0x1200;
    }

    if (D_800EC392_heldGadget == 3 && D_800E69D6_camSlingshotAim != 1) {
        Slingshot_AimMarker_8004AF98(cam);
    }

    Camera_EaseAt_80047578(cam, 0x20, 0x18, 0x20);
    Camera_EaseEye_80047484(cam, 0x18, 0x18, 0x18);
    st = &D_80143EF8_bossCtl;
    if (st->camKickTime != 0) {
        Camera_AddShift_80047740(0, 0, st->camKick);
        st->camKick += 0x18;

        if (--st->camKickTime == 0) {
            st->camKick = 0;
        }
    }
}

// ---- The fight ------------------------------------------------------------

void TVTower_Boss_Start_80140760(void) {
    D_80143F04_waitingFlag = 0;
    TVTower_Boss_StartTakeoff_8014097C(&D_80143D70_bossActors);
    Camera_Shake_80048A20(1);
}

s32 TVTower_Boss_NearTarget_80140794(TVBossActor *self, s32 radius) {
    s32 dx;
    s32 dy;
    s32 dz;

    dx = self->target.vx - self->posX;
    dy = self->target.vy - self->posY;
    dz = self->target.vz - self->posZ;
    return ((dx * dx) + (dy * dy) + (dz * dz)) < (radius * radius);
}

void TVTower_Boss_StepToTarget_801407FC(TVBossActor *e, s32 sx, s32 sy, s32 sz) {
    u16 *p = (u16 *)0x1F800000;

    if (e->target.vx - e->posX >= 0 ? e->target.vx - e->posX < sx : e->posX - e->target.vx < sx) {
        e->posX = e->target.vx;
    } else {
        e->posX = e->posX + (((s16)p[4] * sx) >> 12);
    }

    if (e->target.vy - e->posY >= 0 ? e->target.vy - e->posY < sy : e->posY - e->target.vy < sy) {
        e->posY = e->target.vy;
    } else {
        e->posY = e->posY + (((s16)p[9] * sy) >> 12);
    }

    if (e->target.vz - e->posZ >= 0 ? e->target.vz - e->posZ < sz : e->posZ - e->target.vz < sz) {
        e->posZ = e->target.vz;
    } else {
        e->posZ = e->posZ + (((s16)p[6] * sz) >> 12);
    }
}

void TVTower_SetActorAnim_80140948(TVBossActor *obj, s32 anim) {
    if (obj->animIdx != anim) {
        obj->animIdx = anim;
        obj->animFrame = obj->anims[anim].start;
        obj->animPlaying = 1;
    }
}

void TVTower_Boss_StartTakeoff_8014097C(TVBossActor *self) {
    self->state = 8;
    self->target.vy = -0x1480;
    self->target.vz = 0x978;
    self->target.vx = 0;
    self->lookAt = self->target;
    self->orbitAngle = 0x400;
    self->orbitRadius = 0x578;
    self->timer = 0x28;
    self->frameCount = 0;
    self->velY = -0x3C;
    self->lookAt.vy = self->posY;
    TVTower_SetActorAnim_80140948(self, 5);
    Sound_PlaySE_800878D0(0x8C);
    TVTower_LoopSEBStart_8013DC10(0xBB);
    D_80143F05_itemDropped = 0;
}

void TVTower_Boss_StartRetreat_80140A18(TVBossActor *self) {
    self->state = 0xF;
    self->target.vy = -0x1800;
    self->target.vz = 0x1400;
    self->target.vx = 0;
    self->lookAt = self->target;
    self->turning = 1;
    self->effectC8Frames = 0;
    TVTower_SetActorAnim_80140948(self, 9);
    Sound_PlaySE_800878D0(0x8C);
    Sound_PlaySE_800878D0(0x4D);
}

void TVTower_Boss_RingEffects_80140A90(TVBossActor *ent, int arg1, int arg2) {
    Rect dir;
    Rect sp20;
    Rect pos;

    memset(&sp20, 0, 8);
    sp20.x = ent->dir.vx;
    sp20.w = ent->dir.vz;
    dir = sp20;
    memset(&pos, 0, 8);
    pos.x = (s16)ent->posX + ent->dir.vx / 4;
    pos.y = (s16)ent->posY - 0xA0;
    pos.w = (s16)ent->posZ + ent->dir.vz / 4;
    sp20 = pos;

    if (ent->pitch > 0) {
        sp20.y += ent->pitch;
    }

    Effect_SpawnRings_800702E4((SVECTOR *)&sp20, D_80143850_frontRing, 1, 0, (SVECTOR *)&dir);
    ((void (*)(Rect *))TVTower_SpawnStreaks8_8013DE24)(&sp20);
    ((void (*)(Rect *))TVTower_SpawnStreaks8_8013DE24)(&sp20);
    Sound_PlaySE_800878D0(0x27);
    Sound_PlaySE_800878D0(0x28);
}

void TVTower_Boss_PushBack_80140BF0(TVBossActor *o, s32 n, s32 flag) {
    SVECTOR v;
    s32 i;

    if (n >= 4) {
        n = 3;
    }

    if (flag != 0) {
        for (i = -0x400; i <= 0x400; i += 0x800) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vx = o->posX + i + ((D_800AE9D0_rand1 >> 8) - 0x80) * 3;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            v.vy = o->posY - ((u32)(D_800AE9D0_rand1 >> 8) * 2 + 0x100);
            v.vz = o->posZ;
            Effect_SpawnFrom_8006974C(n + 0xCA, &v, D_80143718_effectScripts, 0);
        }
    }

    if (0xA8C - (n << 9) < D_800EC2A0_player.posZ) {
        D_80143EF8_bossCtl.pushAmp = n * 16 + 0x50;
        D_80143EF8_bossCtl.pushTime = 10;
    }

    if (D_80143EF8_bossCtl.pushTime != 0) {
        D_80143EF8_bossCtl.pushTime--;
        D_800EC2A0_player.moveZ = -D_80143EF8_bossCtl.pushAmp;
        D_80143EF8_bossCtl.pushAmp = D_80143EF8_bossCtl.pushAmp * 3 / 4;
    }
}

// Room 0x44 boss: a flying boss with 6 hp. While landed (state 2) it charges twice, each charge launching drones or ground waves at random; then it takes off and orbits, firing missiles or diving at Spike and dropping a bomb at the bottom of the dive (y -0x1258), then retreats to the far end and lands. Its death sets D_800E6A7E_zako0Status = 1, which the room mechanism turns into cutscene 1 and Game_Transition(0x12) (stage clear).
void TVTower_Boss_Update_80140D60(void) {
    SVECTOR v18;
    SVECTOR v20;
    SVECTOR v28;
    SVECTOR v30;
    SVECTOR v38;
    SVECTOR v40;
    SVECTOR v48;
    SVECTOR v50;
    SVECTOR v58;
    SVECTOR v60;
    SVECTOR v68;
    TVBossActor *o;
    SVECTOR *sc;
    Hit *h;
    TVBossCtl *e;
    Player *pl;
    SVECTOR *tp;
    MATRIX *m;
    u16 f;
    s32 i;
    s32 best;
    u32 bestd;
    u32 d;
    s32 t;
    s32 a;
    s32 kk;
    s32 tb;
    s32 tc;
    s32 u;

    sc = (SVECTOR *)0x1F800000;
    o = &D_80143D70_bossActors;
    if (o->dead == 1) {
        return;
    }

    f = o->animFrame;
    o->animFrame = f + 1;
    if (o->anims[o->animIdx].end < o->animFrame) {
        o->animFrame = f;
        o->animPlaying = 0;
    }

    sc[0].vy = 0;
    sc[0].vx = D_800EC2A0_player.posX - o->posX;
    sc[0].vz = D_800EC2A0_player.posZ - o->posZ;
    VectorNormalSS((SVECTOR *)0x1F800000, (SVECTOR *)0x1F800000);
    sc[1].vy = 0;
    sc[1].vx = o->target.vx - o->posX;
    sc[1].vz = o->target.vz - o->posZ;
    VectorNormalSS((SVECTOR *)0x1F800008, (SVECTOR *)0x1F800008);
    sc[2].vx = 0;
    sc[2].vz = 0;
    sc[2].vy = o->target.vy - o->posY;
    VectorNormalSS((SVECTOR *)0x1F800010, (SVECTOR *)0x1F800010);

    if (o->hp != 0 && (o->contact >> 28) == 0xB && o->state < 0x14 && o->hitCooldown == 0) {
        h = Collision_GetShape_800721D0(*(u16 *)&o->contact & 0xFFF);
        v18.vx = o->posX + o->dir.vx / 4;
        v18.vy = 0;
        v18.vz = o->posZ + o->dir.vz / 4;

        if ((o->animIdx == 1 || o->animIdx == 8 || o->animIdx == 3 || o->animIdx == 6)
            && (h->unk24 & 0xFF00) != 0xD00 && (h->unk24 & 0xFF00) != 0xF00) {
            if (o->posY >= -0x11FF) {
                v18.vy = o->posY - 0x200;
            } else {
                v18.vy = o->posY;
            }

            Effect_Explosion_8006B450(v18.vx, v18.vy, v18.vz);
            TVTower_SpawnDebris_8013D554((SparkSrc *)&v18);
            Camera_Shake_80048A20(1);
            memset(&v28, 0, 8);
            v28.vx = D_800EC2A0_player.dir.vx;
            v28.vz = D_800EC2A0_player.dir.vz;
            v20 = v28;
            Effect_SpawnRings_800702E4(&v18, D_80143850_frontRing, 1, 0, &v20);
            v18.vy = 0;
            v18.vx = D_800EC2A0_player.posX - o->posX;
            v18.vz = D_800EC2A0_player.posZ - o->posZ;
            VectorNormalSS(&v18, &v18);
            o->velX = -v18.vx / 16;
            o->velY = 0;
            o->velZ = -v18.vz / 16;
            o->state = 0x14;
            o->hitCooldown = 0x18;
            o->timer = 0x18;
            o->missiles = 0;
            o->hp--;
            TVTower_VibrateHit_8013DA8C();
            Sound_PlaySE_800878D0(0x95);
            Sound_PlaySE_800878D0(0x4D);
            Sound_PlaySE_800878D0(0x78);
        } else {
            o->hitCooldown = 0xC;
            v18.vy = o->posY - 0x100;
            ((void (*)(SVECTOR *))TVTower_SpawnStreaks8_8013DE24)(&v18);
            ((void (*)(SVECTOR *))TVTower_SpawnStreaks8_8013DE24)(&v18);
            Camera_Shake_80048A20(0);
            Sound_PlaySE_800878D0(0x22);
            Sound_PlaySE_800878D0(0x60);
            TVTower_VibrateHit_8013DA8C();
        }
    }

    switch (o->state) {
    case 20:
        o->posX += o->velX;
        o->posY -= 8;
        o->posZ += o->velZ;
        o->velX = o->velX * 3 / 4;
        o->velZ = o->velZ * 3 / 4;
        o->effectC8Frames = 0x7530;
        o->roll = (o->roll + 0x1022) % 0x1000;
        o->pitch = (o->pitch + 0xFF5) % 0x1000;
        memset(&v20, 0, 8);
        v20.vx = o->posX + o->dir.vx / 4;
        v20.vy = o->posY - 0x80;
        v20.vz = o->posZ + o->dir.vz / 4;
        v18 = v20;
        Effect_Spawn_80069918(7, &v18);
        Effect_Spawn_80069918(5, &v18);

        if (--o->timer == 0) {
            TVTower_LoopSEBStop_8013DC38(0xBB);
            TVTower_Boss_StartTakeoff_8014097C(o);
            Sound_PlaySE_800878D0(0xBA);

            if (o->hp == 0) {
                o->state = 0x15;
                o->target.vy = -0x1680;
                o->target.vx = 0;
                o->target.vz = 0x400;
                o->lookAt = o->target;
                TVTower_Boss_ClearBomb_8013F190();
                Player_SetMode_8007B3D4(0xE);
            }
        }
        break;
    case 21:
        Camera_EndSlingshotAim_8004B530();
        TVTower_Boss_StepToTarget_801407FC(o, 0x18, 0x18, 0x18);
        { s32 k = ((RND() >> 8) & 7) + 0x1000; o->pitch = (o->pitch + k - 3) % 0x1000; }
        { s32 k = ((RND() >> 8) & 7) + 0x1000; o->roll = (o->roll + k - 3) % 0x1000; }

        if (TVTower_Boss_NearTarget_80140794(o, 0x40)) {
            o->state = 0x16;
            o->lookAt.vy = -0x1000;
            o->velY = -0xA;
            o->timer = 2;
            o->spinOrTint = 0x38;
        }

        if (((RND() >> 8) & 7) == 0) {
            o->effectC8Frames = 4;
        }

        if (((RND() >> 8) & 0xF) == 0) {
            Sound_PlaySE_800878D0(0x4B);
        }

        if (((RND() >> 8) & 7) == 0) {
            Sound_PlaySE_800878D0(0x4D);
        }
        break;
    case 22:
        Camera_EndSlingshotAim_8004B530();
        { s32 k = o->spinOrTint + 0x1000; o->pitch = (o->pitch + k) % 0x1000; }
        { s32 k = o->spinOrTint + 0x1000; o->roll = (o->roll + k) % 0x1000; }
        o->posY += o->velY;
        o->velY += 0x28;

        if (o->posY >= -0xFFF) {
            o->posY = -0x1000;
            o->spinOrTint = -o->spinOrTint;
            o->velY = -o->velY / 3;

            if (--o->timer == 0) {
                o->state = 0x17;
                o->timer = 0xB4;
                Sound_PlaySE_800878D0(0x78);
            } else {
                memset(&v28, 0, 8);
                v28.vy = -0x1010;
                v28.vx = o->posX;
                v28.vz = o->posZ;
                v20 = v28;
                Effect_SpawnRings_800702E4(&v20, D_80143754_shakeRing, 1, 0, 0);
                Sound_PlaySE_800878D0(0x4D);
            }

            Camera_Shake_80048A20(1);
        }
        break;
    case 23:
        Camera_EndSlingshotAim_8004B530();

        if (--o->timer == 0) {
            o->dead = 1;
            break;
        }

        if ((u16)(o->timer - 0xAF) < 4) {
            TVTower_ScreenTint_8013E464(0xE6F0FF);
            o->spinOrTint = 0xA0;
            o->hidden = 1;
            Sound_PlaySE_800878D0(0xBD);
            Sound_PlaySE_800878D0(0x79);
        }

        if (o->timer < 0xAE && o->spinOrTint != 0) {
            { u8 a8 = o->spinOrTint; TVTower_ScreenTint_8013E464(((a8 >> 2) << 16) | ((a8 >> 1) << 8) | a8); }
            o->spinOrTint--;
        }

        if (o->timer == 0xAF) {
            memset(&v30, 0, 8);
            v30.vy = -0xF00;
            v30.vx = o->posX;
            v30.vz = o->posZ;
            v28 = v30;
            TVTower_SpawnDebris_8013D554((SparkSrc *)&v28);
            Effect_SpawnGlow_8006EDD8(&v28, 0, 0xBB8, 5);
            Effect_SpawnRings_800702E4(&v28, D_801437A8_explodeRings, 3, 0, 0);
            v28.vy = -0x1040;
            Effect_SpawnRings_800702E4(&v28, D_801437A8_explodeRings + 0x54, 1, 6, 0);
            v28.vy = -0x129E;
            Effect_SpawnRings_800702E4(&v28, D_801437A8_explodeRings + 0x54, 1, 0xD, 0);
            v28.vy = -0x13E8;
            Effect_SpawnRings_800702E4(&v28, D_801437A8_explodeRings + 0x54, 1, 0x16, 0);
            { s32 k; for (k = 0x14; k >= 0; k--) {
                v28.vx = o->posX + (((u16)RND() >> 8) - 0x80) * 4;
                { s32 dy = (RND() >> 6) & 0x3FC; v28.vy = -0x1000 - dy; }
                v28.vz = o->posZ + (((u16)RND() >> 8) - 0x80) * 4;
                Effect_Spawn_80069918(6, &v28);
            } }

            TVTower_LoopSEAStart_8013DBA8(0xBC);
            Sound_PlaySE_800878D0(0x79);
            Collision_Remove_80072078((VECTOR *)&o->posX);
        }

        if (o->timer == 0x8C) {
            TVTower_LoopSEAStop_8013DBD0(0xBC);
        }

        if (o->timer >= 0x69) {
            if ((o->timer & 7) == 0) {
                Sound_PlaySE_800878D0(0x79);
            }

            if ((o->timer & 0xF) == 0) {
                Sound_PlaySE_800878D0(0x80);
            }
        }

        if (o->timer < 0x50) {
            Camera_Shake_80048A20(0);
        } else if (o->timer < 0x78) {
            Camera_Shake_80048A20(1);
            TVTower_VibrateWeak_8013DAB4();
        } else {
            Camera_Shake_80048A20(2);
            TVTower_VibrateStrong_8013DADC();
        }

        if (o->timer > 0x50) {
            memset(&v38, 0, 8);
            v38.vx = o->posX + (((u16)RND() >> 8) - 0x80) * 8;
            v38.vy = -0x1000 - ((u16)RND() >> 8) * 3;
            v38.vz = o->posZ + (((u16)RND() >> 8) - 0x80) * 8;
            v30 = v38;
            Effect_Spawn_80069918(7, &v30);
        }

        if (o->timer > 0x78) {
            memset(&v40, 0, 8);
            v40.vx = o->posX + (((u16)RND() >> 8) - 0x80) * 4;
            { s32 dy = (RND() >> 7) & 0x1FE; v40.vy = -0x1000 - dy; }
            v40.vz = o->posZ + (((u16)RND() >> 8) - 0x80) * 4;
            v38 = v40;
            Effect_Spawn_80069918(7, &v38);
        }

        if (o->timer == 0x96) {
            { s32 k; for (k = 0x14; k >= 0; k--) {
                v40.vx = o->posX;
                { s32 dy = (RND() >> 6) & 0x3FC; v40.vy = -0x1000 - dy; }
                v40.vz = o->posZ;
                Effect_Spawn_80069918(5, &v40);
            } }
        }

        if (o->timer == 0x1E) {
            (*(s16 *)&D_800E6A7E_zako0Status) = 1;
        }
        break;
    case 0:
        o->posX = 0;
        kk = -0x1000;
        o->posY = kk;
        o->posZ = 0x1400;
        o->target.vz = 0x400;
        o->target.vx = 0;
        o->target.vy = kk;
        o->lookAt = o->target;
        o->turnRate = 0x22;

        if (D_80143EF8_bossCtl.waiting != 0) {
            break;
        }

        if (o->animPlaying == 0 && o->animIdx != 2) {
            TVTower_SetActorAnim_80140948(o, 2);
            Sound_PlaySE_800878D0(0x4D);
            Sound_PlaySE_800878D0(0x60);
            Camera_Shake_80048A20(1);
        }

        if (--o->timer == 0) {
            o->state = 2;
            D_80143EF8_bossCtl.timer = 0x14;
            D_80143EF8_bossCtl.charges = 2;
        }

        TVTower_Boss_PushBack_80140BF0(o, 3, 1);
        break;
    case 2:
        {
            TVBossCtl *e1 = &D_80143EF8_bossCtl;
            if (e1->charges == 0 && e1->timer == 0) {
                o->state = 3;
                o->timer = o->hp * 30 + 0x48;
                TVTower_SetActorAnim_80140948(o, 6);
                ((void (*)(TVBossActor *))TVTower_Boss_RingEffects_80140A90)(o);
                e1->timer = 0x3F;
                TVTower_LoopSEAStop_8013DBD0(0xBE);
            }

            if (e1->timer != 0) {
                D_80143EF8_bossCtl.timer--;
            }
        }

        {
            TVBossCtl *e2 = &D_80143EF8_bossCtl;
            if (e2->charges != 0 && e2->timer == 0) {
                e2->charges--;
                e2->chargeDelay = 0x1E;
                v48.vx = o->posX + o->dir.vx / 3;
                v48.vy = o->posY - 0x380;
                { u16 r = D_800AE9D0_rand1 * 5 + 1; e2->attack = (r >> 8) & 1; D_800AE9D0_rand1 = r; }
                e2->timer = 0x12C;
                e2->itemDropped = 0;
                v48.vz = o->posZ + o->dir.vz / 3;
                TVTower_Boss_StartChargeEffect_8013E53C((Entity *)&v48, e2->attack);
                Sound_PlaySE_800878D0(0x8E);
                Sound_PlaySE_800878D0(0x80);
                Effect_SpawnRings_800702E4(&v48, D_8014394C_chargeRings + e2->attack * 0x54, 3, 6, &o->dir);
            }
        }

        {
            TVBossCtl *e3 = &D_80143EF8_bossCtl;
            if (e3->chargeDelay != 0) {
                e3->chargeDelay--;
                e3->timer++;

                if (e3->chargeDelay == 0) {
                    v50.vx = o->posX + o->dir.vx / 3;
                    v50.vy = o->posY - 0x380;
                    v50.vz = o->posZ + o->dir.vz / 3;

                    if (e3->attack == 0) {
                        e3->timer = 0x12C;
                        TVTower_Boss_LaunchDrones_8013F6EC(&v50);
                    } else {
                        e3->timer = 0x78;
                        TVTower_Boss_StartGroundWaves_8013ED18((s16 *)&v50);
                        Effect_SpawnRings_800702E4(&v50, D_801438F8_groundWaveRing, 2, 3, &o->dir);
                        Effect_Spawn_80069918(0x113, &v50);
                    }
                }
            }
        }

        TVTower_Boss_PushBack_80140BF0(o, 3, 1);
        break;
    case 3:
        if (--o->timer == 0) {
            o->state = 4;
            TVTower_SetActorAnim_80140948(o, 7);
            Sound_PlaySE_800878D0(0x27);
            Sound_PlaySE_800878D0(0x28);
        }

        e = &D_80143EF8_bossCtl;
        if (e->timer != 0) {
            e->timer--;
            TVTower_Boss_PushBack_80140BF0(o, e->timer >> 4, 1);
        }
        break;
    case 4:
        if (o->animPlaying == 0) {
            TVTower_Boss_StartTakeoff_8014097C(o);
        }
        break;
    case 8:
        Camera_Shake_80048A20(0);

        if (o->timer != 0 && --o->timer == 0) {
            o->effectC8Frames = 0x7530;
            o->frameCount = 0;
            TVTower_LoopSEAStart_8013DBA8(0xBE);
            Sound_PlaySE_800878D0(0x4D);
        }

        if (o->animPlaying != 0) {
            break;
        }

        o->lookAt.vy = o->target.vy;

        if ((u32)o->frameCount < 0x2A) {
            TVTower_Boss_StepToTarget_801407FC(o, 5, 5, 5);
            o->posY += o->velY;

            if (++o->velY < 0) {
                o->velY = 0;
            }
        } else {
            TVTower_Boss_StepToTarget_801407FC(o, 0x30, 0x40, 0x30);
        }

        if (o->frameCount == 0x2F) {
            memset(&v58, 0, 8);
            v58.vx = o->posX;
            v58.vy = o->posY + 0x100;
            v58.vz = o->posZ;
            v50 = v58;
            Effect_SpawnRings_800702E4(&v50, D_80143754_shakeRing, 1, 0, 0);
            Camera_Shake_80048A20(1);
            Sound_PlaySE_800878D0(0x80);
            Sound_PlaySE_800878D0(0x79);
        }

        if (TVTower_Boss_NearTarget_80140794(o, 0x40)) {
            o->state = 9;
            o->turnRate = 0x38;
            o->orbitStep = 0x16;

            if ((RND() >> 8) & 1) {
                o->orbitStep = -0x16;
            }

            o->turning = 1;
            o->effectC8Frames = 0;
            o->frameCount = 0;
            o->lookAt.vx = o->posX - o->orbitStep;
            o->lookAt.vz = o->posZ;
            o->timer = ((u16)RND() >> 9) + 0x12C;
            TVTower_LoopSEAStop_8013DBD0(0xBE);
            Sound_PlaySE_800878D0(0xBA);
        }
        break;
    case 9:
        TVTower_SetActorAnim_80140948(o, 0);

        if (o->turning != 0) {
            break;
        }

        if (o->orbitAngle == 0x400) {
            o->effectC8Frames = 8;
        }

        if (o->orbitStep > 0) {
            o->dir.vx = -rsin(o->orbitAngle);
            o->dir.vz = rcos(o->orbitAngle);
        } else {
            o->dir.vx = rsin(o->orbitAngle);
            o->dir.vz = -rcos(o->orbitAngle);
        }

        o->dir.vy = 0;
        o->posX = (rcos(o->orbitAngle) * o->orbitRadius) >> 12;
        o->posZ = ((rsin(o->orbitAngle) * o->orbitRadius) >> 12) + 0x400;
        o->posY = -0x1480;
        o->orbitAngle = (o->orbitAngle + o->orbitStep + 0x1000) % 0x1000;
        o->orbitRadius = (u32)(o->orbitRadius * 31 + 0x578) >> 5;

        if (--o->timer == 0) {
            TVTower_Boss_StartRetreat_80140A18(o);
            break;
        }

        if ((u32)o->frameCount < 0x47 || o->timer < 0x47 || o->timer % 63 != 0) {
            break;
        }

        if (o->hp >= 5 || (o->hp >= 3 && ((RND() >> 8) & 7) >= 5)) {
            o->missiles = 3;
            Sound_PlaySE_800878D0(0xA8);
            Sound_PlaySE_800878D0(0x80);
        } else {
            best = 2;
            bestd = 0x4000;

            for (i = 4; i >= 0; i--) {
                tp = &D_80143AC4_divePoints[i];
                d = SquareRoot0((o->posX - tp->vx) * (o->posX - tp->vx) + (o->posZ - tp->vz) * (o->posZ - tp->vz));
                if (d < bestd) {
                    bestd = d;
                    best = i;
                }
            }

            o->state = 0xA;
            o->turning = 1;
            o->timer = 0xA;
            o->velY = 0x32;
            o->divePoint = best;
            o->turnRate = 0x22;
            o->target.vx = D_80143AC4_divePoints[o->divePoint].vx;
            o->target.vy = D_80143AC4_divePoints[o->divePoint].vy;
            o->target.vz = D_80143AC4_divePoints[o->divePoint].vz;
            o->lookAt = o->target;
            Sound_PlaySE_800878D0(0xBA);
            Sound_PlaySE_800878D0(0xAC);
        }
        break;
    case 10:
        if (o->turning != 0) {
            o->posY += 6;
            break;
        }

        o->turnRate = 0x44;

        if (o->effectC8Frames == 0) {
            o->effectC8Frames = 0x7530;
            TVTower_LoopSEAStart_8013DBA8(0xBC);
        }

        if (o->timer != 0) {
            o->posY += o->velY;
            o->velY -= 0xA;

            if (--o->timer != 0) {
                break;
            }

            memset(&v60, 0, 8);
            v60.vx = o->posX;
            v60.vy = o->posY;
            v60.vz = o->posZ;
            v58 = v60;
            Effect_SpawnRings_800702E4(&v58, D_80143754_shakeRing, 1, 0, 0);
            Effect_Explosion_8006B450(v58.vx, v58.vy, v58.vz);
            Camera_Shake_80048A20(2);
            o->velY = -0xF0;
            TVTower_LoopSEAStop_8013DBD0(0xBC);
            Sound_PlaySE_800878D0(0x80);
            Sound_PlaySE_800878D0(0x79);
            break;
        }

        TVTower_Boss_StepToTarget_801407FC(o, 0x40, 0x20, 0x40);
        o->posY += o->velY;
        o->velY += 0x14;
        if (o->velY > 0) {
            o->velY = 0;
        }

        if (TVTower_Boss_NearTarget_80140794(o, 0x5F4)) {
            o->lookAt.vx = D_800EC2A0_player.posX;
            o->lookAt.vy = D_800EC2A0_player.posY;
            o->lookAt.vz = D_800EC2A0_player.posZ;
        }

        if (TVTower_Boss_NearTarget_80140794(o, 0x60)) {
            o->state = 0xB;
            o->turning = 1;
            o->effectC8Frames = 8;
            o->target.vx = D_800EC2A0_player.posX;
            o->target.vy = D_800EC2A0_player.posY;
            o->target.vz = D_800EC2A0_player.posZ;
        }
        break;
    case 11:
        o->posY -= 0xE;

        if (o->turning == 0) {
            o->state = 0xC;
            o->timer = 0x4E;
            Sound_PlaySE_800878D0(0x81);
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 12:
        pl = &D_800EC2A0_player;
        o->turnRate = 4;
        o->target.vx = pl->posX;
        o->target.vy = pl->posY - 0x100;
        o->target.vz = pl->posZ;
        o->lookAt = o->target;
        o->posY += 8;

        if (--o->timer == 0x2E) {
            TVTower_SetActorAnim_80140948(o, 8);
            ((void (*)(TVBossActor *))TVTower_Boss_RingEffects_80140A90)(o);
        }

        if (o->timer == 0) {
            TVTower_SetActorAnim_80140948(o, 1);
            o->state = 0xD;
            o->velY = -0x32;
            o->turnRate = 0xB;
            o->target.vy = -0x1258;
            o->target.vx = pl->posX;
            o->target.vz = pl->posZ;
            o->lookAt = o->target;
            Sound_PlaySE_800878D0(0x8C);
        }
        break;
    case 13:
        TVTower_Boss_StepToTarget_801407FC(o, 0x50, 0, 0x50);
        o->turnRate = 0xB;
        o->posY += o->velY;
        o->velY += 4;

        if (o->posY >= -0x1257) {
            o->velY = 0x14;
            o->state = 0xE;
            o->posY = -0x1258;
            o->effectC8Frames = 0x7530;
            o->target.vy = -0x1258;
            o->target.vx = o->posX + sc[1].vx;
            o->target.vz = o->posZ + sc[1].vz;
            memset(&v60, 0, 8);
            v60.vx = o->posX;
            v60.vy = o->posY;
            v60.vz = o->posZ;
            v58 = v60;
            TVTower_Boss_DropBomb_8013F1B4(&v58);
            Sound_PlaySE_800878D0(0x80);
            Sound_PlaySE_800878D0(0xBA);
        }

        Camera_Shake_80048A20(1);
        break;
    case 14:
        TVTower_Boss_StepToTarget_801407FC(o, 0x50, 0, 0x50);
        o->posY += o->velY;
        o->velY -= 4;
        if (o->velY < 0) {
            o->target.vy = -0x1680;
        }

        o->lookAt = o->target;

        if (o->posY >= -0x1257) {
            o->posY = -0x1258;
        }

        if (o->posY < -0x1680) {
            o->posY = -0x1680;
        }

        if (TVTower_Boss_NearTarget_80140794(o, 0x80)) {
            TVTower_Boss_StartRetreat_80140A18(o);
        }
        break;
    case 15:
        TVTower_Boss_StepToTarget_801407FC(o, 0x40, 0x40, 0x40);

        if (o->animPlaying == 0) {
            TVTower_SetActorAnim_80140948(o, 0);
        }

        if (TVTower_Boss_NearTarget_80140794(o, 0x60)) {
            o->posZ = 0x1400;
            o->state = 0x10;
            o->target.vy = -0x1240;
            o->target.vz = 0x400;
            o->posX = 0;
            o->target.vx = 0;
            o->lookAt = o->target;
            o->turnRate = 0x22;
            o->turning = 1;
            o->velY = -0x1E;
            o->effectC8Frames = 6;
            Sound_PlaySE_800878D0(0x81);
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 16:
        if (o->turning != 0) {
            o->posY += o->velY;
            o->velY += 2;
            if (o->velY >= 0x37) {
                o->velY = 0x36;
            }
        } else {
            if (o->effectC8Frames == 0) {
                o->effectC8Frames = 0x7530;
                TVTower_LoopSEAStart_8013DBA8(0xBC);
            }

            o->velY -= 6;
            if (o->velY < 0x10) {
                o->velY = 0x10;
            }

            o->posY += o->velY;
            {
                s32 ty = -0x1000 - o->posY;
                if (ty >= 0x200) {
                    ty = 0x1FF;
                }

                TVTower_Boss_PushBack_80140BF0(o, ty >> 7, 0);
            }
        }

        if (o->posY >= -0xFFF) {
            o->posY = -0x1000;
            Camera_Shake_80048A20(1);
            memset(&v60, 0, 8);
            v60.vy = -0x1020;
            v60.vx = o->posX;
            v60.vz = o->posZ;
            v58 = v60;
            Effect_SpawnRings_800702E4(&v58, D_80143754_shakeRing, 2, 0, 0);
            o->timer = 0x50;
            o->state = 0;
            TVTower_SetActorAnim_80140948(o, 4);
            TVTower_LoopSEBStop_8013DC38(0xBB);
            TVTower_LoopSEAStop_8013DBD0(0xBC);
            TVTower_LoopSEAStart_8013DBA8(0xBE);
            Sound_PlaySE_800878D0(0x81);
            Sound_PlaySE_800878D0(0x79);
        }
        break;
    }

    if ((*(u32 *)&o->unk70 & 0xFF00FF00) != 0x900) {
        memset(&v60, 0, 8);
        v60.vx = o->lookAt.vx - o->posX;
        v60.vz = o->lookAt.vz - o->posZ;
        o->dir.vy = 0;
        v58 = v60;
        VectorNormalSS(&v58, &v58);
        t = (o->dir.vx * v58.vx + o->dir.vz * v58.vz) >> 12;
        if (rcos(o->turnRate * 2) < t) {
            o->turning = 0;
        }

        if (t < rcos(o->turnRate)) {
            m = (MATRIX *)(sc + 3);
            tc = (o->dir.vz * v58.vx - o->dir.vx * v58.vz) >> 12;
            a = o->turnRate;
            Matrix_Identity_8004639C(m);

            if (tc < 0) {
                a = -a;
            }

            RotMatrixY(a, m);
            ApplyMatrixSV(m, &o->dir, &o->dir);
            VectorNormalSS(&o->dir, &o->dir);
        }
    }

    if (o->state != 0x14) {
        if (o->lookAt.vy < o->posY) {
            o->pitch = (o->pitch + 0xFF5) % 0x1000;
            if ((u32)(o->pitch - 0x801) < 0x6A9) {
                o->pitch = 0xEAA;
            }
        } else if (o->posY < o->lookAt.vy) {
            o->pitch = (o->pitch + 0x100B) % 0x1000;
            if ((u32)(o->pitch - 0x156) < 0x6AA) {
                o->pitch = 0x155;
            }
        } else if (o->pitch != 0) {
            if (o->pitch > 0x800) {
                o->pitch = (o->pitch + 0x100B) % 0x1000;
            } else {
                o->pitch = (o->pitch + 0xFF5) % 0x1000;
            }

            if ((u32)(o->pitch - 0x16) >= 0xFD4) {
                o->pitch = 0;
            }
        }
    }

    o->dir.vy = rsin(o->pitch);
    u = o->dir.vz * o->prevDir.vx;
    u = (u - o->dir.vx * o->prevDir.vz) >> 12;
    // do/while(0): the extra loop depth swaps the registers of u and prevDir.vz; needed for the byte match
    do {
    if (o->dir.vx != o->prevDir.vx || o->dir.vz != o->prevDir.vz) {
        {
            s32 k = u < 0 ? -0xB : 0xB;
            s32 w;

            k += 0x1000;
            w = o->roll;
            w += k;
            o->roll = w % 0x1000;
        }

        if (o->roll < 0x800) {
            if (o->roll >= 0xE4) {
                o->roll = 0xE3;
            }
        } else if (o->roll < 0xF1C) {
            o->roll = 0xF1C;
        }
    } else if (o->roll != 0) {
        if (o->roll < 0x800) {
            o->roll = (o->roll + 0xFF5) % 0x1000;
            if (o->roll > 0x800) {
                o->roll = 0;
            }
        } else {
            o->roll = (o->roll + 0x100B) % 0x1000;
            if (o->roll < 0x800) {
                o->roll = 0;
            }
        }
    }
    } while (0);

    TVTower_Boss_Draw_8013EBC8();
    o->frameCount++;

    if (o->hitCooldown != 0) {
        o->hitCooldown--;
    }

    if (D_80143F04_waitingFlag == 0) {
        if (o->missiles != 0 && (o->frameCount & 3) == 0) {
            memset(&v68, 0, 8);
            v68.vx = o->posX;
            v68.vy = o->posY - 0x100;
            v68.vz = o->posZ;
            v60 = v68;
            TVTower_Boss_LaunchMissile_8013DE7C((TVBossMissilePos *)&v60);
            o->missiles--;
        }

        if (o->state != 0x17 && (o->hp < 5 || o->state == 0x14)) {
            memset(&v68, 0, 8);
            v68.vx = o->posX + (((u16)RND() >> 8) - 0x80) * 8;
            v68.vy = o->posY - (((RND() >> 6) & 0x3FC) + 0x100);
            v68.vz = o->posZ + (((u16)RND() >> 8) - 0x80) * 8;
            v60 = v68;
            Effect_Spawn_80069918(7, &v60);

            if (o->state >= 0x15) {
                Effect_Spawn_80069918(((RND() >> 8) & 3) ? 0x27 : 0x102, &v60);
            }

            Effect_SpawnPuff_8006D5A8(&v60);
        }

        if (o->effectC8Frames != 0) {
            o->effectC8Frames--;
            v68.vx = o->posX + o->dir.vz / 4;
            v68.vy = o->posY - 0x1A4;
            v68.vz = o->posZ - o->dir.vx / 4;
            Effect_SpawnFrom_8006974C(0xC8, &v68, D_80143718_effectScripts, 0);
            v68.vx = o->posX - o->dir.vz / 4;
            v68.vz = o->posZ + o->dir.vx / 4;
            Effect_SpawnFrom_8006974C(0xC8, &v68, D_80143718_effectScripts, 0);
        }
    }

    o->prevDir = o->dir;
    TVTower_Boss_UpdateMissiles_8013DF68(o);
    TVTower_UpdateDebris_8013D6BC();
    TVTower_Boss_UpdateChargeEffect_8013E6E4();
    TVTower_Boss_UpdateDrones_8013F8B8();
    TVTower_Boss_UpdateBomb_8013F240();
    TVTower_Boss_UpdateGroundWaves_8013EE1C(o);
}
