// tranquil_temple.c: Tranquil Temple's room code: its enemies and mechanisms, 0x8013D000-0x8013F670,
// ZakoAI_Type54_CheckHit_8013D000 .. Mechanism_AndGateUpdate_8013F5D4 in address order (33 functions). One of the
// developers' original files, recovered from the link layout: it opens the module, at its load address; it runs to
// the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here,
// so only 8 of its function starts could begin an object unseen (16-aligned, no padding before them); none of them
// shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string in the
// module names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned
// for each of its functions (tools/compiler_assignments.json).
#include "ctx.h"
#include "zako.h"
#include "player.h"
#include "game.h"
#include "roommodel.h"
#include "roomobj.h"

typedef struct AnimFrame {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} AnimFrame;

typedef struct {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Type4AUpdateEntry;

typedef struct {
    s8 b[8];
} Bytes8;

typedef struct {
    Bytes8 pos;                         // position (x, y, z, pad)
    Bytes8 vel;                         // velocity per frame (x, y, z, pad)
    s8 timer;                           // frames left; 0 = free slot
    s8 unk11;
    s8 owner;                           // D_800E6A20_zako slot of the throwing zako; D_800E6A20_zako slot of the throwing zako (-1 = none)
    s8 unk13;
} Thing;

typedef struct Obj {
    u8 unk00[0x5C];
    s16 animFrame;                      // 0x5C object header animFrame
    s16 unk5E;
    s16 unk60;
    s16 dirY;                           // 0x62 object header dir.vy (zako.h:32 SVECTOR dir); zeroed here, Matrix_FromDirXZ_80014824 reads only dir[0]/dir[2]
    s16 unk64;
    s16 unk66;
} Obj;

typedef struct {
    u8 unk00[0x14];
    s32 boneMats;                       // 0x14 object header boneMats
    u8 unk18[0xC];
    s32 posX;                           // 0x24 position
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 unk30[0x30];
    s16 dirX;                           // 0x60 dir.vx
    s16 unk62;
    s16 dirZ;                           // 0x64 dir.vz
} UnkA;

typedef struct {
    u8 unk00[0x4078];
} UnkElem;

typedef struct {
    s16 x, y, z, pad6;
    s16 vx, vy, vz, padE;
    s8 timer, pad11, owner, type;       // D_800E6A20_zako slot of the throwing zako
} Type16UpdateShotsEntry;

typedef struct UnkSub {
    u8 pad0[0x10];
    u16 anim4Start;                     // animTable[4].start
} UnkSub;

typedef struct Sub8013DE4C {
    u8 unk00[0x1C];
    u16 anim7Start;                     // animTable[7].start
} Sub8013DE4C;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Anim {
    u16 start;                          // Zako.animTable entry: first frame
    u16 unk2;
} Anim;

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
} Vec3u;

typedef struct Type14InitObj {
    char pad0[0x44];
    s16 radius;                         // 0x44 Zako.radius
    s16 height;                         // 0x46 Zako.height (body height)
    s16 attack;                         // 0x48 Zako.attack
    s16 collFlags;                      // 0x4A Zako.collFlags
    char pad4C[0x5C - 0x4C];
    u16 animFrame;                      // 0x5C Zako.animFrame
    char pad5E[0x7F - 0x5E];
    u8 anim;                            // 0x7F Zako.anim
    u8 state;                           // 0x80 Zako.state
    char pad81[0x88 - 0x81];
    Type4AUpdateEntry *animTable;                   // 0x88 Zako.animTable
    char pad8C[0xA0 - 0x8C];
    s16 shadowSize;                     // 0xA0 Zako.shadowSize
    char padA2[0xA8 - 0xA2];
    s16 unkA8;
    char padAA[0xB0 - 0xAA];
    s16 turnSpeed;                      // 0xB0 Zako.turnSpeed
    char padB2[0xC8 - 0xB2];
    u8 size;                            // 0xC8 Zako.size
    char padC9[0xCD - 0xC9];
    u8 hitAnim;                         // 0xCD Zako.hitAnim
    char padCE[0xDC - 0xCE];
    u8 drops;                           // 0xDC Zako.drops
    char padDD[0xE0 - 0xDD];
    u32 flags;                          // 0xE0 Zako.flags
} Type14InitObj;

