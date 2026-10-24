// specter_land_room46_boss.c: the Specter Land room 0x46 boss, 0x8013D440-0x80141368,
// SpecterLand_BindModel_8013D440 .. SpecterLand_Room46Boss_Update_8013FA2C in address order (36 functions). One of
// the developers' original files, recovered from the link layout: it starts right after the data of the object
// before it (0x8013D3EC-0x8013D440): this linker places each object's rodata, data and bss right behind its code,
// as Sony's LIBMCX objects in bns.00E000 show, so data between two runs of code ends an object; it runs to the end
// of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only
// 7 of its function starts could begin an object unseen (16-aligned, no padding before them); none of them shows
// anything either way, so it is one file as far as the layout shows. The file name is ours: no string in the module
// names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned for each
// of its functions (tools/compiler_assignments.json).
#include "ctx.h"
#include "game.h"
#include "roomgrid.h"
#include "player.h"
#include "room46boss.h"
#include "inline_n.h"

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

// RND as SpecterLand_Room46Boss_DebrisBurst_8013D8E4 uses it
#define RND_ROOM46BOSSDEBRISBURST() ((*(u16 *)&D_800AE9D0_rand1) = (*(u16 *)&D_800AE9D0_rand1) * 5 + 1)

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

#define ABS(x) ((x) < 0 ? -(x) : (x))

// RAND as SpecterLand_Room46Boss_SeekersUpdate_8013E2BC uses it
#define RAND_ROOM46BOSSSEEKERSUPDATE() ((*(u16 *)&D_800AE9D0_rand1) = (*(u16 *)&D_800AE9D0_rand1) * 5 + 1)

// RND as SpecterLand_Room46Boss_Update_8013FA2C uses it
#define RND_ROOM46BOSSUPDATE() ((*(u16 *)&D_800AE9D0_rand1) = (*(u16 *)&D_800AE9D0_rand1) * 5 + 1)

typedef struct AnimEntry {
    u8 pad00[0x18]; // 0x00
    s32 modelOfs;                       // .ZED offset of this entry's model data
    s32 animOfs;                        // .ZED offset of this entry's animation block (u16 count, then {start, end})
} AnimEntry;

typedef struct AnimFile {
    u8 pad00[0x8]; // 0x00
    s32 spawnsOfs;                      // .ZED header: file offset of the spawn entries
} AnimFile;

typedef struct AnimObj {
    u8 pad00[0x18]; // 0x00
    void *animData;                     // animation data past the {start, end} table
} AnimObj;

typedef struct Model {
    u8 pad0[8];
    u16 colourCount;                    // colours lit by the GTE loop
    u16 unkA;
    u32 colours[1];                     // the model's colours (header + 0xC)
} Model;

typedef struct Actor {
    Model *model;                       // model header
    s32 unk4;
    s32 prims;                          // polygon packets for Model_EmitPrims_800180D8
} Actor;

typedef struct Scratch {
    u32 colours[240];                   // lit colours (scratchpad 0x1F800000)
    s16 fogScale;                       // depth-cue scale (D_800EC060_roomGrid.fogScale)
    s16 fogStart;                       // depth-cue start (D_800EC060_roomGrid.fogStart)
    s16 clutOffset;                     // added to each textured prim's clut (0 here)
    s16 uvOffset;                       // scratchpad +0x3C6 (0 here)
    u8 pad3C8[0x2C];
    u8 emitFlags;                       // model emitters' flags byte
} Scratch;

typedef struct {
    u8 pad0[0x14];
    MATRIX *boneMats;                   // MATRIX * per bone
    u8 pad18[0xC];
    s32 posX;                           // position x
    s32 posY;                           // position y
    s32 posZ;                           // position z
    u8 pad30[0x30];
    SVECTOR dir;                        // facing
} DrawModelActor;

typedef struct {
    u8 data[0x4078];
} Buffer;

typedef struct Obj {
    s32 x;
    s32 y;
    s32 z;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 radius;                         // CollisionShape.radius
    s16 unk22;
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Obj;

typedef struct Holder {
    Obj *obj;
    s16 x;
    s16 y;
    s16 z;
} Holder;

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Pos;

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
} Room46BossDebrisUpdateScratch;

typedef struct Unk8013E034 {
    u8 unk00[0x70];
    u8 unk70;
    u8 unk71[0xC];
    u8 unk7D;
} Unk8013E034;

typedef struct {
    s32 vx;                             // x scale (VECTOR for ScaleMatrix in SpecterLand_DrawModel)
    s32 vy;                             // y scale (VECTOR for ScaleMatrix in SpecterLand_DrawModel)
    s32 vz;                             // z scale (VECTOR for ScaleMatrix in SpecterLand_DrawModel)
    s32 unkC;
} Struct16;

typedef struct {
    SVECTOR eyeTarget;                  // camera eye target (Camera_EaseEye_80047484 reads scratchpad 0x00)
    SVECTOR atTarget;                   // camera look-at target (Camera_EaseAt_80047578 reads scratchpad 0x08)
    SVECTOR focus;                      // focus point (Spike, z capped at the boss)
} CamScratch;

typedef struct {
    s32 w[4];
} Tbl;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

typedef struct {
    u8 pad[0x24];
    s16 unk24;
} Hit;

typedef struct {
    u8 pad[4];
    s16 x;
    s16 y;
    s16 z;
} Pos4;

extern Game D_800EC410_game;
extern void *D_80142240_actorModels[];
extern u16 *D_80142250_actorAnims[];
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;
extern Player D_800EC2A0_player;
extern Room46BossDebris D_80142368_debris[];
extern u16 D_800AE9D0_rand1[];
extern u8 *D_800EC414_gamePrim;
extern short D_800EC388_playerCookies;
extern unsigned char D_800F5281_slingAmmoFlash;
extern s32 D_80142728_loopSE;
extern Room46BossBody D_80142260_bossBody;
extern Room46BossWeakPoint D_801422F8_weakPoint;
extern Room46BossCtl D_80141880_bossCtl;
extern s16 D_800E6A7E_zako0Status;
extern u8 D_800AF920_bossOff;
extern Room46BossSeeker D_80141D20_seekers[];
extern Room46BossFlungDriver D_801421C0_flungDriver;
extern Struct16 D_80141384_flungDriverScale;
extern u8 D_80141881_bossState;
extern s32 D_80141870_glowPhase;
extern u8 D_80141860_bossScale[];
extern u8 D_800B4E48_playerBodyPoint[];
extern u8 D_80141640_effectScripts[];
extern s32 D_800EC2C4_playerPosX;
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69D6_camSlingshotAim;
extern Room46BossMissile D_801418A0_missiles[8];
extern Tbl D_80141394_missileScale;
extern s32 D_8014231C_weakPointShape;
extern s32 D_8014188C_stateTimer;
extern s32 D_80141890_farTimer;
extern Pos4 D_80142730_chargeHitPoint;
extern u8 D_80141708_chargeStartRing[];
extern u8 D_80141660_jetRing[];
extern u8 D_80141858_jetTexture[];
extern u8 D_801416B4_crashRing[];
extern u8 D_80141804_deathRings[];
extern u8 D_8014175C_hitRing[];

