// raining_lake.c: Raining Lake's room code: its enemies and mechanisms, 0x8013D000-0x8013F1B4,
// ZakoAI_Type0B_EmitBehind_8013D000 .. RainingLake_SpikeAccelEffect_8013F0C0 in address order (28 functions). One
// of the developers' original files, recovered from the link layout: it opens the module, at its load address; it
// runs to the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts
// 16-aligned here, so only 10 of its function starts could begin an object unseen (16-aligned, no padding before
// them); none of them shows anything either way, so it is one file as far as the layout shows. The file name is
// ours: no string in the module names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0
// -mhard-float with gas, pinned for each of its functions (tools/compiler_assignments.json).
#include "ctx.h"
#include "zako.h"
#include "game.h"
#include "roomobj.h"
#include "player.h"
#include "inline_n.h"

typedef struct AnimRange {
    u16 start;
    u16 end;
} AnimRange;

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct Entry {
    s32 unk_00[5];
    s32 boneMats;                       // 0x14 MATRIX * (Zako.boneMats offset)
    s32 unk_18[22];
} Entry;

typedef struct {
    s16 x;                              // 0x00 position (ZakoType28Shot.x)
    s16 y;                              // 0x02 (ZakoType28Shot.y)
    s16 z;                              // 0x04 (ZakoType28Shot.z)
    s16 vx;                             // 0x06 velocity (ZakoType28Shot.vx)
    s16 vy;                             // 0x08 (ZakoType28Shot.vy)
    s16 vz;                             // 0x0A (ZakoType28Shot.vz)
    s16 timer;                          // 0x0C frames alive; 0 = free (ZakoType28Shot.timer); 0x0C ZakoType28Shot.timer; 0 = free
    s16 owner;                          // 0x0E slot of the firing zako (ZakoType28Shot.owner)
    u8 pad10[0x4];
} Shot;

typedef struct Unk8013D9CC {
    short x;                            // ZakoType28Shot.x
    short y;                            // ZakoType28Shot.y
    short z;                            // ZakoType28Shot.z
} Unk8013D9CC;

typedef struct Unk8013DA0C {
    u16 x;                              // ZakoType28Shot.x
    u16 y;                              // ZakoType28Shot.y
    u16 z;                              // ZakoType28Shot.z
} Unk8013DA0C;

typedef struct ShotTarget {
    u8 pad0[0x24];
    s32 posX;                           // 0x24 position (Zako.posX offset)
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 pad30[0x30];
    SVECTOR dir;                        // 0x60 facing (Zako.dir offset), the shot's normalised velocity
} ShotTarget;

typedef struct Type28CheckSpikeHitEntry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Type28CheckSpikeHitEntry;

typedef struct SubA {
    u8 pad0[4];
    u16 anim1Start;                     // animTable[1].start
} SubA;

typedef struct Sub88 {
    char pad0[4];
    u16 anim1Start;                     // animTable[1].start
} Sub88;

typedef struct AnimEntry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} AnimEntry;

typedef struct {
    s16 x;                              // 0x00 current position (DripsUpdate Puff.x)
    s16 y;                              // 0x02 (Puff.y)
    s16 z;                              // 0x04 (Puff.z)
    s16 gy;                             // 0x06 ground height under the source; the drip lands there (Puff.gy)
    s16 sx;                             // 0x08 start position (Puff.sx)
    s16 sy;                             // 0x0A (Puff.sy)
    s16 sz;                             // 0x0C (Puff.sz)
    s8  active;                         // 0x0E 0 = waiting for timer (Puff.active)
    s8  unkF;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 timer;                          // 0x18 frames until the next drip (Puff.timer)
    s16 reload;                         // 0x1A timer reload (Puff.reload)
    s16 unk1C;
    s16 unk1E;
} Dst;

typedef struct {
    s16 unk0;
    s16 x;                              // 0x02 drip source position (same 0x10-byte record as Primitive Ocean's EfEntry and Urban City's SndEntry)
    s16 y;                              // 0x04
    s16 z;                              // 0x06
    s16 unk8;
    s16 reload;                         // 0x0A wait in frames before the next drip; DripsUpdate counts it down only while no drip is falling or splashing, so it runs from the end of one drip to the start of the next
    s16 unkC;
    s16 unkE;
} Src;

typedef struct {
    u16 magic;
    u8 ver;
    u8 pad3;
    u8 count;
    u8 pad5;
    u8 pad6;
    u8 pad7;
    Src items[1];
} Hdr;

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4;

typedef struct {
    s16 x, y, z;
    s16 gy;
    s16 sx, sy, sz;
    u8 active;
    u8 tick;
    s16 u10;
    s16 size;
    s16 u14;
    u8 phase;
    u8 pad17;
    s16 timer;
    s16 reload;
    u8 u, v;
    u8 pad1E, pad1F;
} Puff;