typedef struct Sub88 {
    char pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Sub88;

typedef struct SubEntry {
    s16 unk0;
    u16 end;                            // Zako.animTable entry: last frame
} SubEntry;

typedef struct Arg {
    s16 unk00;
    s16 state;                          // 0x02 Mechanism.state: 0 armed, 1 broken
    s16 roomObj;                        // 0x04 Mechanism.roomObj
} Arg;

typedef struct Cmd {
    s16 unk00; // 0x00
    s16 state;                          // 0x02 Mechanism.state: 0 waiting, 1 sliding, 2 done
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk06; // 0x06
    s16 watchEntry;                     // spawn entry whose state 1 starts the slide
    u16 scale;                          // x per unit of the slide counter
    s16 step;                           // slide counter increase per frame
    u16 limit;                          // slide counter end value
} Cmd;

typedef struct EntityA {
    s16 unk0;
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts the slide
    u16 scale;
    s16 step;
    s16 limit;
} EntityA;

typedef struct Entity {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state: 0 waiting, 1 fired
    s16 unk4;
    s16 unk6;
    s16 target;                         // spawn entry set to state 5 when it fires
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;                          // nonzero: starts in state 1 with the target already set to 5 (where the value comes from is unverified)
} Entity;

typedef struct AndGateUpdateEntry {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4[10];
} AndGateUpdateEntry;

typedef struct AndGateUpdateObj {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state: 0 waiting, 1 fired
    s16 unk4;
    s16 unk6;
    s16 target;                         // spawn entry set to state 5 when it fires
    s16 watchEntry;                     // first spawn entry that must be in state 1
    s16 watchEntry2;                    // second spawn entry that must be in state 1
} AndGateUpdateObj;

extern Zako D_800E6A20_zako[];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern s32 D_8013F7F4_type4AChargeSe[];
extern s16 D_800E78A0_zakoCount;
extern s32 D_8013F8B0_type16ShotCount;
extern Thing *D_8013F8B4_type16Shots;
extern UnkA D_8013F8B8_type16ShotModel;
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];
extern s32 D_800EC2C8_playerPosY;
extern u16 D_800AE9D2_rand2;
extern u8 D_8013F7E8_type2FFlameEffect[];
extern u8 D_8013F6A0_type2FRingEffect[];
extern u8 D_800B1FFC_explosionDisc[];
extern u8 D_800B1D08_ringTemplate1[];
extern RoomModel *D_800B4E24_roomModels;

extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnType_80056BE4(s32, s32, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s32 x, s32 z, s32 y);
extern s32 Math_AngleXZ_80046360(s32 x, s32 z);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern s32 Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void Zako_WalkSnap_80055480(Zako *);
extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void Zako_WalkOnGround_80056364(Zako *, s32);
extern s16 rcos(s32);
extern s16 rsin(s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s32, s32, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Zako_GetAnimTable_800520C8(Obj *, int);
extern void Zako_AddFrameHook_800575A8(void *);
extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern void Matrix_FromDirXZ_80014824(s16 *, s32);
extern void Model_PoseBones_800157A0(UnkA *, s32);
extern void Model_ProjectVerts_80016A80(UnkA *);
extern void Model_DrawEnvOrLit_80016EDC(UnkElem *, void *, UnkA *);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void Effect_Spawn_80069918(int, void *);
extern void VectorNormalSS(s16 *, s16 *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Zako_SetAnimSet_80052154(Zako *, s32);
extern s32 Collision_GetShape_800721D0(s32);
extern s32 Zako_TakeDamage_800525C0(Zako *, s32);
extern void Zako_ApplyKnockback_8005242C(Zako *, s32);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern s32 Zako_FleePlayer_80055C9C(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void Zako_PlaceRandomAroundHome_80056D00(Zako *, s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, s32);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);
extern void Effect_SpawnGlow_8006EDD8(Vec3u *, s32, s32, s32);
extern s32 Vec_Length_80046638(s32, s32, s32, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s32, s32, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);
extern s32 Pad_Vibrate_8001418C(s32, s32, s32, Arg *);
extern void Effect_Break_8006AAC0(RoomObj *, s16, s32);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);

void ZakoAI_Type16_UpdateShots_8013DAFC(void);

// ---- Zako type 0x54 -------------------------------------------------------

void ZakoAI_Type54_CheckHit_8013D000(Zako *z) {
    if ((z->contact >> 28) == 0xB) {
        Zako_SetStateAnim_80056E70(z, 2, 1);
        Obj_PlaySE_80055424(z, 0xAC);
    }
}

// Spawns a type 0x3B companion. A contact of kind 0xB (an attack shape) plays its hit anim (SE 0xAC) and sets status = 1 while it lasts.
void ZakoAI_Type54_Update_8013D04C(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->radius = 0x118;
        obj->collFlags = -0x4000;
        obj->shadowSize = 0;
        obj->flags.w &= ~0x1000;
        obj->height = -0x12C;
        obj->flags.w = (obj->flags.w & 0xFCFFFFFF) | 0x01000000;
        Zako_SpawnType_80056BE4(0x3B, 0, obj->slot);
        obj->anim = 0;
        obj->animFrame = ((AnimFrame *)obj->animTable)->start;

        if (obj->pathLen != 0) {
            Zako_FacePathPoint_8005868C(obj, 1);
        }

        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    switch (obj->state) {
    case 1:
        ZakoAI_Type54_CheckHit_8013D000(obj);
        break;
    case 2:
        obj->status = 1;

        if (((AnimFrame *)obj->animTable)[obj->anim].start + 0x14 < obj->animFrame) {
            ZakoAI_Type54_CheckHit_8013D000(obj);
        }

        if (obj->animFrame >= ((AnimFrame *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((AnimFrame *)obj->animTable)->start;
        }
        break;
    }
}

// ---- Zako type 0x3B -------------------------------------------------------

void ZakoAI_Type3B_Update_8013D1BC(Zako *obj) {
    Zako *o = &D_800E6A20_zako[obj->parent];

    if (!((obj->flags.w >> 3) & 1)) {
        obj->turnSpeed = 0x44;
        obj->flags.w |= 0x42000;
        obj->shadowSize = 0;
        obj->size = 0;
        obj->anim = 3;
        obj->flags.w &= ~1;
        obj->animFrame = ((Type4AUpdateEntry *)obj->animTable)[3].start;
        obj->flags.w |= 8;
    }

    if (obj->monkeySignal == 1) {
        if (obj->flags.w & 1) {
            obj->size = 0;
        } else {
            obj->size = 10;
        }

        obj->monkeySignal = 0;
        obj->flags.w = (obj->flags.w & ~1) | ((obj->flags.w & 1) ^ 1);
    }

    if (o->state == 2) {
        obj->size = 0;
    }
}

// ---- Zako type 0x4A -------------------------------------------------------

void ZakoAI_Type4A_AimHeading_8013D2B0(Zako *e) {
    if (Player_WithinXZ_80057114(e->homeX, e->homeZ, e->areaRadius - 0x32) != 0) {
        e->heading = (Math_AngleXZ_80046360(D_800EC2A0_player.posX - e->posX, D_800EC2A0_player.posZ - e->posZ) + 0x1000) % 0x1000;
    } else {
        e->heading = (Math_AngleXZ_80046360(e->homeX - e->posX, e->homeZ - e->posZ) + 0x1100) % 0x1000;
    }
}

void ZakoAI_Type4A_Update_8013D368(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->radius = 0x78;
        z->height = 0x118;
        z->hitAnim = 2;
        z->life = 0xC;
        z->drops = 0xA;
        z->unkA8 = 0;
        z->size = 0;
        z->attack = 1;
        z->collFlags = -0x7DFD;
        z->state = 1;
        z->anim = 0;
        z->animFrame = ((Type4AUpdateEntry *)z->animTable)[0].start;
        Zako_DisableCollision_80051E54(z);
        Zako_WarpToPathPoint_80058658(z, 0);
        Zako_FacePathPoint_8005868C(z, 1);
        z->pathIdx = 1;
        z->flags.w &= ~0x40;
        z->unk8F = 0;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    switch (z->state) {
    case 1:
        if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->searchRadius) != 0) {
            z->state = 2;
            z->size = 6;
            z->unk8F = 0;
            Zako_EnableCollision_80051DEC(z);
        }
        break;
    case 2:
        if (Zako_FollowPath_800585F0(z, 0x28, 0, 0) != 0) {
            z->turnLeft = 0;
            ZakoAI_Type4A_AimHeading_8013D2B0(z);
            z->state = 3;
        } else {
            Zako_WalkSnap_80055480(z);
        }
        break;
    case 3:
        if (z->animFrame == ((Type4AUpdateEntry *)z->animTable)[z->anim].start) {
            Obj_PlaySE_80055424(z, D_8013F7F4_type4AChargeSe[((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 1]);
        }

        Zako_SetForwardVel_80056220(z, 0x28);
        Zako_WalkSnap_80055480(z);

        if (Obj_Countdown_800558AC(z, -1) == 0 && Zako_IsOutsideArea_80055390(z, -0x1F4) != 0) {
            z->state = 4;
            z->anim = 1;
            z->animFrame = ((Type4AUpdateEntry *)z->animTable)[1].start;
            Obj_PlaySE_80055424(z, 0x98);
            z->unkA8 = 0x140;
        }
        break;
    case 4:
        if (z->unkA8 != 0) {
            z->unkA8 -= 10;
            if (z->unkA8 < 0) {
                z->unkA8 = 0;
            }

            Zako_SetForwardVel_80056220(z, z->unkA8 >> 3);
            Zako_WalkOnGround_80056364(z, 0x64);
        }

        if (z->animFrame >= ((Type4AUpdateEntry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 0;
            z->animFrame = ((Type4AUpdateEntry *)z->animTable)[0].start;
            ZakoAI_Type4A_AimHeading_8013D2B0(z);
            z->dir.vx = rcos(z->heading);
            z->dir.vz = rsin(z->heading);
            Obj_Countdown_800558AC(z, 0x1E);
        }
        break;
    }

    if (z->state != 1) {
        Zako_SpawnEffect_80057524(z, 5, -((z->dir.vx * 25) >> 9), 0, -((z->dir.vz * 25) >> 9));

        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            Zako_DisableCollision_80051E54(z);
            z->unk8F = 0x3C;
        }

        if (z->unk8F != 0) {
            if (--z->unk8F == 0) {
                Zako_EnableCollision_80051DEC(z);
            }
        } else if (((z->flags.w >> 2) & 1) == 0) {
            z->hit[0] = ((s32 (*)(Zako *, s16, s32, s32, s32, s32, s32))Zako_AddHitSphereNear_80058240)(z, z->radius + 0x32, z->rootTrans[0], z->rootTrans[1], z->rootTrans[2], z->attack, z->collFlags);
        }
    }
}

// ---- Zako type 0x16 -------------------------------------------------------

// The shot pool reuses the unused tail of the ZAKO array: 20-byte entries from slot D_800E78A0_zakoCount on.
void ZakoAI_Type16_InitShots_8013D77C(void) {
    s32 i;

    D_8013F8B4_type16Shots = (Thing *)&((u8 *)&D_800E6A20_zako)[D_800E78A0_zakoCount * 0xE4];
    D_8013F8B0_type16ShotCount = (u32)((0x10 - D_800E78A0_zakoCount) * 0xE4) / 20;
    if (D_8013F8B0_type16ShotCount >= 0x21) {
        D_8013F8B0_type16ShotCount = 0x20;
    }

    for (i = D_8013F8B0_type16ShotCount - 1; i >= 0; i--) {
        D_8013F8B4_type16Shots[i].timer = 0;
        D_8013F8B4_type16Shots[i].unk11 = 0;
        D_8013F8B4_type16Shots[i].owner = -1;
    }

    Zako_SetTypeModel_80052058((Zako *)((Obj *)&D_8013F8B8_type16ShotModel), 0x6D);
    Zako_GetAnimTable_800520C8(((Obj *)&D_8013F8B8_type16ShotModel), 0x6D);
    ((Obj *)&D_8013F8B8_type16ShotModel)->animFrame = 0;
    ((Obj *)&D_8013F8B8_type16ShotModel)->unk66 = 3;
    ((Obj *)&D_8013F8B8_type16ShotModel)->dirY = 0;
    Zako_AddFrameHook_800575A8(ZakoAI_Type16_UpdateShots_8013DAFC);
}

s32 ZakoAI_Type16_FindFreeShot_8013D8A4(void) {
    s32 i;

    for (i = 0; i < D_8013F8B0_type16ShotCount; i++) {
        if (D_8013F8B4_type16Shots[i].timer == 0) {
            return i;
        }
    }

    return -1;
}

s32 ZakoAI_Type16_SpawnShot_8013D8F8(s32 slot, Bytes8 *pos, Bytes8 *vel) {
    s32 idx;
    s8 owner;

    owner = (s8)slot;
    idx = ZakoAI_Type16_FindFreeShot_8013D8A4();
    if (idx != -1) {
        D_8013F8B4_type16Shots[idx].timer = 0x14;
        D_8013F8B4_type16Shots[idx].pos = *pos;
        D_8013F8B4_type16Shots[idx].vel = *vel;
        D_8013F8B4_type16Shots[idx].owner = owner;
        return idx;
    }

    return -1;
}

void ZakoAI_Type16_DrawShot_8013D9C4(s32 owner, SVECTOR *pos, s16 timer) {
    s16 spin;
    s32 angle;

    D_8013F8B8_type16ShotModel.posX = pos->vx;
    D_8013F8B8_type16ShotModel.posY = pos->vy;
    D_8013F8B8_type16ShotModel.posZ = pos->vz;

    if (Obj_IsOffscreen_80051430(&D_8013F8B8_type16ShotModel.posX, 0, 0) != 0) {
        return;
    }

    spin = timer % 8;
    angle = spin << 9;
    D_8013F8B8_type16ShotModel.dirX = rcos(angle);
    D_8013F8B8_type16ShotModel.dirZ = rsin(angle);
    Matrix_FromDirXZ_80014824(&D_8013F8B8_type16ShotModel.dirX, D_8013F8B8_type16ShotModel.boneMats);
    Model_PoseBones_800157A0(&D_8013F8B8_type16ShotModel, 3);
    Model_ProjectVerts_80016A80(&D_8013F8B8_type16ShotModel);
    Model_DrawEnvOrLit_80016EDC((UnkElem *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, &D_8013F8B8_type16ShotModel);
    Zako_AddHitSphereNear_80058240((Zako *)owner, 0x32, (s16)pos->vx, (s16)pos->vy, pos->vz, 1, 0x202);
}

void ZakoAI_Type16_UpdateShots_8013DAFC(void) {
    s32 i = 0;

    if (i < D_8013F8B0_type16ShotCount) {
        do {
            Type16UpdateShotsEntry *e = &(*(Type16UpdateShotsEntry **)&D_8013F8B4_type16Shots)[i];

            if (e->timer != 0) {
                e->timer--;
                if (e->timer != 0) {
                    e->x += e->vx;
                    e->y += e->vy;
                    e->z += e->vz;
                    ZakoAI_Type16_DrawShot_8013D9C4((s32)&D_800E6A20_zako[e->owner], (SVECTOR *)e, (s16)e->timer);
                }
            }

            i++;
        } while (i < D_8013F8B0_type16ShotCount);
    }
}

s32 ZakoAI_Type16_CheckAttack_8013DBF4(Zako *z) {
    if ((Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, 0x300) == 0) ||
        (Zako_SeesPlayer_800567D8(z, 0x5A, 0xB50, 0x600) != 0)) {
        z->state = 3;
        z->anim = 4;
        z->animFrame = ((UnkSub *)z->animTable)->anim4Start;
        return 1;
    }

    return 0;
}

void ZakoAI_Type16_BurstEffect_8013DC70(s16 x, s16 y, s16 z) {
    s16 pos[3];
    s32 i;
    u16 r;

    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    Effect_Spawn_80069918(6, pos);

    for (i = 3; i > 0; i--) {
        r = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = r;
        pos[0] = x + ((s32) ((r >> 8) - 0x80) / 2);
        r = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = r;
        pos[1] = y + ((s32) ((r >> 8) - 0x80) / 2);
        r = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = r;
        pos[2] = z + ((s32) ((r >> 8) - 0x80) / 2);
        Effect_Spawn_80069918(6, pos);
    }
}

void ZakoAI_Type16_PlaceNearPlayer_8013DD94(Zako *z) {
    s16 dir[4];

    dir[0] = z->homeX - D_800EC2A0_player.posX;
    dir[1] = 0;
    dir[2] = z->homeZ - D_800EC2A0_player.posZ;
    VectorNormalSS(dir, dir);
    z->posX = D_800EC2A0_player.posX + (((s32)(dir[0] << 16) >> 16) >> 2);
    z->posZ = D_800EC2A0_player.posZ + (((s32)(dir[2] << 16) >> 16) >> 2);
    z->posY = Zako_GetGroundY_80056C78(z, 0, 0, 0) - 0x400;
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
}

// Type 0x16 state 4 (throwing): a contact of kind 6 (hit sphere, game-state.md collision types) sends it to state 3 with anim 7.
// In the running game Spike bumping into it does not end the throw: Update skips this handler while the contact
// is set, and the thrower stayed in state 4 (2026-10-09-ingame-tests-round4/S6-verdicts.tsv). What sets kind 6 here is unknown.
void ZakoAI_Type16_EndThrowOnContact_8013DE4C(Zako *z) {
    if ((z->contact >> 0x1C) == 6) {
        z->state = 3;
        z->anim = 7;
        z->animFrame = ((Sub8013DE4C *)z->animTable)->anim7Start;
    }
}

void ZakoAI_Type16_ThrowShot_8013DE84(Zako *e) {
    Vec3s a;
    Vec3s b;

    if (e->unk8F < 3) {
        a.x = e->posX;
        a.y = e->posY - 0x82;
        a.z = e->posZ;
        b.x = (e->dir.vx * 5) >> 8;
        b.y = (D_800EC2C8_playerPosY - e->posY) / 20;
        b.z = (e->dir.vz * 5) >> 8;
        ZakoAI_Type16_SpawnShot_8013D8F8(e->slot, (Bytes8 *)&a, (Bytes8 *)&b);
        e->unk8F++;
        Obj_PlaySE_80055424(e, 0xB2);
    }
}

void ZakoAI_Type16_StartHurt_8013DF60(Zako *z) {
    ZakoAI_Type16_BurstEffect_8013DC70(z->posX, z->posY, z->posZ);
    Obj_PlaySE_80055424(z, 0xB1);
    z->state = 0xB;
    Obj_Countdown_800558AC(z, 0x3C);
    Zako_SetTypeModel_80052058(z, 0x6E);
    Zako_SetAnimSet_80052154(z, 0x6E);
    z->rotX = 0xC00;
    z->size = 0;
    z->velY = 0;
    z->flags.w = (z->flags.w & 0xFF3FFFFF) | 0x400000;
    z->posY -= 0x1F4;
}

void ZakoAI_Type16_StepSE_8013E004(Zako *z) {
    s32 frame;

    frame = z->animFrame - ((Anim *)z->animTable)[z->anim].start;
    if ((frame == 2) || (frame == 8)) {
        Obj_PlaySE_80055424(z, 0xB4);
    }
}

s32 ZakoAI_Type16_CheckHit_8013E058(Zako *z) {
    s32 shape;

    if (z->life == 0 || z->state == 1 || z->state == 0xB) {
        return 0;
    }

    if ((z->contact >> 28) == 0xB) {
        shape = Collision_GetShape_800721D0((u16)z->contact & 0xFFF);
        Zako_DisableCollision_80051E54(z);

        if (Zako_TakeDamage_800525C0(z, shape) != 0) {
            Zako_ApplyKnockback_8005242C(z, shape);
            Zako_PlayHitEffect_80052884(z);
            z->anim = 2;
            z->animFrame = z->animTable[4];
            z->contact = 0;
            return 1;
        }

        ZakoAI_Type16_StartHurt_8013DF60(z);
        z->contact = 0;
        return 0;
    }
}

// Thrower. PlaceNearPlayer puts it 0x400 above the ground near Spike and state 2 drops it onto the ground with gravity; it throws three shots (one every 10 frames) whose y step is (Spike's y - its y) / 20 and that live 20 frames, then flees him. A non-lethal hit (StartHurt) switches it to model 0x6E for 60 frames.
void ZakoAI_Type16_Update_8013E134(Zako *z) {
    s16 ground;
    s32 floorY;
    s32 next;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x46;
        z->turnSpeed = 0xB6;
        z->hitAnim = 2;
        z->height = 0x104;
        z->radius = 0x5A;
        z->life = 12;
        z->drops = 10;
        z->flags.w |= 0x200000;
        z->size = 0;
        z->flags.w &= ~0x1000;
        Zako_DisableCollision_80051E54(z);
        ZakoAI_Type16_InitShots_8013D77C();
        z->anim = 9;
        z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->kbMode != 0) {
        if (z->life == 0 && z->anim == 2 && z->animFrame == ((Type4AUpdateEntry *)z->animTable)[z->anim].start + 5) {
            z->anim = 3;
            z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start;
            z->flags.w &= ~0x200000;
        }

        return;
    }

    if (ZakoAI_Type16_CheckHit_8013E058(z) != 0) {
        return;
    }

    switch (z->state) {
    case 1:
        z->size = 0;

        if (Obj_Countdown_800558AC(z, -1) == 0 && Player_WithinXZ_80057114(z->homeX, z->homeZ, z->searchRadius) != 0) {
            z->state = 2;
            z->anim = 1;
            z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start + 15;
            ZakoAI_Type16_PlaceNearPlayer_8013DD94(z);
            ZakoAI_Type16_BurstEffect_8013DC70(z->posX, z->posY, z->posZ);
            Zako_EnableCollision_80051DEC(z);
            z->size = 5;
        }
        break;
    case 2:
        Zako_TurnToPlayer_8005698C(z);
        Zako_ClampAnimFrame_800570F4(z, ((Type4AUpdateEntry *)z->animTable)[z->anim].end);
        ground = Zako_GetGroundY_80056C78(z, 0, 0, 0);
        z->velY += 14;
        z->posY += z->velY;
        if (z->posY >= ground) {
            z->posY = ground;
            Obj_PlaySE_80055424(z, 0xB4);

            if (ZakoAI_Type16_CheckAttack_8013DBF4(z) == 0) {
                z->state = 7;
                Obj_Countdown_800558AC(z, 0x1E);
            }
        }
        break;
    case 3:
        if (z->anim == 4) {
            if (z->animFrame == ((Type4AUpdateEntry *)z->animTable)[z->anim].start + 14) {
                Obj_PlaySE_80055424(z, 0x68);
            }

            if (z->animFrame >= ((Type4AUpdateEntry *)z->animTable)[z->anim].end - 0x17) {
                z->anim = 5;
                z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start;
                Obj_PlaySE_80055424(z, 0xB4);
            }
        }

        if (z->animFrame >= ((Type4AUpdateEntry *)z->animTable)[z->anim].end) {
            switch (z->anim) {
            case 5:
                z->state = 4;
                z->anim = 6;
                z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start;
                Obj_Countdown_800558AC(z, 0x3C);
                z->unk8F = 0;
                break;
            case 7:
                z->state = 5;
                z->anim = 0;
                z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start;
                Obj_Countdown_800558AC(z, 0x2D);
                break;
            }
        }
        break;
    case 4:
        ZakoAI_Type16_EndThrowOnContact_8013DE4C(z);

        if (z->countdown % 10 == 0 && !((z->flags.w >> 2) & 1)) {
            ZakoAI_Type16_ThrowShot_8013DE84(z);
        }

        Zako_TurnToPlayer_8005698C(z);

        if (z->unk8F >= 3) {
            if (z->animFrame < ((Type4AUpdateEntry *)z->animTable)[z->anim].end) {
                break;
            }

            z->state = 3;
            z->anim = 7;
            z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start;
        }

        Obj_Countdown_800558AC(z, -1);
        break;
    case 5:
        if (Zako_FleePlayer_80055C9C(z, 0x32) != 0) {
            Zako_WalkSnap_80055480(z);
            ZakoAI_Type16_StepSE_8013E004(z);
        } else {
            z->state = 9;
            z->anim = 1;
            z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start;
            Obj_TurnToward_8005687C(z, z->homeX - z->posX, z->homeZ - z->posZ, 0, 0x1000);
            z->velY = z->areaRadius * -7 / 100;
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 6;
            z->anim = 9;
            z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start;
        }
        break;
    case 9:
        if (z->countdown != 0) {
            z->countdown--;
        }

        if (z->animFrame >= ((Type4AUpdateEntry *)z->animTable)[z->anim].start + 15) {
            Zako_ClampAnimFrame_800570F4(z, ((Type4AUpdateEntry *)z->animTable)[z->anim].end);

            if (z->turnLeft == 0) {
                z->velY += 7;
                Obj_ApplyVelocity_80055510(z);
                ground = Zako_GetGroundY_80056C78(z, 0, 0, 0);
                if (z->posY >= ground) {
                    z->posY = ground;
                    z->velZ = 0;
                    z->velY = 0;
                    z->velX = 0;
                    z->state = 5;
                    z->anim = 0;
                    z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start;
                    Obj_PlaySE_80055424(z, 0xB4);
                }
            }
        }
        break;
    case 6:
        Zako_TurnToPlayer_8005698C(z);

        if (z->animFrame >= ((Type4AUpdateEntry *)z->animTable)[z->anim].end) {
            next = z->anim + 1;
            if (next >= 15) {
                z->state = 8;
                z->anim = 4;
                z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start;
                Zako_DisableCollision_80051E54(z);
            } else {
                z->anim = next;
                z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start;

                if (next == 10 || next == 13) {
                    z->state = 7;
                    Obj_Countdown_800558AC(z, 0x1E);
                }
            }
        }
        break;
    case 7:
        Zako_TurnToPlayer_8005698C(z);

        if (ZakoAI_Type16_CheckAttack_8013DBF4(z) == 0 && Obj_Countdown_800558AC(z, -1) == 0 && z->animFrame >= ((Type4AUpdateEntry *)z->animTable)[z->anim].end) {
            z->state = 6;
            z->anim++;
            z->animFrame = ((Type4AUpdateEntry *)z->animTable)[z->anim].start;
        }
        break;
    case 8:
        if (z->animFrame >= ((Type4AUpdateEntry *)z->animTable)[z->anim].end - 0x17) {
            ZakoAI_Type16_BurstEffect_8013DC70(z->posX, z->posY, z->posZ);
            z->state = 1;
            Obj_Countdown_800558AC(z, 0x3C);
        }
        break;
    case 11:
        floorY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
        z->posY += z->velY;
        z->velY += 14;

        if (floorY - 0x96 < z->posY) {
            z->posY = floorY - 0x96;
        }

        if (z->countdown >= 0x39) {
            ZakoAI_Type16_BurstEffect_8013DC70(z->posX, floorY - (0x3C - z->countdown) * 100, z->posZ);
        }

        if (z->countdown < 20 && !(z->countdown & 1)) {
            z->size = 0;
        } else {
            z->size = 15;
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 1;
            Obj_Countdown_800558AC(z, 0x3C);
            Zako_SetTypeModel_80052058(z, 0x16);
            Zako_SetAnimSet_80052154(z, 0x16);
            z->rotX = 0;
            z->flags.w &= ~0xC00000;
        }
        break;
    }
}

// ---- Zako type 0x2F -------------------------------------------------------

void ZakoAI_Type2F_PlaySENear_8013E9EC(Zako *z, s32 se) {
    if (Player_WithinXZ_80057114(z->posX, z->posZ, 0xA00) != 0) {
        Obj_PlaySE_80055424(z, se);
    }
}

void ZakoAI_Type2F_Update_8013EA38(Zako *z) {
    SVECTOR pos;
    s32 ground;
    s32 i;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->attack = 0x201;
        z->collFlags = -0x7DFE;
        z->height = 1;
        z->radius = 1;
        Zako_PlaceRandomAroundHome_80056D00(z, 100);
        z->velY = -0x78 - (s32)((((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) * 5U) >> 5);
        z->posY += 100;
        z->anim = 0;
        z->animFrame = ((Type4AUpdateEntry *)z->animTable)[0].start;
        z->flags.w |= 8;
    }

    z->velY += 4;
    Obj_ApplyVelocity_80055510(z);

    if (((z->flags.w >> 2) & 1) == 0) {
        pos.vx = z->posX;
        pos.vy = z->posY;
        pos.vz = z->posZ;
        ((s32 (*)(Zako *, s32, s16, s16, s16, s32, s32))Zako_AddHitSphereNear_80058240)(z, 100, z->posX, z->posY, z->posZ, z->attack, z->collFlags);
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_8013F7E8_type2FFlameEffect, 0);
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_8013F7E8_type2FFlameEffect, 0);

        if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7) == 0) {
            Effect_SpawnFrom_8006974C(0xC9, &pos, D_8013F7E8_type2FFlameEffect, 0);
        }
    }

    if (z->countdown == 0) {
        if ((ground = Zako_GetGroundY_80056C78(z, 0, 0, 0)) < z->posY) {
            pos.vx = z->posX;
            pos.vy = ground;
            pos.vz = z->posZ;
            Effect_SpawnRings_800702E4(&pos, D_8013F6A0_type2FRingEffect, 1, 0, 0);
            Effect_SpawnRings_800702E4(&pos, D_800B1FFC_explosionDisc, 1, 0, 0);

            for (i = 0; i < 16; i++) {
                Effect_SpawnFrom_8006974C(0xCA, &pos, D_8013F7E8_type2FFlameEffect, 0);
            }

            Zako_PlaceRandomAroundHome_80056D00(z, z->areaRadius);
            z->velZ = 0;
            z->velX = 0;
            z->posY = z->homeY;
            z->velY = -0x78 - (s32)((((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) * 5U) >> 5);
            Obj_Countdown_800558AC(z, 0x1E);
            ZakoAI_Type2F_PlaySENear_8013E9EC(z, 0x94);
            ZakoAI_Type2F_PlaySENear_8013E9EC(z, 0x43);
        }
    } else {
        z->countdown--;
    }
}