extern void Model_BindAuto_80015BC0(AnimObj *, void *);
extern void Model_EmitPrims_800180D8(s32 *, s32, s32 *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 RotTransPers(SVECTOR *, s32 *, s32 *, s32 *);
extern void Matrix_FromDir_8001486C(SVECTOR *, MATRIX *);
extern void ScaleMatrix(MATRIX *, void *);
extern void Model_PoseBones_800157A0(DrawModelActor *, s32);
extern void Model_ProjectVerts_80016A80(DrawModelActor *);
extern Obj *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Items_Drop_80083B78(int, int, int, int);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Sound_StopSE_80088144(Unk8013E034 *arg0, s32 arg1);
extern s32 Save_ProgressByte_8009648C(s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void Target_Add_8007CDE8(Room46BossVec3 *);
extern void Collision_Remove_80072078(void *);
extern void Target_Remove_8007CE24(Room46BossVec3 *);
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Effect_SpawnZigzag_80070BD0(Room46BossVec3 *, s32, s32, s32);
extern s16 rcos(s32);
extern s16 rsin(s32);
extern void *memset(void *, s32, s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Camera_ResetFollowToEye_80049534(Room46BossCtl *);
extern void Slingshot_AimMarker_8004AF98(s32);
extern void Camera_EaseAt_80047578(s32, s32, s32, s32);
extern void Camera_EaseEye_80047484(s32, s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, SVECTOR *);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, void *, s32);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void Effect_GroundImpact_8006B5D0(s16, s16, s16);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern Hit *Collision_GetShape_800721D0(s32);
extern s32 Collision_GetType_80072214(s32);
extern void Player_SetMode_8007B3D4(s32);

void SpecterLand_Room46Boss_SeekersInit_8013E14C(void);
void SpecterLand_Room46Boss_FlungDriverInit_8013EC5C(void);
void SpecterLand_Room46Boss_SetState_8013EF00(s8 state);
void SpecterLand_Room46Boss_SetAnim_8013EF0C(Room46BossBody *self, s32 anim);
void SpecterLand_Room46Boss_MissilesInit_8013F544(void);

// ---- Models and hit spheres -----------------------------------------------

void SpecterLand_BindModel_8013D440(s32 idx, AnimObj *obj, void **anims) {
    AnimFile *file;
    AnimEntry *table;
    u16 *ptr;
    void *next;

    file = D_800EC410_game.zakoData;
    D_80142240_actorModels[idx] = (u8 *)file + (table = (AnimEntry *)((u8 *)file + file->spawnsOfs))[idx].modelOfs;
    D_80142250_actorAnims[idx] = ptr = (u16 *)((u8 *)D_800EC410_game.zakoData + table[idx].animOfs);
    next = (void *)((u8 *)ptr + 4);
    *anims = next;
    obj->animData = (void *)((u8 *)next + (*ptr * 4));
    Model_BindAuto_80015BC0(obj, D_80142240_actorModels[idx]);
}

// Lights the model vertex colours with the GTE at full (tint 0) or half intensity plus the tint, then emits the prims.
void SpecterLand_EmitModelTinted_8013D4E0(s32 *ot, s32 *verts, Actor *actor, s32 tint) {
    Scratch *sp = (Scratch *)0x1F800000;
    s32 temp = actor->prims;
    s32 i;
    u32 *src;
    u32 *dst;

    if (tint == 0) {
        dst = sp->colours;
        src = actor->model->colours;

        for (i = 0; i < actor->model->colourCount; i++) {
            gte_ldirv(0x1000, 0, 0);
            gte_ldrgb(&src[i]);
            gte_cc();
            gte_strgb(&dst[i]);
        }
    } else {
        dst = sp->colours;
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

s32 SpecterLand_DrawModel_8013D63C(DrawModelActor *actor, void *scale, s32 tint) {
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
        y < -0x80 || y > 0x1C8 || depth > 0x1000 || depth <= 0) {
        return 1;
    }

    Matrix_FromDir_8001486C(&actor->dir, actor->boneMats);
    ScaleMatrix(actor->boneMats, scale);
    Model_PoseBones_800157A0(actor, 3);
    Model_ProjectVerts_80016A80(actor);
    SpecterLand_EmitModelTinted_8013D4E0((s32 *)((Buffer *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot), (s32 *)&D_800E7DC0_projVerts, (Actor *)actor, tint);
    return 0;
}

void SpecterLand_AddHitSphereEx_8013D77C(Holder *h, s32 owner, s32 radius, s16 attack, s16 collFlags) {
    s32 dx;
    s32 dz;

    dx = D_800EC2A0_player.posX - h->x;
    dz = D_800EC2A0_player.posZ - h->z;
    if (((dx * dx) + (dz * dz)) > 0x24000) {
        h->obj = 0;
        return;
    }

    h->obj = Collision_AllocShape_80072280();
    if (h->obj != 0) {
        h->obj->x = h->x;
        h->obj->y = h->y;
        h->obj->z = h->z;
        h->obj->radius = radius;
        h->obj->unk24 = attack | 1;
        h->obj->flags = collFlags;
        Collision_Set_80071EA4(7, (void *)h->obj, (void *)owner);
    }
}

void SpecterLand_AddHitSphere_8013D890(int a, int b, int c, s16 d) {
    SpecterLand_AddHitSphereEx_8013D77C((Holder *)a, b, c, 0, (s16)d);
}

// ---- Debris ---------------------------------------------------------------

void SpecterLand_Room46Boss_DebrisClear_8013D8BC(void) {
    s32 i;

    for (i = 79; i >= 0; i--) {
        D_80142368_debris[i].life = 0;
    }
}

void SpecterLand_Room46Boss_DebrisBurst_8013D8E4(Pos *pos) {
    s32 i;
    Room46BossDebris *p;
    u16 x;
    u16 y;
    u16 z;

    x = pos->x;
    y = pos->y;
    z = pos->z;

    for (i = 0x4F; i >= 0; i--) {
        p = &D_80142368_debris[i];
        p->life = ((RND_ROOM46BOSSDEBRISBURST() >> 8) & 0x1F) + 0x28;
        p->x = x + (((RND_ROOM46BOSSDEBRISBURST() >> 8) - 0x80) * 2);
        p->y = y - (((RND_ROOM46BOSSDEBRISBURST() >> 8) - 0x80) * 2);
        p->z = z + (((RND_ROOM46BOSSDEBRISBURST() >> 8) - 0x80) * 2);
        p->vx = ((s32)((RND_ROOM46BOSSDEBRISBURST() >> 8) - 0x80)) / 2;
        p->vy = -((RND_ROOM46BOSSDEBRISBURST() >> 8) & 0x3F) - 0x20;
        p->vz = ((s32)((RND_ROOM46BOSSDEBRISBURST() >> 8) - 0x80)) / 2;
    }
}

void SpecterLand_Room46Boss_DebrisUpdate_8013DA4C(void) {
    Room46BossDebrisUpdateScratch *sp = (Room46BossDebrisUpdateScratch *)0x1F800000;
    Room46BossDebris *p;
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
        p = &D_80142368_debris[i];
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

void SpecterLand_Room46Boss_RumbleHit_8013DE1C(void) {
    Pad_Vibrate_8001418C(1, 0xC8, 0xA);
}

void SpecterLand_Room46Boss_RumbleLow_8013DE44(void) {
    Pad_Vibrate_8001418C(1, 0x3C, 2);
}

void SpecterLand_Room46Boss_RumbleHigh_8013DE6C(void) {
    Pad_Vibrate_8001418C(1, 0x78, 2);
}

void SpecterLand_SeekerDropItem_8013DE94(int pos) {
    int item;
    unsigned int temp;

    item = 1;

    if (D_800EC388_playerCookies >= 3) {
        temp = ((*(unsigned short *)&D_800AE9D0_rand1) * 5) + 1;
        (*(unsigned short *)&D_800AE9D0_rand1) = temp;

        if ((temp >> 8) & 1) {
            item = 6;

            if (D_800EC410_game.slingFlashMax == D_800F5281_slingAmmoFlash) {
                item = 3;
            }
        }
    }

    Items_Drop_80083B78(item, pos, 3, 0);
}

// ---- Looping sound --------------------------------------------------------

void SpecterLand_Room46Boss_LoopSEReset_8013DF28(void) {
    D_80142728_loopSE = -1;
}

void SpecterLand_Room46Boss_LoopSEStart_8013DF38(s32 se) {
    D_80142728_loopSE = Sound_PlayLooped_800879B8(0, se);
}

// se is the SE number (0xB1 / 0xB2 from BossUpdate) despite its pointer type; the handle is not reset to -1.
s32 SpecterLand_Room46Boss_LoopSEStop_8013DF60(Unk8013E034 *se) {
    if (D_80142728_loopSE != -1) {
        Sound_StopSE_80088144(se, D_80142728_loopSE);
    }
}

// ---- Init -----------------------------------------------------------------

// Room 0x46 boss init: skipped (D_800AF920_bossOff = 1) once Save_ProgressByte(8) == 5; the boss stays dormant until Mechanism_BossGateUpdate calls SpecterLand_Room46Boss_StartFight (after cutscene 7, or at once from gate state 2).
void SpecterLand_Room46Boss_Init_8013DF90(void) {
    s32 i;
    Room46BossBody *p;

    if (Save_ProgressByte_8009648C(8) == 5) {
        D_800AF920_bossOff = 1;
        return;
    }

    D_800E6A7E_zako0Status = 0;

    for (i = 0, p = ((Room46BossBody *)&D_80142260_bossBody); i < 1; i++, p++) {
        SpecterLand_BindModel_8013D440(i, (AnimObj *)p, (void **)&p->anims);
        p->unk87 = 5;
        p->hp = 5;
        p->active = 1;
        p->posX = 0x600;
        p->posY = -0xA00;
        p->posZ = -0x1B40;
        p->dir.vx = 0;
        p->dir.vy = 0;
        p->dir.vz = 0x1000;
        SpecterLand_Room46Boss_SetAnim_8013EF0C(p, 0);
        p->spin = 0;
        p->recoil = 0;
        p->weakHitCooldown = 0;
        p->bodyHitCooldown = 0;
        Collision_Set_80071EA4(5, &p->posX, p);
        p->attack = 1;
        p->collFlags = -0x3E00;
        p->radius = 0x1C2;
        p->height = 0x168;
    }

    D_80141880_bossCtl.dormant = 1;
    SpecterLand_Room46Boss_SetState_8013EF00(0);
    D_80141880_bossCtl.farTimer = 0;
    D_80141880_bossCtl.itemDropped = 0;
    D_80141880_bossCtl.bodyGone = 0;
    D_80141880_bossCtl.camReleased = 0;
    Collision_Set_80071EA4(5, &D_801422F8_weakPoint.posX, &D_801422F8_weakPoint);
    D_801422F8_weakPoint.collFlags = 0x4000;
    D_801422F8_weakPoint.radius = 0x50;
    D_801422F8_weakPoint.attack = 0;
    D_801422F8_weakPoint.height = 0x80;
    SpecterLand_Room46Boss_MissilesInit_8013F544();
    SpecterLand_Room46Boss_SeekersInit_8013E14C();
    SpecterLand_Room46Boss_FlungDriverInit_8013EC5C();
    SpecterLand_Room46Boss_DebrisClear_8013D8BC();
    SpecterLand_Room46Boss_LoopSEReset_8013DF28();
}

// ---- Seekers --------------------------------------------------------------

void SpecterLand_Room46Boss_SeekersInit_8013E14C(void) {
    s32 i;
    Room46BossSeeker *p;

    i = 7;
    p = D_80141D20_seekers;
    do {
        SpecterLand_BindModel_8013D440(2, (AnimObj *)p, (void **)&p->anims);
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}

void SpecterLand_Room46Boss_SeekersClear_8013E1AC(void) {
    s32 i;
    Room46BossSeeker *p;

    i = 7;
    p = D_80141D20_seekers;
    do {
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}

void SpecterLand_Room46Boss_SeekerSpawn_8013E1D0(s16 *pos, s32 type) {
    Room46BossSeeker *p;
    s32 i;

    p = D_80141D20_seekers;
    for (i = 0; i < 8; i++, p++) {
        if (p->state == 0) {
            p->state = 1;
            p->delay = i << 5;
            p->shape = 0;
            p->timer = 0;
            p->pos.vx = pos[0];
            p->pos.vy = pos[1];
            p->pos.vz = pos[2];
            p->vel.vx = 0;
            p->vel.vy = 0;
            p->vel.vz = 0;
            p->limit = 0xFFFF;
            p->knockTimer = 0;
            p->modeTimer = 0;
            p->hp = 2;
            p->mode = type;

            switch (type) {
            case 0:
                break;
            case 2:
                break;
            case 4:
                p->vel.dash = 0;
                (*(u16 *)&D_800AE9D0_rand1) = (*(u16 *)&D_800AE9D0_rand1) * 5 + 1;
                p->vel.dashWait = (((*(u16 *)&D_800AE9D0_rand1) >> 8) & 0xF) + 8;
                break;
            }

            p->animFrame = 0;
            return;
        }
    }
}

// Up to 8 seekers: modes 0-3 steer toward Spike, mode 4 dashes from side to side while drifting toward +z; each
// bursts once timer > limit or at z >= -0xC3F. Two attack-shape contacts (contact kind 0xB) destroy one; the
// first knocks it away from Spike.
void SpecterLand_Room46Boss_SeekersUpdate_8013E2BC(void) {
    VECTOR sc;
    SVECTOR v;
    SVECTOR d;
    Room46BossSeeker *o;
    s32 i;
    s32 c;
    s32 len;
    u16 r;

    for (i = 7, o = D_80141D20_seekers; i >= 0; i--, o++) {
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
        sc.vx = 0x1800;
        sc.vy = 0x1800;
        sc.vz = 0x1800;

        if (o->state == 1) {
            Effect_Spawn_80069918(0x113, &v);
            Sound_PlaySE_800878D0(0x18);
            o->state = 2;
            Collision_Set_80071EA4(4, &o->pos, &D_80142260_bossBody);
            o->attack = 1;
            o->collFlags = 0x200;
            o->radius = 0x60;
            o->height = 0x40;
            Target_Add_8007CDE8(&o->cur);
        } else if (o->state == 3) {
            o->state = 0;
            Collision_Remove_80072078(&o->pos);
            Target_Remove_8007CE24(&o->cur);
        } else {
            o->pos.vx += o->vel.vx;
            o->pos.vy += o->vel.vy;
            o->pos.vz += o->vel.vz;

            if (o->timer & 1) {
                Effect_Spawn_80069918(9, &v);
            }

            if (o->pos.vz >= -0xC3F || o->timer > o->limit) {
                Effect_Spawn_80069918(0x102, &v);
                Sound_PlaySE_800878D0(0x4D);
                o->timer = 0;
                o->state = 3;
            } else if (o->state == 2 && (o->contact >> 28) == 0xB) {
                if (--o->hp == 0) {
                    Effect_Spawn_80069918(0x102, &v);
                    Sound_PlaySE_800878D0(0x4D);
                    o->timer = 0;
                    o->state = 3;

                    if (D_80141880_bossCtl.itemDropped == 0 && !((RAND_ROOM46BOSSSEEKERSUPDATE() >> 8) & 1)) {
                        SpecterLand_SeekerDropItem_8013DE94((int)&v);
                        D_80141880_bossCtl.itemDropped = 1;
                    }
                } else {
                    o->state = 4;
                    Effect_Spawn_80069918(0x113, &v);
                    o->knockTimer = 0x20;
                    o->vel.vx = o->pos.vx - D_800EC2A0_player.posX;
                    o->vel.vy = 0;
                    o->vel.vz = o->pos.vz - D_800EC2A0_player.posZ;
                    VectorNormalSS((SVECTOR *)&o->vel, (SVECTOR *)&o->vel);
                    o->vel.vx >>= 5;
                    o->vel.vz >>= 5;
                    o->mode = (RAND_ROOM46BOSSSEEKERSUPDATE() >> 8) & 1;
                    Sound_PlaySE_800878D0(0x67);
                }
            }

            if (o->state == 4) {
                o->vel.vx = o->vel.vx * 3 / 4;
                o->vel.vz = o->vel.vz * 3 / 4;

                if (--o->knockTimer == 0) {
                    o->state = 2;
                }

                if ((o->timer & 3) == 0) {
                    Effect_SpawnZigzag_80070BD0(&o->cur, 1, 0, 0x20);
                }
            }

            d.vx = D_800EC2A0_player.posX - o->pos.vx;
            d.vy = D_800EC2A0_player.posY - (s16)(o->pos.vy + 0x80);
            d.vz = D_800EC2A0_player.posZ - o->pos.vz;
            len = VectorNormalSS(&d, &d);

            if (o->knockTimer == 0) {
                switch (o->mode) {
                case 0:
                    if (len <= 0x3FFFF && o->limit == 0xFFFF) {
                        o->limit = 0xF0;
                    }

                    o->vel.vx = (o->vel.vx * 31 >> 5) + (d.vx >> 10);
                    o->vel.vz = (o->vel.vz * 31 >> 5) + (d.vz >> 10);
                    o->vel.vx = o->vel.vx < -0x1C ? -0x1C : (o->vel.vx > 0x1C ? 0x1C : o->vel.vx);
                    o->vel.vz = o->vel.vz < -0x1C ? -0x1C : (o->vel.vz > 0x1C ? 0x1C : o->vel.vz);

                    if (((RAND_ROOM46BOSSSEEKERSUPDATE() >> 8) & 0x1F) == 0) {
                        Sound_PlaySE_800878D0(0x97);
                    }
                    break;
                case 1:
                    o->vel.vx = d.vx >> 9;
                    o->vel.vz = d.vz >> 9;

                    if (++o->modeTimer > 0x10) {
                        o->modeTimer = 0;
                        o->vel.vx = d.vx >> 6;
                        o->vel.vz = d.vz >> 6;
                        o->mode = 2;
                        Sound_PlaySE_800878D0(0x97);
                    }
                    break;
                case 2:
                    if (len <= 0x3FFFF && o->limit == 0xFFFF) {
                        o->limit = 0xF0;
                    }

                    if (++o->modeTimer >= 0x1F || len <= 0x9C3F) {
                        o->modeTimer = 10;
                        o->mode = 3;
                    }
                    break;
                case 3:
                    o->vel.vx = o->vel.vx * 15 / 16;
                    o->vel.vz = o->vel.vz * 15 / 16;

                    if (--o->modeTimer == 0) {
                        o->modeTimer = 0;
                        o->mode = 1;
                    }
                    break;
                case 4:
                    if (o->vel.dashWait != 0 && o->vel.dash == 0) {
                        if (--o->vel.dashWait == 0) {
                            r = RAND_ROOM46BOSSSEEKERSUPDATE();
                            o->vel.dash = ((RAND_ROOM46BOSSSEEKERSUPDATE() >> 8) & 0xF) + 0x14;
                            o->vel.vx = ((r >> 8) & 2) - 1;
                            o->vel.dashWait = ((RAND_ROOM46BOSSSEEKERSUPDATE() >> 8) & 0xF) + 8;
                        }
                    }

                    if (o->vel.dash < 5) {
                        o->vel.vz += 3;
                        o->vel.vx = o->vel.vx * 3 / 4;
                    }

                    if (o->vel.dash != 0) {
                        o->vel.dash--;

                        if (o->vel.vx >= 0) {
                            o->vel.vx += 3;
                        } else {
                            o->vel.vx -= 3;
                        }

                        o->vel.vz = o->vel.vz * 3 / 4;
                    }

                    o->vel.vx = o->vel.vx < -0x20 ? -0x20 : (o->vel.vx > 0x20 ? 0x20 : o->vel.vx);
                    o->vel.vz = o->vel.vz < -0x40 ? -0x40 : (o->vel.vz > 0x40 ? 0x40 : o->vel.vz);

                    if (o->pos.vx < -0x180) {
                        o->pos.vx = -0x180;
                    }

                    if (o->pos.vx > 0xD80) {
                        o->pos.vx = 0xD80;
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
                SpecterLand_AddHitSphere_8013D890((int)&o->shape, (int)&D_80142260_bossBody, 0x50, 0x200);
            }
        }

        {
            Room46BossAnimRange *a = o->anims;
            if (a->end < ++o->animFrame) {
                o->animFrame = a->start;
            }
        }

        c = 0;

        if (o->state == 4) {
            if (o->timer & 1) {
                c = 0x141E80;
            }
        } else {
            VectorNormalSS((SVECTOR *)&o->vel, &o->dir);
        }

        SpecterLand_DrawModel_8013D63C((DrawModelActor *)o, (void *)&sc, c);
    }
}

// ---- The flung driver -----------------------------------------------------

void SpecterLand_Room46Boss_FlungDriverInit_8013EC5C(void) {
    SpecterLand_BindModel_8013D440(3, (AnimObj *)&D_801421C0_flungDriver, (void **)&D_801421C0_flungDriver.anims);
    D_801421C0_flungDriver.timer = 0;
}

void SpecterLand_Room46Boss_FlungDriverLaunch_8013EC94(s16 x, s16 y, s16 z) {
    D_801421C0_flungDriver.timer = 0x14;
    D_801421C0_flungDriver.pos.vx = x;
    D_801421C0_flungDriver.pos.vy = y;
    D_801421C0_flungDriver.pos.vz = z;
    D_801421C0_flungDriver.velY = -0x5A;
}

void SpecterLand_Room46Boss_FlungDriverUpdate_8013ECD4(void) {
    Struct16 scale;
    SVECTOR fxPos;
    SVECTOR pos;
    s32 angle;
    u16 frame;

    scale = D_80141384_flungDriverScale;

    if (D_801421C0_flungDriver.timer != 0) {
        frame = D_801421C0_flungDriver.animFrame + 1;
        D_801421C0_flungDriver.animFrame = frame;

        if (D_801421C0_flungDriver.anims->end < frame) {
            D_801421C0_flungDriver.animFrame = D_801421C0_flungDriver.anims->start;
        }

        angle = (D_801421C0_flungDriver.timer << 9) % 4096;
        D_801421C0_flungDriver.dir.vx = rcos(angle);
        D_801421C0_flungDriver.dir.vy = 0;
        D_801421C0_flungDriver.dir.vz = rsin(angle);
        SpecterLand_DrawModel_8013D63C((DrawModelActor *)&D_801421C0_flungDriver, (void *)&scale, 0);
        memset(&pos, 0, 8);
        pos.vx = D_801421C0_flungDriver.pos.vx;
        pos.vy = D_801421C0_flungDriver.pos.vy - 0x40;
        pos.vz = D_801421C0_flungDriver.pos.vz;
        fxPos = pos;
        Effect_Spawn_80069918(5, &fxPos);
        Effect_Spawn_80069918(5, &fxPos);
        Effect_Spawn_80069918(0x28, &fxPos);
        Effect_Spawn_80069918(0x30, &fxPos);
        D_801421C0_flungDriver.pos.vy += D_801421C0_flungDriver.velY;
        D_801421C0_flungDriver.velY += 2;
        D_801421C0_flungDriver.timer--;
    }
}

// ---- States and animation -------------------------------------------------

void SpecterLand_Room46Boss_ToIdle_8013EE74(void) {
    SpecterLand_Room46Boss_SetState_8013EF00(1);
    SpecterLand_Room46Boss_SetAnim_8013EF0C(&D_80142260_bossBody, 0);
    D_80141880_bossCtl.idleTimer = 0x1E;
    D_80141880_bossCtl.farTimer = 0;
}

void SpecterLand_Room46Boss_StartFight_8013EEB8(void) {
    D_80141880_bossCtl.dormant = 0;
    SpecterLand_Room46Boss_ToIdle_8013EE74();
    D_80141880_bossCtl.attacks = 0;
    D_80141880_bossCtl.idleTimer = 0x5A;
    SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB1);
    Sound_PlaySE_800878D0(4);
}

void SpecterLand_Room46Boss_SetState_8013EF00(s8 state) {
    D_80141881_bossState = state;
}

void SpecterLand_Room46Boss_SetAnim_8013EF0C(Room46BossBody *self, s32 anim) {
    if (self->animIdx != anim) {
        u16 frame;

        self->animIdx = anim;
        frame = self->anims[anim].start;
        self->animPlaying = 1;
        self->animHold = 0;
        self->animFrame = frame;
    }
}

void SpecterLand_Room46Boss_StepAnim_8013EF44(Room46BossBody *self) {
    self->animFrame++;
    if (self->animFrame == self->anims[self->animIdx].end) {
        self->animPlaying = 0;
    }

    if (self->anims[self->animIdx].end < self->animFrame) {
        if (self->animHold == 1) {
            self->animFrame = self->animFrame - 1;
        } else {
            self->animFrame = self->anims[self->animIdx].start;
        }
    }
}

// ---- Drawing, the push and the camera -------------------------------------

void SpecterLand_Room46Boss_Draw_8013EFCC(Room46BossBody *a) {
 s32 light;
 s32 phase;

 if(a->recoil) {
  a->posZ -= a->recoil;
  a->recoil += a->recoilStep;
  a->recoilStep += 8;

  if(a->recoil > 0) a->recoil=0;
 }

 light=0;
 if(a->hp==0) { phase=(D_800EC410_game.frame&1)*240; light=phase|0x10000; }
 else if(a->hp==2) { phase=D_80141870_glowPhase&15; if(phase>=8) phase=15-phase; light=(phase<<4)|0x10000; }
 else if(a->hp<2) { phase=D_80141870_glowPhase&7; if(phase>=4) phase=7-phase; light=(phase<<5)|0x10000; }
 SpecterLand_DrawModel_8013D63C((DrawModelActor *)a,D_80141860_bossScale,light);
 D_80141870_glowPhase=(D_80141870_glowPhase+1)&255;
}

void SpecterLand_Room46Boss_PushSpike_8013F0E0(void) {
    s32 x;
    s32 y;

    if (D_80141880_bossCtl.pushTime != 0) {
        x = D_80141880_bossCtl.pushX;
        y = D_80141880_bossCtl.pushZ;
        D_80141880_bossCtl.pushTime--;
        D_800EC2A0_player.moveX = x;
        D_800EC2A0_player.moveZ = y;

        if (D_800EC2A0_player.posZ >= -0xC3F) {
            D_800EC2A0_player.posZ = -0xC40;
        }

        if (D_800EC2A0_player.posZ < -0x1FA4) {
            D_800EC2A0_player.posZ = -0x1FB8;
        }

        D_80141880_bossCtl.pushX = (x * 7) / 8;
        D_80141880_bossCtl.pushZ = (y * 7) / 8;
        Effect_SpawnFrom_8006974C(0xCE, (SVECTOR *)&D_800B4E48_playerBodyPoint, D_80141640_effectScripts, 0);
    }
}

// Room 0x46 boss camera hook: frames Spike and the boss during the fight; returns 0 (normal camera) while the boss is dormant, and once the boss is gone from the frame Spike is at x < -0x180 (SE 4, Camera_ResetFollowToEye).
s32 SpecterLand_Room46Boss_Camera_8013F1AC(s32 cam) {
    CamScratch *scr = (CamScratch *)0x1F800000;
    Room46BossBody *ctx = &D_80142260_bossBody;
    s32 ofs;

    if (D_80141880_bossCtl.dormant != 0) {
        return 0;
    }

    if (ctx->active == 0) {
        if (D_80141880_bossCtl.camReleased != 0) {
            return 0;
        }

        if (D_800EC2C4_playerPosX < -0x180) {
            D_80141880_bossCtl.camReleased = 1;
            Camera_ResetFollowToEye_80049534(&D_80141880_bossCtl);
            Sound_PlaySE_800878D0(4);
        }
    }

    if (D_80141880_bossCtl.camReleased != 0) {
        return 0;
    }

    scr->focus.vx = D_800EC2A0_player.posX;
    scr->focus.vy = D_800EC2A0_player.posY - 0x80;
    scr->focus.vz = D_800EC2A0_player.posZ;

    if (ctx->posZ < D_800EC2A0_player.posZ) {
        scr->focus.vz = ctx->posZ;
    }

    scr->atTarget.vy = -0xA00;
    scr->eyeTarget.vx = ((D_800EC2A0_player.posX - 0x600) * 3) / 2 + 0x600;
    scr->eyeTarget.vy = ctx->posY - 0x44C;
    scr->eyeTarget.vz = scr->focus.vz - 0x640;
    scr->atTarget.vx = (D_800EC2A0_player.posX - 0x600) / 2 + 0x600;
    scr->atTarget.vz = scr->eyeTarget.vz + 0xBB8;

    if (D_80141880_bossCtl.state == 0xD) {
        scr->eyeTarget.vz = scr->eyeTarget.vz + 0x320;
    } else if (((D_80141880_bossCtl.state == 4) || (D_80141880_bossCtl.state == 8)) &&
               (ctx->posZ < D_800EC2A0_player.posZ)) {
        scr->eyeTarget.vz = scr->eyeTarget.vz + 0x400;
        scr->atTarget.vz = scr->atTarget.vz + 0x400;
        scr->atTarget.vy = scr->atTarget.vy + 0x258;
    } else if (D_80141880_bossCtl.state == 0x14) {
        scr->eyeTarget.vz = scr->eyeTarget.vz - 0x400;
    } else if (D_80141880_bossCtl.state == 0x18) {
        ofs = -0x258;

        if (ctx->posX < D_800EC2C4_playerPosX) {
            ofs = 0x258;
        }

        (*(u16 *)&D_800AE9D0_rand1) = (*(u16 *)&D_800AE9D0_rand1) * 5 + 1;
        scr->atTarget.vx = scr->atTarget.vx + ((ofs - ctx->velX * 8) + (((*(u16 *)&D_800AE9D0_rand1) >> 8) - 0x80));
        (*(u16 *)&D_800AE9D0_rand1) = (*(u16 *)&D_800AE9D0_rand1) * 5 + 1;
        scr->eyeTarget.vx = scr->eyeTarget.vx + ((ctx->velX * 8 - ofs) + (((*(u16 *)&D_800AE9D0_rand1) >> 8) - 0x80));
        (*(u16 *)&D_800AE9D0_rand1) = (*(u16 *)&D_800AE9D0_rand1) * 5 + 1;
        scr->eyeTarget.vz = scr->eyeTarget.vz + ((*(u16 *)&D_800AE9D0_rand1) >> 8);
    } else if (D_80141880_bossCtl.state == 0x19) {
        if (D_80141880_bossCtl.stateTimer >= 0x49) {
            scr->eyeTarget.vz = scr->eyeTarget.vz + 0x400;
            scr->atTarget.vy = scr->atTarget.vy - 0x100;
        } else {
            scr->eyeTarget.vz = scr->eyeTarget.vz - 0x200;
        }
    }

    scr->eyeTarget.vx = (scr->eyeTarget.vx < 0x80) ? 0x80 : ((scr->eyeTarget.vx > 0xB80) ? 0xB80 : scr->eyeTarget.vx);

    if ((D_800EC392_heldGadget == 3) && (D_800E69D6_camSlingshotAim != 1)) {
        Slingshot_AimMarker_8004AF98(cam);
    }

    Camera_EaseAt_80047578(cam, 8, 0x18, 0x10);
    Camera_EaseEye_80047484(cam, 8, 0x18, 8);
    return 1;
}

// ---- Missiles -------------------------------------------------------------

void SpecterLand_Room46Boss_MissilesInit_8013F544(void) {
    Room46BossMissile *p;
    s32 i;

    i = 0;
    p = D_801418A0_missiles;
    do {
        SpecterLand_BindModel_8013D440(1, (AnimObj *)p, (void **)&p->anims);
        p->active = 0;
        i++;
        p++;
    } while (i < 8);
}

void SpecterLand_Room46Boss_MissileFire_8013F5A8(s16 *pos) {
    s32 i;
    s32 n;
    u16 r;
    u32 nv;
    u32 r2;
    s16 d;

    Player *cam;
    Room46BossMissile *p = D_801418A0_missiles;
    for (i = 0; i < 8; i++, p++) {
        if (p->active == 0) {
            cam = &D_800EC2A0_player;
            p->active = 1;
            p->posX = pos[0];
            p->posY = pos[1];
            r = D_800AE9D0_rand1[0];
            { s32 z = pos[2]; r = r * 5 + 1; p->posZ = z; }
            D_800AE9D0_rand1[0] = r;
            r = (r >> 8) & 0x1F;
            d = (cam->posX - pos[0]) / 24;
            r2 = D_800AE9D0_rand1[0] * 5 + 1; D_800AE9D0_rand1[0] = r2;
            nv = r;
            p->velX = d + nv - 15;
            p->velY = -16;
            p->velZ = ((r2 >> 8) & 0xF) + 30;
            Effect_SpawnFrom_8006974C(0xCA, (SVECTOR *)pos, D_80141640_effectScripts, 0);

            for (n = 8; n > 0; n--) {
                Effect_SpawnFrom_8006974C(0xCB, (SVECTOR *)pos, D_80141640_effectScripts, 0);
            }

            Sound_PlaySE_800878D0(0x4B);
            return;
        }
    }
}

void SpecterLand_Room46Boss_MissilesUpdate_8013F6F8(void) {
    Tbl t;
    SVECTOR a;
    SVECTOR b;
    s32 i;
    u16 r;
    Room46BossMissile *p;

    t = D_80141394_missileScale;
    i = 0;
    p = D_801418A0_missiles;
    for (; i < 8; i++, p++) {
        if (p->active != 0) {
            if (p->posZ >= -0x1917 || D_800EC2A0_player.posZ - 0x400 < p->posZ) {
                r = (*(u16 *)&D_800AE9D0_rand1) * 5 + 1;
                (*(u16 *)&D_800AE9D0_rand1) = r;
                r >>= 8;
                p->velY += (r & 3) + 5;
                r = (*(u16 *)&D_800AE9D0_rand1) * 5 + 1;
                (*(u16 *)&D_800AE9D0_rand1) = r;
                r >>= 8;
                p->velZ += (r & 1) + 1;
            }

            p->posX += p->velX + (D_800EC2A0_player.posX - p->posX) / 64;
            p->posY += p->velY;
            p->posZ += p->velZ;
            p->velY++;
            p->velZ += 3;

            if (p->posY >= -0xA20) {
                a.vx = p->posX;
                a.vy = -0xA40;
                a.vz = p->posZ;
                Effect_Spawn_80069918(0x102, &a);
                Sound_PlaySE_800878D0(0x4D);
                Camera_Shake_80048A20(0);
                p->active = 0;
            }

            b.vx = p->posX;
            b.vy = p->posY;
            b.vz = p->posZ + 0x20;
            Effect_SpawnFrom_8006974C(0xCC, &b, D_80141640_effectScripts, 0);
            p->cur.vx = p->posX;
            p->cur.vy = p->posY;
            p->cur.vz = p->posZ;
            SpecterLand_AddHitSphere_8013D890((int)&p->shape, (int)&D_80142260_bossBody, 0x50, 0x200);
            VectorNormalSS((SVECTOR *)&p->velX, (SVECTOR *)&p->dir);
            p->animFrame = 0;
            SpecterLand_DrawModel_8013D63C((DrawModelActor *)p, (void *)&t, 0);
        }
    }
}

// ---- The fight ------------------------------------------------------------

void SpecterLand_ScreenFlash_8013F954(u32 color) {
    u32 *p;
    u32 *ot;

    p = D_800EC410_game.prim;
    ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    ((P_TAG *)p)->len = 3;
    p[1] = color | 0x62000000;
    p[3] = 0x01000180;
    p[2] = 0;
    ((P_TAG *)p)->addr = ((P_TAG *)ot)->addr;
    ((P_TAG *)ot)->addr = (u32)p;

    p += 4;
    ((P_TAG *)p)->len = 1;
    p[1] = 0xE1000220;
    ((P_TAG *)p)->addr = ((P_TAG *)ot)->addr;
    ((P_TAG *)ot)->addr = (u32)p;

    D_800EC410_game.prim = p + 2;
}

// Room 0x46 boss (boss update hook 4): fires missile volleys and homing seekers and charges into the wall at z -0xE80; a hit on the weak point D_801422F8_weakPoint in the states after the crash (0xE, 0x10), by an attack whose word is not 0xDxx/0xFxx, costs 1 of its 5 hp.
void SpecterLand_Room46Boss_Update_8013FA2C(void) {
    SVECTOR v18;
    SVECTOR *pv;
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
    SVECTOR v70;
    SVECTOR v78;
    SVECTOR v80;
    SVECTOR v88;
    SVECTOR v90;
    SVECTOR v98;
    MATRIX mA0;
    Room46BossBody *o;
    Room46BossWeakPoint *q;
    Hit *h;
    s32 i;
    s32 t;
    s32 k;
    s32 d;

    o = &D_80142260_bossBody;
    if (o->active == 0) {
        return;
    }

    if (D_80141880_bossCtl.dormant == 0 && D_800EC2A0_player.posZ >= -0x11F7 && D_800EC2A0_player.posX >= -0x180
        && (D_80141880_bossCtl.state == 1 || D_80141880_bossCtl.state == 0xC)) {
        D_80141880_bossCtl.farTimer++;
    } else {
        D_80141890_farTimer = 0;
    }

    switch (D_80141881_bossState) {
    case 0:
        break;
    case 1:
        o->dir.vz = 0x1000;
        o->spin = 0;
        o->dir.vx = 0;
        o->dir.vy = 0;
        o->posZ = -0x1B40;

        if (D_80141880_bossCtl.farTimer >= 0x32 && D_80141880_bossCtl.attacks > 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(0xC);
            D_80141880_bossCtl.stateTimer = 0x3C;
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 1);
            o->animHold = 1;
            v18.vx = o->posX;
            v18.vy = o->posY - 0xC4;
            v18.vz = o->posZ - 0x1CC;
            Effect_SpawnRings_800702E4(&v18, D_80141708_chargeStartRing, 1, 0, &o->dir);
            Sound_PlaySE_800878D0(0xAC);
        }

        if (D_80141880_bossCtl.idleTimer != 0 && --D_80141880_bossCtl.idleTimer != 0) {
            break;
        }

        if (D_80141880_bossCtl.attacks != 0 && D_80141880_bossCtl.farTimer >= 0x19) {
            break;
        }

        if (D_80141880_bossCtl.attacks == 0 || ((RND_ROOM46BOSSUPDATE() >> 8) & 3) == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(7);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0x11);
            Sound_PlaySE_800878D0(0xB3);
        } else {
            SpecterLand_Room46Boss_SetState_8013EF00(2);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0xB);
            Sound_PlaySE_800878D0(0xB4);
        }

        D_80141880_bossCtl.idleTimer = 0x1E;
        D_80141880_bossCtl.itemDropped = 0;
        D_80141880_bossCtl.attacks++;
        break;
    case 2:
        if (o->animPlaying == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(3);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0xE);
        }
        break;
    case 3:
        if (o->animPlaying == 0) {
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0xF);
            o->animHold = 1;
            SpecterLand_Room46Boss_SetState_8013EF00(4);
            D_8014188C_stateTimer = 0x5A;
        }
        break;
    case 4:
        D_80141880_bossCtl.stateTimer--;
        o->posZ = -0x1B40;
        t = D_80141880_bossCtl.stateTimer;
        if (t % 10 == 0) {
            { u16 x = o->posX;
            v20.vx = x - 0xDC;
            v20.vy = o->posY - 0x240;
            v20.vz = o->posZ - 0x40;

            if (t & 8) {
                v20.vx = x + 0xDC;
            } }

            SpecterLand_Room46Boss_MissileFire_8013F5A8((s16 *)&v20);
            o->recoilStep = 0x20;
            o->recoil = 0x20;
        }

        if (D_8014188C_stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(5);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0x10);
        }
        break;
    case 5:
        o->posZ = -0x1B40;

        if (o->animPlaying == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(6);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0xD);
            Sound_PlaySE_800878D0(0xB4);
        }
        break;
    case 7:
        if (o->animPlaying == 0) {
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0x12);
            SpecterLand_Room46Boss_SetState_8013EF00(8);
            D_8014188C_stateTimer = 0xF0;
        }
        break;
    case 8:
        D_80141880_bossCtl.stateTimer--;
        o->posZ = -0x1B40;

        if (D_80141880_bossCtl.stateTimer == 0xE4) {
            v28.vy = -0xA00;
            v28.vx = o->posX;
            v28.vz = o->posZ + 0x320;
            // the third argument is not read: SeekerSpawn delays each seeker by its slot index (i << 5)
            ((void (*)(SVECTOR *, s32, s32))SpecterLand_Room46Boss_SeekerSpawn_8013E1D0)(&v28, 1, 0);
            ((void (*)(SVECTOR *, s32, s32))SpecterLand_Room46Boss_SeekerSpawn_8013E1D0)(&v28, 0, 0x20);
            ((void (*)(SVECTOR *, s32, s32))SpecterLand_Room46Boss_SeekerSpawn_8013E1D0)(&v28, 4, 0x40);
            ((void (*)(SVECTOR *, s32, s32))SpecterLand_Room46Boss_SeekerSpawn_8013E1D0)(&v28, 4, 0x60);
        }

        if (D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(9);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0x13);
            Sound_PlaySE_800878D0(0xB3);
        }
        break;
    case 6:
    case 9:
        if (o->animPlaying == 0) {
            SpecterLand_Room46Boss_ToIdle_8013EE74();
        }
        break;
    case 12:
        if (D_80141880_bossCtl.farTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(1);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 3);
            o->animHold = 1;
            break;
        }

        if (--D_80141880_bossCtl.stateTimer == 0) {
            v30.vx = o->posX - 0x80;
            v30.vy = o->posY - 0xA4;
            v30.vz = o->posZ - 0x200;

            for (i = 0; i < 2; i++) {
                Effect_SpawnGlow_8006EDD8(&v30, 1, 0x400, 0);
                Effect_Spawn_80069918(0x112, (SVECTOR *)&v30);
                v30.vx += 0x100;
            }

            SpecterLand_Room46Boss_SetState_8013EF00(0xD);
            o->velX = 0;
            o->velZ = 0x20;
            Camera_Shake_80048A20(1);
            D_8014188C_stateTimer = 0;
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 4);
            SpecterLand_Room46Boss_LoopSEStop_8013DF60((Unk8013E034 *)0xB1);
            SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB2);
            Sound_PlaySE_800878D0(0xAD);
        }

        v38.vx = o->posX - 0x80;
        v38.vy = o->posY - 0x40;
        v38.vz = o->posZ - 0x200;

        for (i = 0; i < 2; i++) {
            Effect_SpawnFrom_8006974C(0xC8, &v38, D_80141640_effectScripts, 0);
            Effect_SpawnFrom_8006974C(0xC9, &v38, D_80141640_effectScripts, 0);
            v38.vx += 0x100;
        }

        Camera_Shake_80048A20(0);
        break;
    case 13:
        D_80141880_bossCtl.stateTimer++;
        VectorNormalSS((SVECTOR *)&o->velX, (SVECTOR *)&o->dir);
        v58.vx = 0;
        v58.vy = 0;
        v58.vz = -0x1000;
        v40.vx = o->posX - 0x80;
        v40.vy = o->posY - 0xA4;
        v40.vz = o->posZ - 0x200;
        v48.vx = o->posX - 0x80;
        v48.vy = o->posY - 0xA4;
        v48.vz = o->posZ - 0x5E8;
        v50.vx = o->posX - 0x100;
        v50.vy = o->posY - 0x40;
        v50.vz = o->posZ - 0x5E8;
        v48.vx -= o->velX;

        for (i = 0, pv = &v40; i < 2; i++) {
            k = 0; // dead store (k is set before its read further down); needed for the byte match
            Effect_Spawn_80069918(4, (SVECTOR *)&v50);
            Effect_Spawn_80069918(5, (SVECTOR *)&v50);

            if ((D_80141880_bossCtl.stateTimer & 3) == 1) {
                Effect_SpawnRings_800702E4(pv, D_80141660_jetRing, 1, 0, &v58);
            }

            Effect_DrawStrip_8006F430(pv, 2, D_80141858_jetTexture, 0x20 - D_80141880_bossCtl.stateTimer);
            v40.vx += 0x100;
            v48.vx += 0x100;
            v50.vx += 0x200;
        }

        o->posX += o->velX;
        o->posZ += o->velZ - (5 - o->hp) * 2;
        d = (D_800EC2A0_player.posX - o->posX) / 256;
        if ((s16)d >= -3) {
            if ((s16)d > 3) {
                d = 3;
            }
        } else {
            d = -3;
        }

        { s32 w = (u16)o->velX; o->velX = d + w; }

        if (o->posZ >= -0x127F) {
            o->velZ -= 2;
        } else {
            o->velZ += 4;
        }

        if (o->posZ >= -0xE7F) {
            o->posZ = -0xE80;
            Camera_Shake_80048A20(1);
            SpecterLand_Room46Boss_SetState_8013EF00(0xE);
            D_8014188C_stateTimer = 0x28;
            v60.vx = o->posX;
            v60.vy = o->posY - 0x80;
            v60.vz = o->posZ + 0x200;
            SpecterLand_Room46Boss_DebrisBurst_8013D8E4((Pos *)&v60);
            Effect_SpawnRings_800702E4(&v60, D_801416B4_crashRing, 1, 0, &o->dir);
            { s32 i;

            for (i = 0x10; i > 0; i--) {
                Effect_SpawnFrom_8006974C(0xCD, &v60, D_80141640_effectScripts, 0);
            }
            }

            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 2);
            o->dir.vx = 0;
            o->dir.vy = 0;
            o->dir.vz = 0x1000;
            SpecterLand_Room46Boss_LoopSEStop_8013DF60((Unk8013E034 *)0xB2);
            SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB1);
            Sound_PlaySE_800878D0(0xAE);
            Sound_PlaySE_800878D0(0x4D);
        }

        D_80142730_chargeHitPoint.x = o->posX;
        D_80142730_chargeHitPoint.y = o->posY + 0x100;
        D_80142730_chargeHitPoint.z = o->posZ + 0x200;
        SpecterLand_AddHitSphere_8013D890((int)&D_80142730_chargeHitPoint, (int)o, 0x200, 0x200);
        break;
    case 14:
        if (--D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(0x10);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 3);
            o->animHold = 1;
            D_80141880_bossCtl.stateTimer = 0x1E;
        }
        break;
    case 16:
        if (--D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_LoopSEStop_8013DF60((Unk8013E034 *)0xB1);
            SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB2);
            SpecterLand_Room46Boss_SetState_8013EF00(0x11);

            if (o->posX > 0x600) {
                o->spin = 0x2D;
                SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 6);
            } else {
                o->spin = -0x2D;
                SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 5);
            }

            o->animHold = 1;
            D_8014188C_stateTimer = 0x16;
            o->speed = 0x10;
            o->savedSpin = o->spin;
            Sound_PlaySE_800878D0(0xAF);
        }
        break;
    case 17:
        if (o->animPlaying == 0) {
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, o->animIdx + 2);
        }

        if (--D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(0x12);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, o->animIdx + 2);
            o->animHold = 1;
            D_80141880_bossCtl.stateTimer = 0xF;
            SpecterLand_Room46Boss_LoopSEStop_8013DF60((Unk8013E034 *)0xB2);
            SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB1);
        }

        o->posX -= (o->dir.vx * o->speed) >> 12;
        o->posZ -= (o->dir.vz * o->speed) >> 12;

        if (o->speed < 0x40) {
            o->speed += 4;
        }

        v68.vx = o->posX + o->dir.vx / 8 + (((u16)RND_ROOM46BOSSUPDATE() >> 8) - 0x80) * 2;
        v68.vy = o->posY - 0x20;
        v68.vz = o->posZ + o->dir.vz / 8 + (((u16)RND_ROOM46BOSSUPDATE() >> 8) - 0x80) * 2;
        Effect_Spawn_80069918(6, (SVECTOR *)&v68);
        break;
    case 18:
        o->spin = 0;

        if (--D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(0x13);
            D_80141880_bossCtl.stateTimer = 0x16;
            o->speed = 0x10;

            if (o->posX < 0x600) {
                SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 5);
            } else {
                SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 6);
            }

            o->animHold = 1;
            o->spin = o->savedSpin;
            SpecterLand_Room46Boss_LoopSEStop_8013DF60((Unk8013E034 *)0xB1);
            SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB2);
        }
        break;
    case 19:
        if (--D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(0x14);
            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 4);
            o->velX = (0x600 - o->posX) / 32;
            o->velZ = -0x20;
            o->spin = 0;
        }

        o->posX += (o->dir.vx * o->speed) >> 12;
        o->posZ += (o->dir.vz * o->speed) >> 12;

        if (o->speed < 0x40) {
            o->speed += 4;
        }
        break;
    case 20:
        o->posX += o->velX;
        o->posZ += o->velZ;
        if (o->posZ < -0x15D8) {
            for (i = 0; i < 4; i++) {
                v70.vx = o->posX + (((u16)RND_ROOM46BOSSUPDATE() >> 8) - 0x80) * 4;
                v70.vy = o->posY - 0x80;
                v70.vz = o->posZ;
                Effect_Spawn_80069918(6, (SVECTOR *)&v70);
            }

            o->spin = 0x44;
            o->velZ += 3;
            Camera_Shake_80048A20(0);

            if (o->animIdx != 0) {
                Sound_PlaySE_800878D0(0xAF);
            }

            SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 0);
        } else {
            o->velZ -= 0xA;
        }

        if (o->posZ < -0x1CB0) {
            o->velZ = 0;
            o->velX = 0;
            SpecterLand_Room46Boss_SetState_8013EF00(0x15);
            o->spin = 0;
            v78.vx = o->posX;
            v78.vy = o->posY - 0x60;
            v78.vz = o->posZ;
            Effect_SpawnRings_800702E4(&v78, D_801416B4_crashRing, 1, 0, 0);
            Sound_PlaySE_800878D0(0xAF);
        }
        break;
    case 21:
        o->posX += o->velX;
        o->posZ += o->velZ;
        o->velZ++;

        if (o->posZ >= -0x1B3F) {
            D_80141880_bossCtl.stateTimer = 0x3C;
            o->posZ = -0x1B40;
            o->spin = 0;
            SpecterLand_Room46Boss_ToIdle_8013EE74();
            D_80141880_bossCtl.attacks = 0;
            SpecterLand_Room46Boss_LoopSEStop_8013DF60((Unk8013E034 *)0xB2);
            SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB1);
        }

        o->posX += (s16)o->dir.vx >> 8;
        o->posZ += (s16)o->dir.vz >> 8;
        break;
    case 24:
        o->posX += o->velX;
        o->velX = o->velX * 3 / 4;
        if (o->velX != 0) {
            Camera_Shake_80048A20(1);
        }

        if (--D_80141880_bossCtl.stateTimer == 0) {
            SpecterLand_Room46Boss_SetState_8013EF00(0x10);
            D_80141880_bossCtl.stateTimer = 0x14;
            SpecterLand_Room46Boss_LoopSEStop_8013DF60((Unk8013E034 *)0xB1);
        }
        break;
    case 25:
        if (--D_80141880_bossCtl.stateTimer == 0) {
            D_800E6A7E_zako0Status = 1;
            o->active = 0;
        }

        if (D_80141880_bossCtl.stateTimer == 0x76) {
            Effect_Explosion_8006B450(o->posX, o->posY, o->posZ);
            Sound_PlaySE_800878D0(0xB0);
        }

        if (D_80141880_bossCtl.stateTimer == 0x5A) {
            memset(&v88, 0, 8);
            v88.vx = o->posX;
            v88.vy = o->posY - 0x100;
            v88.vz = o->posZ;
            v80 = v88;
            Effect_Spawn_80069918(0x112, (SVECTOR *)&v80);
            SpecterLand_Room46Boss_FlungDriverLaunch_8013EC94(o->posX, o->posY - 0x100, o->posZ);
            Effect_GroundImpact_8006B5D0(o->posX, o->posY - 0x100, o->posZ);
            Sound_PlaySE_800878D0(0xA8);
            Sound_PlaySE_800878D0(0x6E);
        }

        if (D_80141880_bossCtl.stateTimer == 0x62) {
            Sound_PlaySE_800878D0(0x94);
            Sound_PlaySE_800878D0(0x95);
        }

        if ((u32)(D_80141880_bossCtl.stateTimer - 0x44) < 5) {
            SpecterLand_ScreenFlash_8013F954(0xE6F0FF);
            D_80141880_bossCtl.bodyGone = 1;
            D_80141880_bossCtl.flash = 0xDC;
        }

        if (D_80141880_bossCtl.stateTimer == 0x50) {
            memset(&v90, 0, 8);
            v90.vy = -0xA00;
            v90.vx = o->posX;
            v90.vz = o->posZ;
            v88 = v90;

            for (i = 0; i < 0x18; i++) {
                Effect_SpawnFrom_8006974C(0xCF, &v88, D_80141640_effectScripts, 0);
            }

            SpecterLand_Room46Boss_LoopSEStop_8013DF60((Unk8013E034 *)0xB1);
            Sound_PlaySE_800878D0(0xB0);
        }

        if (D_80141880_bossCtl.stateTimer < 0x48) {
            u8 e = D_80141880_bossCtl.flash;
            if (e != 0) {
                SpecterLand_ScreenFlash_8013F954(((e >> 2) << 16) | ((e >> 1) << 8) | e);
                D_80141880_bossCtl.flash -= 4;
            }
        }

        if (D_8014188C_stateTimer == 0x48) {
            memset(&v98, 0, 8);
            v98.vy = -0xA00;
            v98.vx = o->posX;
            v98.vz = o->posZ;
            v90 = v98;

            for (i = 0; i < 0x1E; i++) {
                Effect_SpawnFrom_8006974C(0xCF, &v90, D_80141640_effectScripts, 0);
            }

            SpecterLand_Room46Boss_DebrisBurst_8013D8E4((Pos *)&v90);
            Effect_SpawnGlow_8006EDD8(&v90, 0, 0x800, 5);
            Effect_SpawnGlow_8006EDD8(&v90, 0, 0x52C, 8);
            Effect_SpawnRings_800702E4(&v90, D_80141804_deathRings, 3, 0, 0);
            v90.vy = -0xA40;
            Effect_SpawnRings_800702E4(&v90, D_80141804_deathRings - 0x54, 1, 6, 0); // the 0x54-byte template before deathRings
            v90.vy = -0xBA4;
            Effect_SpawnRings_800702E4(&v90, D_80141804_deathRings - 0x54, 1, 0xD, 0);
            v90.vy = -0xD20;
            Effect_SpawnRings_800702E4(&v90, D_80141804_deathRings - 0x54, 1, 0x16, 0);
            Sound_PlaySE_800878D0(0x6C);
            Sound_PlaySE_800878D0(0x82);
            Collision_Remove_80072078(&o->posX);
            Collision_Remove_80072078(&D_8014231C_weakPointShape);
        }

        if ((u32)(D_80141880_bossCtl.stateTimer - 0x2F) < 0x15) {
            if ((D_80141880_bossCtl.stateTimer & 7) == 0) {
                Sound_PlaySE_800878D0(0x6C);
            }

            if ((D_80141880_bossCtl.stateTimer & 7) == 3) {
                Sound_PlaySE_800878D0(0x95);
            }
        }

        if (D_8014188C_stateTimer >= 0x1F) {
            Camera_Shake_80048A20(2);
            SpecterLand_Room46Boss_RumbleHigh_8013DE6C();
        } else {
            Camera_Shake_80048A20(0);
            SpecterLand_Room46Boss_RumbleLow_8013DE44();
        }
        break;
    }

    {
    s32 w;

    if (o->posX < 0x80) {
        w = 0x80;
    } else if (o->posX > 0xB80) {
        w = 0xB80;
    } else {
        w = o->posX;
    }

    o->posX = w;
    }

    if ((u32)(D_80141881_bossState - 0xE) < 3 || (u32)(o->hp - 1) < 3) {
        for (i = 2; i >= 0; i--) {
            v80.vx = o->posX + (((u16)RND_ROOM46BOSSUPDATE() >> 8) - 0x80) * 2;
            v80.vy = o->posY - (((RND_ROOM46BOSSUPDATE() >> 8) & 0x7F) + 0x80);
            v80.vz = o->posZ + (((u16)RND_ROOM46BOSSUPDATE() >> 8) - 0x80) * 2;

            if (i == 0 && o->hp < 3) {
                Effect_SpawnPuff_8006D5A8(&v80);
            } else {
                Effect_Spawn_80069918(7, (SVECTOR *)&v80);
            }
        }
    }

    if (D_80141880_bossCtl.state == 0x19) {
        if (D_80141880_bossCtl.bodyGone == 0) {
            SpecterLand_Room46Boss_Draw_8013EFCC(o);
        }
    } else {
        SpecterLand_Room46Boss_StepAnim_8013EF44(o);
        Matrix_Identity_8004639C(&mA0);
        RotMatrixY(o->spin, &mA0);
        ApplyMatrixSV(&mA0, &o->dir, &o->dir);
        VectorNormalSS((SVECTOR *)&o->dir, (SVECTOR *)&o->dir);
        SpecterLand_Room46Boss_Draw_8013EFCC(o);
        D_801422F8_weakPoint.posX = o->posX;
        D_801422F8_weakPoint.posY = o->posY - 0x80;
        D_801422F8_weakPoint.posZ = o->posZ - 0x200;

        if (o->weakHitCooldown != 0) {
            o->weakHitCooldown--;
        }

        if (o->bodyHitCooldown != 0) {
            o->bodyHitCooldown--;
        }
    }

    if (D_80141880_bossCtl.state != 0x19) {
        q = &D_801422F8_weakPoint;
        if ((q->contact >> 28) == 0xB && o->weakHitCooldown == 0) {
            {
            Hit *hh;
            hh = Collision_GetShape_800721D0((u16)o->contact & 0xFFF);
            v88.vx = q->posX;
            v88.vy = q->posY - 0x80;
            v88.vz = q->posZ - 0x80;

            if ((D_80141880_bossCtl.state == 0xE || D_80141880_bossCtl.state == 0x10) && (hh->unk24 & 0xFF00) != 0xD00 && (hh->unk24 & 0xFF00) != 0xF00) {
                SpecterLand_Room46Boss_DebrisBurst_8013D8E4((Pos *)&v88);
                Camera_Shake_80048A20(0);
                Effect_Spawn_80069918(0x102, (SVECTOR *)&v88);
                Effect_SpawnGlow_8006EDD8(&v88, 0, 0x300, 0);
                SpecterLand_Room46Boss_SetState_8013EF00(0x18);
                SpecterLand_Room46Boss_SetAnim_8013EF0C(o, 3);
                o->animHold = 1;
                D_80141880_bossCtl.stateTimer = 0x14;

                if (o->posX > D_800EC2C4_playerPosX) {
                    o->velX = 0x80;
                } else {
                    o->velX = -0x80;
                }

                Sound_PlaySE_800878D0(0x4D);
                Sound_PlaySE_800878D0(0x82);

                if (--o->hp == 0) {
                    SpecterLand_Room46Boss_SeekersClear_8013E1AC();
                    SpecterLand_Room46Boss_SetState_8013EF00(0x19);
                    D_8014188C_stateTimer = 0x82;
                    Player_SetMode_8007B3D4(0xE);
                }
            } else {
                Effect_Spawn_80069918(0x117, (SVECTOR *)&v88);
                Camera_Shake_80048A20(0);
                Sound_PlaySE_800878D0(0x60);
            }
            }

            SpecterLand_Room46Boss_RumbleHit_8013DE1C();
            o->weakHitCooldown = 0x10;
        }

        if (D_80141880_bossCtl.state != 0x19 && (o->contact >> 28) == 0xB && (*(u32 *)&o->recoil & 0xFFFF0000) == 0
            && D_80141880_bossCtl.state != 0xE && D_80141880_bossCtl.state != 0x18) {
            h = Collision_GetShape_800721D0((u16)o->contact & 0xFFF);
            k = Collision_GetType_80072214((u16)o->contact & 0xFFF);
            v90.vy = -0xA00;
            v90.vx = o->posX;
            v90.vz = o->posZ;
            Effect_SpawnRings_800702E4(&v90, D_8014175C_hitRing, 1, 0, 0);

            if ((h->unk24 & 0xFF00) != 0xD00 && (h->unk24 & 0xFF00) != 0xE00 && (h->unk24 & 0xFF00) != 0xF00 && k != 2) {
                v98.vy = 0;
                v98.vx = D_800EC2A0_player.posX - o->posX;
                v98.vz = D_800EC2A0_player.posZ - o->posZ;
                VectorNormalSS((SVECTOR *)&v98, (SVECTOR *)&v98);
                D_80141880_bossCtl.pushTime = 0x14;
                D_80141880_bossCtl.pushX = v98.vx / 32;
                D_80141880_bossCtl.pushY = 0;
                D_80141880_bossCtl.pushZ = v98.vz / 32;
                Effect_Spawn_80069918(0x112, (SVECTOR *)D_800B4E48_playerBodyPoint);
            }

            Camera_Shake_80048A20(0);
            Sound_PlaySE_800878D0(0x82);
            Sound_PlaySE_800878D0(0x4B);
            SpecterLand_Room46Boss_RumbleHit_8013DE1C();
            o->bodyHitCooldown = 0x10;
        }
    }

    SpecterLand_Room46Boss_DebrisUpdate_8013DA4C();
    SpecterLand_Room46Boss_FlungDriverUpdate_8013ECD4();

    if (D_80141881_bossState != 0x19) {
        SpecterLand_Room46Boss_MissilesUpdate_8013F6F8();
        SpecterLand_Room46Boss_SeekersUpdate_8013E2BC();
        SpecterLand_Room46Boss_PushSpike_8013F0E0();
    }
}