typedef struct {
    s32 otz;
    s32 sxy;
} Scr;

typedef struct {
    Tag tag;
    u32 code;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} RainUpdatePolyFT4;

typedef struct {
    Tag tag;
    u32 mode;
    u32 rgb0;
    u32 xy0;
    u32 rgb1;
    u32 xy1;
} LineG2M;

typedef struct {
    u8 pad0[8];
    s32 sx;
    s32 sy;
    s32 otz;
    u32 sxy;
    u32 sxy2;
    u16 seed0;
    u16 seed1;
    SVECTOR pos;
    SVECTOR cam;
} Scratch;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s8 flag;
    u8 speed;
} Drop;

typedef union { u16 u; s16 s; } H16;

typedef struct {
    H16 x;                              // x step added to every drop each frame (read, then reset to -3)
    H16 z;                              // z step added to every drop each frame (read, then reset to -3)
} Wind;

extern u16 D_800AE9D0_rand1;
extern u8 D_8013F1C0_type0BRingEffect[];
extern ZakoGen D_800E7860_zakoGen;
extern s32 D_800EC2C8_playerPosY;
extern Game D_800EC410_game;
extern u8 D_8013F340_type28ShotModel[];
extern char D_800E7DC0_projVerts[];
extern Shot D_8013F2A0_type28Shots[];
extern Zako D_800E6A20_zako[];
extern Player D_800EC2A0_player;
extern u8 D_8013F7B0_dripCount[1];
extern Dst D_8013F3B0_dripSources[];
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern Wind D_8013FEE8_rainWind;
extern unsigned short D_800AE9D2_rand2;
extern Drop D_8013F7B8_rainDrops[];
extern u8 D_800E69C8_camRadarView;
extern s32 D_800EC310_playerStateFlags;
extern unsigned char D_8013F248_spikeAccelEffect[];