// ---- Zako type 0x14 -------------------------------------------------------

void ZakoAI_Type14_AddHitSphere_8013ED30(Zako *z, s16 px, s16 py, s16 pz) {
    SVECTOR pos;

    pos.vx = px;
    pos.vy = py;
    pos.vz = pz;
    Effect_SpawnPuff_8006D5A8(&pos);
    Zako_AddHitSphereNear_80058240(z, (s16)(z->radius + 0x32), pos.vx, pos.vy, (s32)pos.vz, (s32)z->attack, (s32)z->collFlags);
}

s32 ZakoAI_Type14_ExplosionStep_8013ED9C(Zako *actor, s32 frames, s32 frame) {
    Vec3u pos;

    if (frame == 2) {
        Obj_PlaySE_80055424(actor, 0x79);
    }

    pos.x = actor->rootTrans[0];
    pos.y = actor->rootTrans[1];
    pos.z = actor->rootTrans[2];
    Zako_AddHitSphereNear_80058240(actor, (s16) (frame * 280 / frames), (s16) pos.x, (s16) pos.y, (s16) pos.z, actor->attack, actor->collFlags);
    return frame == frames;
}

void ZakoAI_Type14_Init_8013EE80(Type14InitObj *obj) {
    obj->shadowSize = 0x32;
    obj->turnSpeed = 0x88;
    obj->radius = 0x3C;
    obj->size = 6;
    obj->attack = 0x201;
    obj->collFlags = -0x7DFD;
    obj->hitAnim = 1;
    obj->drops = 2;
    obj->state = 1;
    obj->height = 0;
    obj->unkA8 = 0;
    obj->anim = 0;
    obj->flags |= 0x200000;
    obj->animFrame = obj->animTable[0].start;
}

void ZakoAI_Type14_StartExplode_8013EEF0(Zako *z) {
    Vec3u pos;
    u16 frame;

    z->state = 2;
    z->anim = 3;
    frame = ((Sub88 *)z->animTable)->anim3Start;
    z->kbMode = 0;
    z->flags.w &= 0xFFEFFFFF;
    z->flags.w &= ~0x1000;
    z->unk8F = 0;
    z->animFrame = frame;
    Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);
    pos.x = z->posX;
    pos.y = z->posY;
    pos.z = z->posZ;
    Effect_SpawnGlow_8006EDD8(&pos, 0, 0x1B0, 0xC);
    pos.y -= 0x80;
    Effect_SpawnRings_800702E4((SVECTOR *)&pos, (void *)D_800B1D08_ringTemplate1, 1, 0xC, 0);
}

void ZakoAI_Type14_Orbit_8013EFE4(Zako *z) {
    s32 dist;
    s16 h;
    s16 speed;

    dist = Vec_Length_80046638(D_800EC2A0_player.posX - z->homeX, 0, D_800EC2A0_player.posZ - z->homeZ, z->homeX);
    h = z->areaRadius;
    if (h + 0x600 < dist) {
        speed = 8;
    } else if (dist < h) {
        speed = 0x20;
    } else {
        speed = ((0x600 - dist) / 64) + 8;
    }

    Zako_OrbitPoint_80056258(z, z->homeX, z->homeZ, z->areaRadius, speed);
}