extern void Effect_SpawnRings_800702E4(SVECTOR *, u8 *, s32, s32, s32);
extern s32 rsin(s16 arg0);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern s32 abs(s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s16, s16, s16, s32, s32);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_FollowPath_800585F0(Zako *, s16, s16, s16);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void Zako_SetTypeModel_80052058(u8 *a, s32 b);
extern void Zako_GetAnimTable_800520C8(u8 *a, s32 b);
extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void ScaleMatrix(s32, void *);
extern void Model_PoseBones_800157A0(void *, s32);
extern void Model_ProjectVerts_80016A80(void *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, void *);
extern void Zako_AddFrameHook_800575A8(void *arg0);
extern s16 rcos(s16);
extern s16 Ground_GetHeight_80043420(s32, s32, s32);
extern void Effect_Spawn_80069918(int, void *);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Zako_SpawnEffect_80057524(int, int, int, int, int);
extern void Zako_SpawnHitEffect_800573C0(Zako *, int, int, int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Shadow_Draw_8001F624(s32 *, s16, s16, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s16, s32, s16, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern u16 Room_AreaAt_80079858(s32, s32, s32);
extern void Effect_SpawnFrom_8006974C(int, SVECTOR *, void *, int);

static inline void setquad(PolyFT4 *p, s16 x, s16 y, s16 w, s16 h) {
    p->xy0 = (y << 16) | (x & 0xFFFF);
    p->xy1 = (y << 16) | ((x + w) & 0xFFFF);
    p->xy2 = ((y + h) << 16) | (x & 0xFFFF);
    p->xy3 = ((y + h) << 16) | ((x + w) & 0xFFFF);
}

void ZakoAI_Type28_UpdateShots_8013DA94(void);

// ---- Zako type 0x0B -------------------------------------------------------

void ZakoAI_Type0B_EmitBehind_8013D000(Zako *z) {
    SVECTOR pos;
    u16 temp;

    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;

    if (((temp >> 8) & 0x3F) == 0) {
        pos.vx = z->posX - ((z->dir.vx * 25) >> 9);
        pos.vy = z->posY;
        pos.vz = z->posZ - ((z->dir.vz * 25) >> 9);
        Effect_SpawnRings_800702E4(&pos, D_8013F1C0_type0BRingEffect, 1, 0, 0);
    }
}

s16 ZakoAI_Type0B_AnimSineSpeed_8013D0B0(Zako *z, s16 hi, s16 lo) {
    AnimRange *range;
    s32 span;
    s32 t;

    range = (AnimRange *) (z->anim * 4 + (s32) z->animTable);
    span = range->end - range->start;
    t = (((z->animFrame - range->start) % span) << 12) / span;
    return (s16) (((rsin((s16) ((t + 0xC00) % 0x1000)) * (hi - lo)) >> 13) + ((hi + lo) / 2));
}

s32 ZakoAI_Type0B_IsSpikeOnRidePoint_8013D1C4(void)
{
    s32 distance;
    s32 result;

    distance = abs(D_800E7860_zakoGen.rideY - D_800EC2C8_playerPosY);
    result = 0;

    if (distance < 50) {
        result = Player_WithinXZ_80057114(D_800E7860_zakoGen.rideX, D_800E7860_zakoGen.rideZ, 200) != 0;
    }

    return result;
}

s32 ZakoAI_Type0B_IsSpikeOffRidePoint_8013D224(void) {
    s32 result;

    if ((abs(D_800E7860_zakoGen.rideY - D_800EC2C8_playerPosY) >= 0x33) ||
        (result = 0, Player_WithinXZ_80057114(D_800E7860_zakoGen.rideX, D_800E7860_zakoGen.rideZ, 0xFA) == 0)) {
        result = 1;
    }

    return result;
}

void ZakoAI_Type0B_ReactToRider_8013D294(Zako *e) {
    if (e->flags.w & 1) {
        if (ZakoAI_Type0B_IsSpikeOffRidePoint_8013D224() != 0) {
            if (e->anim != 1) {
                e->anim = 1;
                e->animFrame = ((AnimRange *)e->animTable)[1].start;
            }

            e->flags.w = e->flags.w & ~1;
        }
    } else if (((s32 (*)(Zako *))ZakoAI_Type0B_IsSpikeOnRidePoint_8013D1C4)(e) != 0) {
        if (e->anim != 1) {
            e->anim = 1;
            e->animFrame = ((AnimRange *)e->animTable)[1].start;
        }

        e->flags.w = e->flags.w | 1;
    }

    if (e->anim == 1) {
        if (e->animFrame == ((AnimRange *)e->animTable)[e->anim].start + 0xF) {
            Obj_PlaySE_80055424(e, 0xAD);
        } else if (e->animFrame == ((AnimRange *)e->animTable)[e->anim].end) {
            e->anim = 0;
            e->animFrame = ((AnimRange *)e->animTable)[0].start;
        }
    }
}

void ZakoAI_Type0B_SetRidePoint_8013D3B8(Zako *z) {
    D_800E7860_zakoGen.rideY = z->rootTrans[1] - 0xB4;
    D_800E7860_zakoGen.rideX = z->posX + (-(z->dir.vx * 150) >> 12);
    D_800E7860_zakoGen.rideZ = z->posZ + (-(z->dir.vz * 150) >> 12);
}

void ZakoAI_Type0B_AddFrontHitSphere_8013D430(Zako *obj) {
    u8 temp;

    temp = obj->unk8F;
    if (temp != 0) {
        obj->unk8F = temp - 1;
        return;
    }

    if (Zako_PopHitResult_8005830C(obj, 0) == 6) {
        obj->unk8F = 0xA;
        return;
    }

    obj->hit[0] = Zako_AddHitSphere_8005815C(obj, 0xC8,
                               obj->posX + ((obj->dir.vx * 175) >> 11),
                               obj->posY - 0xFA,
                               obj->posZ + ((obj->dir.vz * 175) >> 11),
                               0, 0x101);
}

// Type 0x0B in Raining Lake follows its patrol path at a speed that swings between 8 and 20 with the animation. It carries its room object (sizeX/Z 0xFA), and it reacts (anim 1, SE 0xAD) when Spike steps onto or off the point 150 units behind its centre.
void ZakoAI_Type0B_Update_8013D518(Zako *z) {
    if (!((z->flags.w >> 3) & 1)) {
        z->collFlags = -0x4000;
        z->pathIdx = 0;
        z->radius = 0;
        z->attack = 0;
        z->flags.w &= ~0x1000;
        z->flags.w &= ~1;

        if (z->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(z, 0);
            Zako_FacePathPoint_8005868C(z, 1);
        }

        z->flags.w |= 0x40;
        D_800EC410_game.roomObjs[z->roomObj].sizeX = 0xFA;
        D_800EC410_game.roomObjs[z->roomObj].sizeZ = 0xFA;
        z->anim = 0;
        z->animFrame = *z->animTable;
        z->flags.w |= 8;
    }

    ZakoAI_Type0B_SetRidePoint_8013D3B8(z);
    ZakoAI_Type0B_EmitBehind_8013D000(z);
    Zako_FollowPath_800585F0(z, ZakoAI_Type0B_AnimSineSpeed_8013D0B0(z, 0x14, 8), 0, 0);
    Obj_ApplyVelocity_80055510(z);
    ZakoAI_Type0B_ReactToRider_8013D294(z);
    ZakoAI_Type0B_AddFrontHitSphere_8013D430(z);
}

// ---- Zako type 0x28 -------------------------------------------------------

void ZakoAI_Type28_LoadShotModel_8013D660(s32 src, u8 *model, s32 modelId) {
    Zako_SetTypeModel_80052058(model, modelId);
    Zako_GetAnimTable_800520C8(model, modelId);
    *(s16 *)(model + 0x5C) = 0;
    *(s16 *)(model + 0x66) = 3;
    *(Unk8 *)(model + 0x60) = *(Unk8 *)(src + 0x60);
    *(s32 *)(model + 0x24) = *(s32 *)(src + 0x24);
    *(s32 *)(model + 0x28) = *(s32 *)(src + 0x28);
    *(s32 *)(model + 0x2C) = *(s32 *)(src + 0x2C);
}

void ZakoAI_Type28_DrawShot_8013D700(s32 idx, s32 scale) {
    s32 scaleVec[3];
    Entry *e;

    e = &((Entry *)&D_8013F340_type28ShotModel)[idx];
    if (Obj_IsOffscreen_80051430((char *)e + 0x24, 0, 0) == 0) {
        scaleVec[2] = scale << 8;
        scaleVec[1] = scale << 8;
        scaleVec[0] = scale << 8;
        Matrix_FromDir_8001486C((char *)e + 0x60, e->boneMats);
        ScaleMatrix(e->boneMats, scaleVec);
        Model_PoseBones_800157A0(e, 3);
        Model_ProjectVerts_80016A80(e);
        Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, e);
    }
}

void ZakoAI_Type28_InitShots_8013D7C8(s32 owner) {
    s32 i;

    ZakoAI_Type28_LoadShotModel_8013D660(owner, D_8013F340_type28ShotModel, 0x83);

    for (i = 7; i >= 0; i--) {
        D_8013F2A0_type28Shots[i].timer = 0;
    }

    Zako_AddFrameHook_800575A8(&ZakoAI_Type28_UpdateShots_8013DA94);
}

s32 ZakoAI_Type28_FindFreeShot_8013D81C(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_8013F2A0_type28Shots[i].timer == 0) {
            return i;
        }
    }

    return -1;
}