// Orbits its home. During knockback, once velY > 0 (falling), it starts the explosion: anim 3 plays to its end, then a hit sphere grows over 8 frames, then it removes itself and drops its items.
void ZakoAI_Type14_Update_8013F08C(Zako *z) {
    u16 end;

    if (((z->flags.w >> 3) & 1) == 0) {
        ((void (*)())ZakoAI_Type14_Init_8013EE80)();
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (((z->flags.w >> 2) & 1) == 0) {
        ZakoAI_Type14_AddHitSphere_8013ED30(z, z->rootTrans[0], z->rootTrans[1], z->rootTrans[2]);
    }

    if (z->kbMode != 0) {
        if (z->velY > 0) {
            ZakoAI_Type14_StartExplode_8013EEF0(z);
        }

        return;
    }

    switch (z->state) {
    case 1:
        ZakoAI_Type14_Orbit_8013EFE4(z);
        return;
    case 2:
        end = ((SubEntry *)z->animTable)[z->anim].end;
        if (z->animFrame == end) {
            z->unk8F = z->unk8F + 1;
            z->animFrame = end - 1;

            if (ZakoAI_Type14_ExplosionStep_8013ED9C(z, 8, z->unk8F) != 0) {
                Zako_Kill_80051EB8(z, 1);
                Zako_DropItems_8005218C(z);
            }
        }

        return;
    }
}

// ---- Mechanisms -----------------------------------------------------------

// Unreferenced: no handler table in this module or in main points here.
s32 Mechanism_BreakOnHitInit_8013F1D8(Mechanism *e) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    if (e->unkA == 0) {
        e->state = 0;
        e->unkA = 0;
    } else {
        e->state = 1;
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }

        obj->flags |= 0x8000;
    }

    e->unk6 = 0;
    return 0;
}