void ZakoAI_Type28_FireShot_8013D858(Zako *z, s32 height, s16 dist) {
    s32 idx;
    Shot *p;
    s16 sn;
    s16 cs;

    idx = ((s32 (*)(Zako *))ZakoAI_Type28_FindFreeShot_8013D81C)(z);
    if (idx != -1) {
        p = &D_8013F2A0_type28Shots[idx];
        sn = rcos(z->heading);
        cs = rsin(z->heading);
        p->x = z->posX + ((sn * dist) >> 12);
        p->y = z->posY - height;
        p->z = z->posZ + ((cs * dist) >> 12);
        p->vx = sn / 48;
        p->vz = cs / 48;
        p->vy = -0x28;
        p->timer = p->timer + 1;
        p->owner = z->slot;
    }
}

s32 ZakoAI_Type28_ShotHitGround_8013D990(SVECTOR *shot) {
    return ((s32 (*)(s32, s32, s32))Ground_GetHeight_80043420)(shot->vx, shot->vy, shot->vz) < shot->vy;
}

void ZakoAI_Type28_ShotTrail_8013D9CC(Unk8013D9CC *shot) {
    short pos[3];

    pos[0] = shot->x;
    pos[1] = shot->y;
    pos[2] = shot->z;
    Effect_Spawn_80069918(4, pos);
}

void ZakoAI_Type28_ShotBurst_8013DA0C(Unk8013DA0C *shot) {
    u16 pos[4];
    s32 i;

    pos[0] = shot->x;
    pos[1] = shot->y;
    i = 0;
    pos[2] = shot->z;
    do {
        Effect_Spawn_80069918(0xA, pos);

        if (i & 1) {
            Effect_Spawn_80069918(0x16, pos);
        }

        i += 1;
    } while (i < 0x10);

    Effect_Spawn_80069918(5, pos);
    Effect_Spawn_80069918(0x108, pos);
}

void ZakoAI_Type28_UpdateShots_8013DA94(void) {
    Shot *p;
    Zako *owner;
    s32 i;
    ShotTarget *g = ((ShotTarget *)&D_8013F340_type28ShotModel);

    for (i = 7; i >= 0; i--) {
        p = &D_8013F2A0_type28Shots[i];
        if (p->timer != 0) {
            p->timer++;
            p->vy += 4;
            owner = &D_800E6A20_zako[p->owner];
            ZakoAI_Type28_ShotTrail_8013D9CC((Unk8013D9CC *)p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;

            if (Zako_PopHitResult_8005830C(owner, 0) == 6) {
                p->timer = 0;
                ZakoAI_Type28_ShotBurst_8013DA0C((Unk8013DA0C *)p);
                Obj_PlaySE_80055424(owner, 0x6B);
                continue;
            }

            if (ZakoAI_Type28_ShotHitGround_8013D990((SVECTOR *)p) != 0 || owner->posY + 0x600 < p->y) {
                p->timer = 0;
                ZakoAI_Type28_ShotBurst_8013DA0C((Unk8013DA0C *)p);
                continue;
            }

            g->posX = p->x;
            g->posY = p->y;
            g->posZ = p->z;
            g->dir.vx = p->vx;
            g->dir.vy = p->vy;
            g->dir.vz = p->vz;
            VectorNormalSS(&g->dir, &g->dir);
            ZakoAI_Type28_DrawShot_8013D700(0, 3);
            owner->hit[0] = Zako_AddHitSphere_8005815C(owner, 0x1E, p->x, p->y, p->z, 1, 0x203);
        }
    }
}

void ZakoAI_Type28_SpawnEffect_8013DC70(int z) {
    Zako_SpawnEffect_80057524(z, 0x106, 0, 0, 0);
}

void ZakoAI_Type28_CheckSpikeHit_8013DC9C(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB) {
        if (((z->flags.w >> 1) & 1) == 0) {
            z->prevAnim = z->anim;
            z->anim = z->hitAnim;
            z->animFrame = ((Type28CheckSpikeHitEntry *)z->animTable)[z->anim].start;
            Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
            Zako_TakeHit_80052600(z);
            Zako_PlayHitEffect_80052884(z);
        }
    }
}