s32 Mechanism_BreakOnHitUpdate_8013F264(Arg *g) {
    RoomObj *obj;
    s16 idx;

    obj = D_800EC410_game.roomObjs + g->roomObj;
    if (g->state == 0 && obj->contact >= 0 && (obj->contact & 0x700) == 0x700) {
        obj->flags |= 0x8000;
        g->state = 1;
        Pad_Vibrate_8001418C(0, 1, 3, g);
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
            Effect_Break_8006AAC0(obj, obj->model, 1);
            Camera_Shake_80048A20(0);
        }
    }

    return 0;
}

s32 Mechanism_SlideXInit_8013F330(Cmd *g) {
    RoomObj *obj;
    Mechanism *trigger;
    s32 idx;
    u16 x;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    trigger = &D_800EC410_game.mechanisms[g->watchEntry];
    if (trigger->state == 0) {
        g->state = 0;
        g->unk06 = 0;
        obj->baseX = obj->x;
    } else {
        g->unk06 = 0;
        g->state = 2;
        x = obj->x + (g->scale * g->limit);
        idx = obj->model;
        obj->x = x;

        if (idx >= 0) {
            D_800B4E24_roomModels[idx].posX = x;
        }
    }

    return 0;
}

s32 Mechanism_SlideXUpdate_8013F400(EntityA *g) {
    RoomObj *obj;
    Mechanism *trigger;
    s16 x;

    obj = &D_800EC410_game.roomObjs[g->roomObj];

    switch (g->state) {
    case 0:
        trigger = &D_800EC410_game.mechanisms[g->watchEntry];
        if (trigger->state == 1) {
            g->state = 1;
            g->unk6 = 0;
        }
        break;
    case 1:
        if (g->unk6 % (g->limit / 4) == 0) {
            Sound_PlaySE_800878D0(0xAE);
        }

        g->unk6 += g->step;
        if (g->limit < g->unk6) {
            g->state = 2;
            g->unk6 = g->limit;
        }

        x = obj->baseX + g->scale * (u16)g->unk6;
        obj->x = x;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posX = x;
        }
        break;
    case 2:
        break;
    }

    return 0;
}

// Unreferenced: no handler table in this module or in main points here.
s32 Mechanism_AndGateInit_8013F574(Entity *g) {
    Entity *e = g;
    Mechanism *p;

    if (e->unk14 == 0) {
        e->state = 0;
        e->unk14 = 0;
    } else {
        e->state = 1;
        p = &D_800EC410_game.mechanisms[e->target];
        p->state = 5;
    }

    e->unk6 = 0;
    return 0;
}

s32 Mechanism_AndGateUpdate_8013F5D4(AndGateUpdateObj *g) {
    u8 *entries;
    AndGateUpdateEntry *p;
    s32 t1;
    s32 t2;

    if (g->state == 0) {
        entries = (u8 *)D_800EC410_game.mechanisms;
        p = (AndGateUpdateEntry *)(entries + g->watchEntry * 24);
        t1 = p->state;
        if (t1 == 1) {
            p = (AndGateUpdateEntry *)(entries + g->watchEntry2 * 24);
            t2 = p->state;
            if (t2 == t1) {
                p = (AndGateUpdateEntry *)(entries + g->target * 24);
                p->state = 5;
                g->state = t2;
            }
        }
    }

    return 0;
}