void ZakoAI_Type28_StartEmerge_8013DD2C(Zako *z) {
    u16 frame;

    z->state = 3;
    z->anim = 1;
    frame = ((SubA *)z->animTable)->anim1Start;
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
    z->animFrame = frame;
    ZakoAI_Type28_SpawnEffect_8013DC70((int)z);
    Obj_TurnToward_8005687C(z, (s16)(D_800EC2A0_player.posX - z->posX), (s16)(D_800EC2A0_player.posZ - z->posZ), 0, 0x1000);
}

void ZakoAI_Type28_Fire_8013DDBC(Zako *z) {
    u8 temp;

    temp = z->unk8F + 1;
    z->unk8F = temp;

    if (temp < 2) {
        ZakoAI_Type28_FireShot_8013D858(z, 0x46, 0xA0);
        Obj_PlaySE_80055424(z, 0x4B);
    } else {
        Obj_PlaySE_80055424(z, 0x48);
    }
}

void ZakoAI_Type28_InitStats_8013DE20(Zako *z) {
    s16 temp;

    temp = (s16) z->homeX;
    z->radius = 0xC8;
    z->turnSpeed = 0x5B;
    z->collFlags = -0x7EFD;
    z->hitAnim = 5;
    z->weight = 8;
    z->size = 0xE;
    z->drops = 1;
    z->anim = 1;
    z->shadowSize = 0;
    z->attack = 0;
    z->flags.w &= ~0x1000;
    z->animFrame = ((Sub88 *)z->animTable)->anim1Start;
    Obj_Countdown_800558AC(z, (s16) (temp % 60) + 0x3C);
    Zako_DisableCollision_80051E54(z);
}

s32 ZakoAI_Type28_CheckShotHit_8013DEF8(Zako *z) {
    u32 hitType;

    Zako_TurnToPlayer_8005698C(z);
    hitType = z->contact >> 0x1C;
    if (hitType == 6) {
        z->state = (s8) hitType;
        z->anim = 0;
        z->animFrame = *z->animTable;
        ZakoAI_Type28_SpawnEffect_8013DC70((int)z);
        return 1;
    }

    return 0;
}

// Type 0x28 hides (size 0, shadow only) until its countdown ends and Spike comes within 0x5DC of home. It then emerges facing him and calls Fire three times (anim 3 frame start + 0x14): the first launches one lobbed shot with SE 0x4B, the other two only play SE 0x48. It hides again after the third call, or at once on contact kind 6 (ZakoAI_Type28_CheckShotHit).
void ZakoAI_Type28_Update_8013DF54(Zako *z) {
    s32 anim;
    s32 state;

    if (!((z->flags.w >> 3) & 1)) {
        ((void (*)(void))ZakoAI_Type28_InitStats_8013DE20)();
        z->shadowSize = 0x64;
        z->size = 0;
        z->countdown = 0;
        z->flags.w = z->flags.w & ~1;
        ZakoAI_Type28_InitShots_8013D7C8((s32)z);
        z->flags.w = z->flags.w | 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    state = z->state;
    switch (state) {
    case 1:
        z->size = 0;
        Shadow_Draw_8001F624(&z->posX, Zako_GetGroundY_80056C78(z, 0, 0, 0), z->shadowSize, z->groundTilt);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, 0x5DC) == 0) {
                ZakoAI_Type28_StartEmerge_8013DD2C(z);
                z->size = 0xE;
                Zako_EnableCollision_80051DEC(z);
            }
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(z);
        anim = z->anim;
        if (z->animFrame >= ((AnimEntry *)z->animTable)[anim].end) {
            if (anim == 1) {
                z->anim = 4;
                z->animFrame = ((AnimEntry *)z->animTable)[4].start;
            } else {
                z->state = 4;
                z->anim = state;
                z->animFrame = ((AnimEntry *)z->animTable)[state].start;
                z->unk8F = 0;
            }
        }
        break;
    case 4:
        if (ZakoAI_Type28_CheckShotHit_8013DEF8(z) == 0) {
            if (z->animFrame == ((AnimEntry *)z->animTable)[z->anim].start + 0x14) {
                ZakoAI_Type28_Fire_8013DDBC(z);
            }

            if (z->unk8F >= 3) {
                z->state = 6;
                z->anim = 0;
                z->animFrame = ((AnimEntry *)z->animTable)[0].start;
                ZakoAI_Type28_SpawnEffect_8013DC70((int)z);
            }
        }
        break;
    case 6:
        Zako_DisableCollision_80051E54(z);

        if (z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            z->state = 1;
            z->anim = 1;
            z->animFrame = ((AnimEntry *)z->animTable)[1].start;
            ZakoAI_Type28_SpawnEffect_8013DC70((int)z);
            Obj_Countdown_800558AC(z, 0x3C);
        }
        break;
    }

    ZakoAI_Type28_CheckSpikeHit_8013DC9C(z);
}

// ---- Mechanisms -----------------------------------------------------------

// The list comes through Game.effData (0x8254). Here it holds a ".EF" list of up to 32 drip sources.
s32 Mechanism_DripsInit_8013E1E0(void) {
    Hdr *hdr;
    Src *items;
    s32 i;
    s16 r;
    s16 t;

    hdr = D_800EC410_game.effData;
    D_8013F7B0_dripCount[0] = 0;
    items = hdr->items;

    if (hdr->magic != 0x452E) {
        return 1;
    }

    if (hdr->ver != 0x46) {
        return 1;
    }

    D_8013F7B0_dripCount[0] = hdr->count;
    if (D_8013F7B0_dripCount[0] > 0x20) {
        D_8013F7B0_dripCount[0] = 0x20;
    }

    for (i = 0; i < D_8013F7B0_dripCount[0]; i++) {
        D_8013F3B0_dripSources[i].active = 0;
        t = items[i].x;
        D_8013F3B0_dripSources[i].x = t;
        D_8013F3B0_dripSources[i].sx = t;
        t = items[i].y;
        D_8013F3B0_dripSources[i].y = t;
        D_8013F3B0_dripSources[i].sy = t;
        t = items[i].z;
        D_8013F3B0_dripSources[i].z = t;
        D_8013F3B0_dripSources[i].sz = t;
        r = Ground_GetHeight_80043420(items[i].x, items[i].y + 0x200, items[i].z);
        D_8013F3B0_dripSources[i].gy = r;

        if (r < items[i].y) {
            D_8013F3B0_dripSources[i].gy = Ground_GetHeight_80043420(items[i].x, items[i].y + 0x1000, items[i].z);
        }

        D_8013F3B0_dripSources[i].timer = 1;
        D_8013F3B0_dripSources[i].reload = items[i].reload;
    }

    return 0;
}

s32 Mechanism_DripsUpdate_8013E33C(void) {
    Scr *scr;
    Puff *e;
    PolyFT4 *p;
    Tag *ot;
    s32 i;
    u16 sx;
    s16 sy;
    s16 w, h;
    s16 x0;
    s16 y0;
    s32 xy;

    scr = (Scr *)0x1F800000;

    if ((*(u8 *)&D_8013F7B0_dripCount) == 0) {
        return 0;
    }

    e = ((Puff *)&D_8013F3B0_dripSources);
    for (i = 0; i < (*(u8 *)&D_8013F7B0_dripCount); i++, e++) {
        if (e->active == 0) {
            if (--e->timer == 0) {
                e->tick = 0;
                e->active = 1;
                e->timer = e->reload;
                e->x = e->sx;
                e->u14 = 0;
                e->u10 = 0;
                e->size = 0;
                e->y = e->sy;
                e->z = e->sz;
                e->phase = 0;
                *(u32 *)&((Puff *)&D_8013F3B0_dripSources)[i].u = 0x170F60C0;
            }
        }
    }

    e = ((Puff *)&D_8013F3B0_dripSources);
    for (i = 0; i < (*(u8 *)&D_8013F7B0_dripCount); i++, e++) {
        if (e->active != 0) {
            switch (e->phase) {
            case 0:
                if (e->tick == 10) {
                    e->u += 0x10;
                }

                if (e->tick == 0x22) {
                    e->u += 0x10;
                }

                if (e->tick >= 0x22) {
                    e->size += 0xF;
                    if (e->size > 0x60) {
                        e->size = 0x60;
                    }

                    e->y += e->size;
                    if (e->gy < e->y) {
                        e->y = e->gy;
                        e->tick = 0;
                        *(u32 *)&e->u = 0x070F20B0;
                        e->phase++;
                    }
                }
                break;
            case 1:
                e->v += 8;

                if (e->tick >= 3) {
                    e->active = 0;
                }
                break;
            }

            e->tick++;
        }
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    e = ((Puff *)&D_8013F3B0_dripSources);
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    p = (PolyFT4 *)D_800EC410_game.prim;

    for (i = 0; i < (*(u8 *)&D_8013F7B0_dripCount); i++, e++) {
        if (e->active == 0) {
            continue;
        }

        gte_ldv0(e);
        gte_rtps();
        gte_stsxy(&scr->sxy);
        gte_stszotz(&scr->otz);

        if ((u32)(scr->otz - 1) >= 0x7FF) {
            continue;
        }

        sx = scr->sxy;
        sy = scr->sxy >> 16;

        if ((u16)(sx + 0x20) >= 0x1C1) {
            continue;
        }

        if (sy < -0x20) {
            continue;
        }

        if (sy > 0x120) {
            continue;
        }

        w = 0xCD0 / scr->otz;
        h = 0xC2C / scr->otz;
        x0 = sx - w / 2;
        y0 = sy - h / 2;

        switch (e->phase) {
        case 0:
            p->tag.len = 9;
            p->c0 = 0x2E5A3728;
            setquad(p, x0, y0, w, h);
            p->uv0 = ((e->v << 8) | e->u) | 0x7CAC0000;
            p->uv1 = ((e->v << 8) | (e->u + 0xF)) | 0x3C0000;
            p->uv2 = e->u | ((e->v + 0x17) << 8);
            p->uv3 = ((e->v + 0x17) << 8) | (e->u + 0xF);
            p->tag.addr = ot[scr->otz].addr;
            ot[scr->otz].addr = (u32)p;
            p++;
            break;
        case 1:
            p->tag.len = 9;
            p->c0 = 0x2E6E4B3C;
            setquad(p, x0, y0, w, h);
            p->uv0 = ((e->v << 8) | e->u) | 0x7CAC0000;
            p->uv1 = ((e->v << 8) | (e->u + 0xF)) | 0x3C0000;
            p->uv2 = e->u | ((e->v + 7) << 8);
            p->uv3 = ((e->v + 7) << 8) | (e->u + 0xF);
            p->tag.addr = ot[scr->otz].addr;
            ot[scr->otz].addr = (u32)p;
            p++;
            break;
        }
    }

    D_800EC414_gamePrim = (u8 *)p;
    return 0;
}

// Raining Lake's rain. It is the table's third entry with no init: Mechanisms_StartRoom stops at the null init, but Mechanisms_UpdateRoom keeps going while the update is non-null, and it calls update(0) because grp is 0.
s32 Mechanism_RainUpdate_8013E950(void) {
    Scratch *sp = (Scratch *)0x1F800000;
    RainUpdatePolyFT4 *p;
    Tag *ot;
    Drop *d;
    s32 i;
    s32 wx;
    s32 wz;
    s16 lim;
    s32 k;
    s32 w;
    s32 h;
    s32 f;
    s32 tx;
    s32 ty;
    u16 r0;
    u16 r1;

    sp->cam = D_800EC410_game.cameraEye;
    sp->pos.vx = D_800EC410_game.cameraAt.vx - sp->cam.vx;
    sp->pos.vy = D_800EC410_game.cameraAt.vy - sp->cam.vy;
    sp->pos.vz = D_800EC410_game.cameraAt.vz - sp->cam.vz;
    wx = D_8013FEE8_rainWind.x.u;
    wz = D_8013FEE8_rainWind.z.u;
    VectorNormalSS(&sp->pos, &sp->pos);
    sp->cam.vx += sp->pos.vx >> 2;
    sp->cam.vy += sp->pos.vy >> 2;
    sp->cam.vz += sp->pos.vz >> 2;
    k = Room_AreaAt_80079858(sp->cam.vx, sp->cam.vy + 0x1F4, sp->cam.vz) >> 12;
    if ((D_800E69C8_camRadarView == 1 && k != 0) || (D_800EC310_playerStateFlags & 0xF0) == 0xC0 || ((D_800EC310_playerStateFlags & 0xF0) == 0x40 && k != 0)) {
        lim = -0x80D;
    } else {
        lim = -0xA0D;
    }

    D_8013FEE8_rainWind.z.s = -3;
    D_8013FEE8_rainWind.x.s = -3;
    sp->seed0 = D_800AE9D0_rand1;
    sp->seed1 = D_800AE9D2_rand2;
    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    i = 0xE5;
    p = (RainUpdatePolyFT4 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    d = D_8013F7B8_rainDrops;
    for (; i >= 0; i--, d++) {
        if (d->flag == 0) {
            d->flag = 1;
            r0 = sp->seed0 * 5 + 1;
            r1 = sp->seed1 * 5 + 1;
            sp->seed0 = r0;
            sp->seed1 = r1;
            d->x = (((r0 >> 8) - 0x80) << 4) + (((r1 >> 8) - 0x80) << 2);
            r0 = sp->seed0 * 5 + 1;
            r1 = sp->seed1 * 5 + 1;
            sp->seed0 = r0;
            sp->seed1 = r1;
            d->z = (((r0 >> 8) - 0x80) << 4) + (((r1 >> 8) - 0x80) << 2);
            d->y = -0x258;
            r0 = sp->seed0 * 5 + 1;
            sp->seed0 = r0;
            d->speed = ((r0 >> 8) & 0x3F) + 0x80;
        }

        if (d->flag == 1) {
            d->x += wx;
            d->y += d->speed;
            d->z += wz;

            if (lim < sp->cam.vy + d->y) {
                if ((u16)(d->x + 0x3FF) < 0x7FF && d->z >= -0x3FF && d->z < 0x400) {
                    d->y = lim - sp->cam.vy;
                    d->flag = 2;
                    sp->seed0 = sp->seed0 * 5 + 1;
                    sp->seed1 = sp->seed1 * 5 + 1;
                } else {
                    d->flag = 0;
                    continue;
                }
            }
        }

        sp->pos.vx = sp->cam.vx + d->x;
        sp->pos.vy = sp->cam.vy + d->y;
        sp->pos.vz = sp->cam.vz + d->z;
        gte_ldv0(&sp->pos);
        gte_rtps();
        gte_stsxy(&sp->sxy);
        gte_stszotz(&sp->otz);
        ty = sp->sxy;
        tx = ty;
        ty >>= 16;
        tx &= 0xFFFF;
        sp->sy = ty;
        sp->sx = tx;
        if ((u32)(sp->sx + 0xC0) < 0x301 && sp->otz > 0 && sp->otz < 0x800) {
            f = d->flag;
            if (f == 1) {
                LineG2M *l = (LineG2M *)p;
                sp->pos.vx -= wx;
                sp->pos.vy -= (d->speed * 3) >> 1;
                sp->pos.vz -= wz;
                gte_ldv0(&sp->pos);
                gte_rtps();
                gte_stsxy(&sp->sxy2);
                l->tag.len = 5;
                l->mode = 0xE100027C;
                l->rgb0 = 0x53FEB446;
                l->xy0 = sp->sxy;
                l->rgb1 = 0x5A3C28;
                l->xy1 = sp->sxy2;
                l->tag.addr = ot[sp->otz].addr;
                ot[sp->otz].addr = (u32)l;
                p = (RainUpdatePolyFT4 *)(l + 1);
            } else if (f >= 5) {
kill:
                d->flag = 0;
            } else {
                d->flag = (u8)d->flag + 1;
                w = 0xA40 / sp->otz;
                h = 0x7B0 / sp->otz;
                p->tag.len = 9;
                p->code = 0x2F000000;
                p->xy0 = ((sp->sy - w) << 16) | ((sp->sx - h) & 0xFFFF);
                p->xy1 = ((sp->sy - w) << 16) | ((sp->sx + h) & 0xFFFF);
                p->xy2 = (sp->sy << 16) | ((sp->sx - h) & 0xFFFF);
                p->xy3 = (sp->sy << 16) | ((sp->sx + h) & 0xFFFF);
                p->uv0 = ((d->flag << 11) + 0x800) | 0x7CAC00B0;
                p->uv1 = ((d->flag << 11) + 0x800) | 0x7C00BF;
                p->uv2 = ((d->flag * 0x800) + 0xF00) | 0xB0;
                p->uv3 = ((d->flag * 0x800) + 0xF00) | 0xBF;
                p->tag.addr = ot[sp->otz].addr;
                ot[sp->otz].addr = (u32)p;
                p++;
            }
        } else {
            // off screen: shares the f >= 5 branch's d->flag = 0, which sits between the
            // other two branches; a separate d->flag = 0 here moves it; needed for the byte match
            goto kill;
        }
    }

    D_800EC410_game.prim = (u8 *)p;
    D_800AE9D0_rand1 = sp->seed0;
    D_800AE9D2_rand2 = sp->seed1;
    return 0;
}

// ---- Raining Lake ---------------------------------------------------------

// The RNG loop runs 3–10 times, but only the last position is used, so it spawns one effect per call.
void RainingLake_SpikeAccelEffect_8013F0C0(void)
{
    int i;
    SVECTOR position;

    for (i = 0; i < (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7) + 3; i++) {
        position.vx = D_800EC2A0_player.posX + (((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) & 127) - 64;
        position.vy = D_800EC2A0_player.posY;
        position.vz = D_800EC2A0_player.posZ + (((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) & 127) - 64;
    }

    Effect_SpawnFrom_8006974C(200, &position, D_8013F248_spikeAccelEffect, 0);
}
