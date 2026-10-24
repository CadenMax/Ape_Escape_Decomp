// monkey_hot_springs.c: Monkey Hot Springs' room code: its enemies and mechanisms, 0x8013D000-0x80141008,
// ZakoAI_Type09_HitEffect_8013D000 .. Mechanism_AmbientSEUpdate_80140F94 in address order (57 functions). One of
// the developers' original files, recovered from the link layout: it opens the module, at its load address; it runs
// to the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned
// here, so only 8 of its function starts could begin an object unseen (16-aligned, no padding before them); the
// rodata order ties 2 of them to the functions before it and the other 6 show nothing either way, so it is one file
// as far as the layout shows. The file name is ours: no string in the module names a source file. One setting
// builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned for each of its functions
// (tools/compiler_assignments.json).
#include "ctx.h"
#include "zako.h"
#include "player.h"
#include "game.h"
#include "zakoshots.h"
#include "roomobj.h"
#include "roommodel.h"

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

typedef struct {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Range;

typedef struct {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Unk8013DA9C_Sub;

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Unk88 {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Unk88;

typedef struct AnimEntry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} AnimEntry;

typedef struct Sub8013 {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Sub8013;

typedef struct SubStruct {
    u8 pad0[0x14];
    u16 anim5Start;                     // animTable[5].start
} SubStruct;

typedef struct Type38UpdatePlayer {
    char pad0[0x24]; // 0x00
    u16 unk24; // 0x24
    u16 unk26; // 0x26
    u16 unk28; // 0x28
    u16 unk2A; // 0x2A
    u16 unk2C; // 0x2C
} Type38UpdatePlayer;

typedef struct Unk60 {
    u8 unk0[6];
    s16 unk6;
} Unk60;

// dst is the shot target D_80141380_type26ShotModel, not a Zako slot
typedef struct Unk8013F2EC {
    u8 unk00[0x24];
    s32 posX;                           // 0x24 Zako.posX
    s32 posY;                           // 0x28 Zako.posY
    s32 posZ;                           // 0x2C Zako.posZ
    u8 unk30[0x2C];
    s16 animFrame;                      // 0x5C Zako.animFrame
    s16 unk5E;
    Unk60 dir;                          // 0x60 Zako.dir (SVECTOR facing)
} Unk8013F2EC;

typedef struct Foo {
    char unk00[0x14];
    s32 boneMats;                       // 0x14 MATRIX * per bone (Zako.boneMats)
    char unk18[0x70 - 0x18];
} Foo;

typedef struct Ent {
    u8 pad0[0x24];
    u16 posX;                           // 0x24 Zako.posX (low half)
    u16 unk26;
    u16 posY;                           // 0x28 Zako.posY (low half)
    u16 unk2A;
    u16 posZ;                           // 0x2C Zako.posZ (low half)
    u8 pad2E[0xAC - 0x2E];
    s16 heading;                        // 0xAC Zako.heading
    u8 padAE[0xCB - 0xAE];
    u8 slot;                            // 0xCB Zako.slot (own index in D_800E6A20_zako)
} Ent;

typedef struct {
    s16 x;                              // ZakoType26Shot.x
    s16 y;                              // ZakoType26Shot.y
    s16 z;                              // ZakoType26Shot.z
} Unk8013F618;

typedef struct ShotTarget {
    u8 pad0[0x24];
    s32 posX;                           // 0x24 model position (Zako.posX)
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 pad30[0x30];
    SVECTOR dir;                        // 0x60 facing (Zako.dir): the shot's velocity, normalised by VectorNormalSS
} ShotTarget;

typedef struct Sub {
    char pad0[4]; // 0x00
    u16 anim1Start;                     // animTable[1].start
} Sub;

typedef struct Anim {
    u16 start,end;
} Anim;

typedef struct Ctrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 delayFrames;                    // state 1 (stood on) lasts delayFrames + 1 frames before the drop
    s16 fallAccel;                      // added to the fall speed (unk6) per frame
    s16 fallEndSpeed;                   // state 2 ends once the per-frame drop unk6 (added to y each frame) passes this: collision off (flags bit 15), y back to baseY, model areaMask 0
    s16 resetDist;                      // the floor re-arms (state 0) once the player is farther than this from it (SquareRoot0 of the squared 3D distance)
} Ctrl;

typedef struct Struct80140968 {
    s16 unk0; // 0x00
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4; // 0x04
    s16 timer;                          // 0x06 frame counter
    s16 x;                              // 0x08 base position (Update Ent.x/y/z: effects, SE position, hit test); not read here
    s16 y;                              // 0x0A (Update Ent.y); not read here
    s16 z;                              // 0x0C (Update Ent.z); not read here
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    s16 loopSE;                         // Sound_PlayLooped handle of the SE 0xB2 loop (-1 = none)
    s16 waitFrames;                     // frames state 0 lasts (state 1 once timer passes it); random 0-7 x 30, re-rolled when state 3 ends
} Struct80140968;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;
    s16 x;
    s16 y;
    s16 z;
    s16 unkE;
    s16 unk10;
    s16 loopSE;                         // Sound_PlayLooped handle of the SE 0xB2 loop
    s16 waitFrames;                     // frames state 0 lasts (state 1 once timer passes it); random 0-7 x 30, re-rolled when state 3 ends
} GeyserUpdateEnt;

typedef struct {
    s32 x;                              // CollisionShape.x
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    SVECTOR unk18;                      // the unit vector from the geyser base to Spike (:90-96); nothing reads it during the eruption, which pushes Spike without it, so it looks write-only (seen in PCSX-Redux, in-game tests round 14) (CollisionShape.dir)
    s16 radius;                         // CollisionShape.radius
    s16 unk22;
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Obj;

extern u16 D_800AE9D0_rand1;
extern u8 D_800B1D08_ringTemplate1[];
extern Player D_800EC2A0_player;
extern u8 D_80141164_type09CrashChunks[];
extern u8 D_800B1DB0_ringTemplate3[];
extern Game D_800EC410_game;
extern u16 D_800AE9D2_rand2;
extern u16 D_800EC2FE_playerState;
extern u8 D_800B4E48_playerBodyPoint[];
extern u8 D_80141158_type09HitChunks[];
extern u8 D_800B1CB4_ringTemplates[];
extern u8 D_80141150_type09HeadStarEffect[];
extern u32 D_8014117C_type38LandRings;
extern u8 D_80141380_type26ShotModel[];
extern s32 D_800E7DC0_projVerts;
extern ZakoType26Shot D_801412E0_type26Shots[];
extern s16 D_800EC2F8_playerFloorObj;
extern RoomModel *D_800B4E24_roomModels;

extern void Effect_Spawn_80069918(int, SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, u8 *, int, int, SVECTOR *);
extern s32 Math_AngleXZ_80046360(s32 x, s32 y);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Sound_PlaySE_800878D0(s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern int abs(int);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void Zako_AddHitSphereAttack800_8005838C(Zako *, SVECTOR *, s32, s32);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Effect_SpawnChunks_80070310(SVECTOR *, u8 *);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void memset(SVECTOR *, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);
extern s32 Zako_IsSpikeInBoxXZ_80057084(Zako *, s32);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern void Zako_WalkToXZ_80055AC0(Zako *, s16, s16, s32);
extern s32 Math_InSquareXZ_80056E9C(s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Effect_SpawnFrom_8006974C(s32, Vec3s *, void *, s32);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 Zako_UpdateLeap_800572EC(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Shadow_Draw_8001F624(VECTOR *, s32, s32, s32);
extern void Zako_GetAnimTable_800520C8(Unk8013F2EC *, void *);
extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void ScaleMatrix(s32, void *);
extern void Model_PoseBones_800157A0(void *, s32);
extern void Model_ProjectVerts_80016A80(void *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, void *);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s16, s16, s16, s32, s32);
extern void Zako_SpawnEffect_80057524(int a, int b, int c, int d, int e);
extern void Zako_SpawnHitEffect_800573C0(Zako *, int, int, int);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_FleePlayer_80055C9C(Zako*,s32);
extern void Zako_WalkSnap_80055480(Zako*);
extern void Zako_EnableCollision_80051DEC(Zako*);
extern void Zako_SetRandomDir_80055D48(Zako*,s32,s32);
extern s32 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void Zako_MoveAboveGround_80056400(Zako *, s32);
extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_PlayCycleSE_80054240(Zako *);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern u32 SquareRoot0(s32);
extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);
extern void Sound_StopSE_80088144(s32, s32);
extern Obj *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Obj *, s32);

// ---- Zako type 0x09 -------------------------------------------------------

void ZakoAI_Type09_HitEffect_8013D000(Zako *e, s32 dx, s32 dy, s32 dz) {
    SVECTOR pos;
    SVECTOR rot;
    s32 i;

    pos.vx = e->posX + dx;
    pos.vy = e->posY + dy;
    pos.vz = e->posZ + dz;
    Effect_Spawn_80069918(0x113, &pos);

    for (i = 0; i < 3; i++) {
        rot.vx = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 4) & 0xFF0;
        rot.vy = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 4) & 0xFF0;
        rot.vz = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 4) & 0xFF0;
        Effect_SpawnRings_800702E4(&pos, D_800B1D08_ringTemplate1, 1, i * 2, &rot);
    }
}

s32 ZakoAI_Type09_CheckHit_8013D100(Zako *o) {
    if ((o->contact >> 28) != 0xB) {
        return 0;
    }

    o->state = 6;
    o->anim = 6;
    o->animFrame = o->animTable[0xC];
    o->velY = -0x78;
    o->flags.w &= ~0x10000;
    o->unkA8 = 0xF0;
    o->orbitAngle = Math_AngleXZ_80046360(o->posX - D_800EC2A0_player.posX, o->posZ - D_800EC2A0_player.posZ) % 0x1000;
    o->heading = (o->orbitAngle + 0x800) % 0x1000;
    o->dir.vx = rcos(o->heading);
    o->dir.vz = rsin(o->heading);
    o->turnLeft = 0;
    ZakoAI_Type09_HitEffect_8013D000(o, 0, -200, 0);
    Obj_PlaySE_80055424(o, 0xB4);
    Sound_PlaySE_800878D0(0x5F);
    Sound_PlaySE_800878D0(0x15);
    return 1;
}

int ZakoAI_Type09_GroundStepAhead_8013D230(Zako *actor)
{
    int x = (rcos(actor->orbitAngle) * 200) >> 12;
    int z = (rsin(actor->orbitAngle) * 200) >> 12;
    short height = ((short (*)(Zako *, short, short, short))Zako_GetGroundY_80056C78)(actor, actor->velX + x, 0, actor->velZ + z);
    if (abs(actor->homeY - height) > 200) {
        actor->velX = 0;
        actor->velZ = 0;
        return 1;
    }

    return 0;
}

// declared void, but GroundStepAhead's v0 passes through and SpinSlide tests it
void ZakoAI_Type09_Slide_8013D2FC(Zako *z, s16 ramp, s32 reverse) {
    Zako_StepSpeedRamp_80056DE4(z, 0, 0, ramp);
    z->velX = (s16) ((rcos(z->orbitAngle) * ((s32) ((u16)z->unkA8 << 0x10) >> 0x13)) >> 0xC);
    z->velZ = (s16) ((rsin(z->orbitAngle) * ((s32) ((u16)z->unkA8 << 0x10) >> 0x13)) >> 0xC);

    if (reverse != 0) {
        z->velX = z->velX * -1;
        z->velZ = z->velZ * -1;
    }

    ZakoAI_Type09_GroundStepAhead_8013D230(z);
}

s32 ZakoAI_Type09_SpinSlide_8013D3B4(Zako *z) {
    s32 blocked;
    s32 newHeading;
    s32 target;
    s32 diff;

    if ((z->flags.h[1] & 1) == 0) {
        blocked = (((s32 (*)(Zako *, s32, s32))ZakoAI_Type09_Slide_8013D2FC)(z, -1, 0) != 0) * 2;
    } else {
        blocked = 1;
        z->velX = 0;
        z->velZ = 0;
    }

    if (Zako_IsOutsideArea_80055390(z, 0) != 0) {
        blocked = 1;
    }

    if (blocked == 0) {
        Obj_ApplyVelocity_80055510(z);
    }

    newHeading = (z->heading + 0x16) % 0x1000;
    target = z->orbitAngle - 0x1000;
    diff = newHeading - target;
    if ((u32) (((diff + 0x800) % 0x1000) - 0x2AA) >= 0xAACU) {
        z->heading = newHeading;
        z->dir.vx = rcos((s16) newHeading);
        z->dir.vz = rsin(z->heading);
    }

    return blocked;
}

void ZakoAI_Type09_Skid_8013D4B8(Zako *z) {
    if (!(z->flags.h[1] & 1)) {
        if (z->anim == 0x10) {
            ZakoAI_Type09_Slide_8013D2FC(z, -5, 0);
        } else {
            ZakoAI_Type09_Slide_8013D2FC(z, -0xA, 1);
        }

        Obj_ApplyVelocity_80055510(z);
    }
}

s32 ZakoAI_Type09_PlayerOutOfRange_8013D520(Zako *z) {
    s32 dx;
    s32 dz;
    s32 r;

    dx = D_800EC2A0_player.posX - z->homeX;
    dz = D_800EC2A0_player.posZ - z->homeZ;
    r = z->searchRadius + 0xC8;
    return (r * r) < ((dx * dx) + (dz * dz));
}

void ZakoAI_Type09_CheckReturnHome_8013D578(Zako *z) {
    if (ZakoAI_Type09_PlayerOutOfRange_8013D520(z) != 0) {
        z->state = 0xB;
        z->anim = 0;
        z->animFrame = *z->animTable;
    }
}

void ZakoAI_Type09_SlideUntilCrash_8013D5BC(Zako *e) {
    SVECTOR pos;
    SVECTOR p2;
    s32 i;

    if (ZakoAI_Type09_SpinSlide_8013D3B4(e) == 0) {
        return;
    }

    e->radius = 1;
    pos.vx = e->posX;
    pos.vy = e->posY - e->height / 2;
    pos.vz = e->posZ;
    Zako_AddHitSphereAttack800_8005838C(e, &pos, 0x12C, 0x204);
    Zako_ShakeCamera_800553EC(e, 2);
    Pad_Vibrate_8001418C(1, 0xF0, 5);
    Sound_PlaySE_800878D0(0x80);
    Sound_PlaySE_800878D0(0x79);

    for (i = 0; i < 0x20; i++) {
        p2.vx = pos.vx + ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x80) * 2;
        p2.vy = pos.vy + ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x80);
        p2.vz = pos.vz + ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x80) * 2;
        Effect_Spawn_80069918(6, &p2);
    }

    Effect_SpawnRings_800702E4(&pos, D_800B1DB0_ringTemplate3, 1, 0, (SVECTOR *)&e->dir.vx);
    Effect_SpawnChunks_80070310(&pos, D_80141164_type09CrashChunks);
    Effect_SpawnChunks_80070310(&pos, D_80141164_type09CrashChunks + 0xC);
    e->state = 8;
    e->anim = 8;
    e->animFrame = e->animTable[0x10];
    e->unkA8 = 0x118;
    e->flags.w &= ~0x10000;
    e->velZ = 0;
    e->velY = 0;
    e->velX = 0;
}

void ZakoAI_Type09_MouthPuff_8013D7AC(Zako *o, SVECTOR *pos) {
    SVECTOR v;
    s32 n;
    s16 t;

    if (o->anim == 2) {
        n = 15;
    } else if (o->anim == 4) {
        n = 60;
    } else {
        n = 30;
    }

    if (D_800EC410_game.frame % n < 5) {
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        t = pos->vx + ((o->dir.vx * 75) >> 11) - 10;
        v.vx = t + (((u32)(D_800AE9D2_rand2 >> 8) * 5) >> 6);
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        v.vy = (((u32)(D_800AE9D2_rand2 >> 8) * 5) >> 6) + 40 + pos->vy;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        t = pos->vz + ((o->dir.vz * 75) >> 11) - 10;
        v.vz = t + (((u32)(D_800AE9D2_rand2 >> 8) * 5) >> 6);
        Effect_Spawn_80069918(4, &v);
    }
}

void ZakoAI_Type09_SelectModel_8013D904(Zako *e) {
    s32 anim;

    if (e->anim == 4) {
        anim = 0x9D;
    } else if ((e->anim == 0xA) && ((D_800EC410_game.frame % 6) < 3) &&
               ((*(u16 *)((u8 *)e->animTable + e->anim * 4) + 0x14) < e->animFrame)) {
        anim = 0x9D;
    } else if ((e->anim == 6) || (e->anim == 0xC) || (e->anim == 8)) {
        anim = 0x9E;
    } else {
        anim = 9;
    }

    if (anim != e->unkDD) {
        Zako_SetTypeModel_80052058(e, anim);
        e->unkDD = anim;
    }
}

void ZakoAI_Type09_FinishOrRewindToAnim_8013D9EC(Zako *z, s32 nextAnim) {
    s32 len = ((Range *)z->animTable)[z->anim].end - ((Range *)z->animTable)[z->anim].start;
    s32 cur = z->animFrame;
    s32 elapsed = cur - ((Range *)z->animTable)[z->anim].start;

    if (len / 2 < elapsed) {
        z->animFrame = cur + 2;
        if (z->animFrame >= ((Range *)z->animTable)[z->anim].end) {
            z->anim = nextAnim;
            z->animFrame = ((Range *)z->animTable)[z->anim].start;
        }
    } else if (((Range *)z->animTable)[z->anim].start >= cur - 3) {
        z->anim = nextAnim;
        z->animFrame = ((Range *)z->animTable)[z->anim].start;
    } else {
        z->animFrame = cur - 3;
    }
}

s32 ZakoAI_Type09_CheckAttack_8013DA9C(Zako *z) {
    if (Zako_SeesPlayer_800567D8(z, 0x5A, 0xB50, 0x300) != 0) {
        z->state = 5;

        if (z->animFrame == ((Unk8013DA9C_Sub *)z->animTable)[z->anim].end) {
            z->anim = 3;
            z->animFrame = ((Unk8013DA9C_Sub *)z->animTable)[3].start;
        }

        z->turnLeft = 0;
        Obj_PlaySE_80055424(z, 0xB4);
        return 1;
    }

    return 0;
}

void ZakoAI_Type09_Knockback_8013DB2C(Zako *z) {
    SVECTOR pos;
    SVECTOR v;
    s32 x;
    s32 y;
    s32 limit;
    s32 dz;
    s32 dx;
    s32 vz;
    s32 vx;

    Zako_StepSpeedRamp_80056DE4(z, 0, 0, -1);
    vx = (rcos(z->orbitAngle) * ((s16)z->unkA8 >> 3)) >> 12;
    vz = (rsin(z->orbitAngle) * ((s16)z->unkA8 >> 3)) >> 12;
    x = z->posX + vx;
    dx = x - z->homeX;
    dz = (z->posZ + vz) - z->homeZ;
    if (((dx * dx) + (dz * dz)) < (z->areaRadius * z->areaRadius)) {
        z->posX = x;
        z->posZ = z->posZ + vz;
        memset(&v, 0, 8);
        v.vx = z->posX;
        v.vy = z->posY;
        v.vz = z->posZ;
        pos = v;
        Effect_Spawn_80069918(9, &pos);
    }

    limit = z->homeY;
    y = z->posY + ((s16)z->velY >> 3);
    z->posY = y;
    z->velY = z->velY + 0xE;

    if (limit < y) {
        z->unkA8 = 0x140;
        z->posY = limit;
        z->velZ = 0;
        z->velY = 0;
        z->velX = 0;
        z->state = 7;
        z->flags.w = z->flags.w & 0xFFFEFFFF;
        Obj_PlaySE_80055424(z, 0x2B);

        if (z->anim != 7) {
            z->anim = 7;
            z->animFrame = *(u16 *)((u8 *)z->animTable + z->anim * 4);
        }
    }
}

void ZakoAI_Type09_FootstepShake_8013DD04(Zako *z, s32 frameA, s32 frameB) {
    s32 frame;

    frame = z->animFrame - z->animTable[z->anim * 2];
    if ((frame == frameA) || (frame == frameB)) {
        Obj_PlaySE_80055424(z, 0x43);
        Camera_Shake_80048A20(0);
    }
}

void ZakoAI_Type09_Init_8013DD5C(Zako *obj) {
    obj->turnSpeed = 0x16;
    obj->attack = 1;
    obj->collFlags = -0x3DFD;
    obj->size = 7;
    obj->radius = 0x118;
    obj->life = 3;
    obj->shadowSize = 400;
    obj->unkDD = 0xFF;
    obj->height = 400;
    obj->velZ = 0;
    obj->velY = 0;
    obj->velX = 0;
    obj->heading = 0;
    obj->flags.w &= ~0x1000;
    obj->dir.vx = rcos(0);
    obj->dir.vz = rsin(obj->heading);

    if (obj->pathLen != 0) {
        Zako_WarpToPathPoint_80058658(obj, 0);
        Zako_FacePathPoint_8005868C(obj, 1);
    }

    obj->flags.w |= 0x2000;
    obj->attach0 = Zako_AllocAttachPoint_80057160(obj, 9, 0);
    obj->loopSE = -1;
    obj->anim = 4;
    obj->animFrame = obj->animTable[8];
}

// Lead, not proof: room 0x23's letter (message 28, PAL .bin 0x2A62AA / 0x2A62DE) says an ice column breaks if
// something heavy is launched into it. Room 0x23 has three type 0x09 (zako slots 0-2 in build/runtime/room-23.state); its
// five Breakables (objects 0x12-0x16, 0x400 tall) have unk8[0] = 1, so only contact codes (& 0xFF00) == 0x800
// break them, and the crash sphere of ZakoAI_Type09_SlideUntilCrash_8013D5BC (Zako_AddHitSphereAttack800_8005838C) is attack 0x800.
// It waits with a loop SE (0x70B3) until Spike is inside its area box, then chases him; state 5 swings a hit sphere ahead of it on anim 3 frames 24 and 37. A hit puts it into knockback (state 6), then SlideUntilCrash (state 7) until the ground 200 units ahead differs from homeY by more than 200 (a step up or a drop) or it leaves its area. Nothing in this module sets state 12, so 12, 13 and 17 (a 120-frame down time that resets life to 3) are not reached from here. In the punch state, a kind-6 contact on frames 25 and 38 (outside player states 0x1D0-0x210) spawns chunks, effect 0x112 and rings at D_800B4E48_playerBodyPoint.
void ZakoAI_Type09_Update_8013DE5C(Zako *z) {
    Vec3s v;
    s32 frame;
    s32 phase;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type09_Init_8013DD5C(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->anim == 2) {
        z->turnSpeed = 0x2D;
    } else {
        z->turnSpeed = 0x16;
    }

    ZakoAI_Type09_MouthPuff_8013D7AC(z, (SVECTOR *)z->attach0);

    switch (z->state) {
    case 1:
        if (z->loopSE == -1) {
            z->loopSE = Sound_AddLoopEntry_8008850C(0x70B3, 0x1000, &z->posX);
        }

        if (Zako_IsSpikeInBoxXZ_80057084(z, z->areaRadius) != 0) {
            z->state = 2;
            z->anim = 5;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;

            if (z->loopSE != -1) {
                Sound_FreeLoopSlot_800881F8(z->loopSE);
            }

            z->loopSE = -1;
            Obj_PlaySE_80055424(z, 0xB4);
        }
        break;
    case 2:
        z->animFrame++;
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 3:
        ZakoAI_Type09_FootstepShake_8013DD04(z, 0x10, 0x38);
        Zako_ChasePlayer_80055C20(z, 5);
        Obj_ApplyVelocity_80055510(z);

        if (ZakoAI_Type09_CheckAttack_8013DA9C(z) == 0 && ZakoAI_Type09_CheckHit_8013D100(z) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (Zako_IsSpikeInBoxXZ_80057084(z, 0x600) != 0) {
                z->state = 18;
                z->anim = 15;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            }

            ZakoAI_Type09_CheckReturnHome_8013D578(z);
        }
        break;
    case 18:
        Zako_ChasePlayer_80055C20(z, 5);
        Obj_ApplyVelocity_80055510(z);

        if (ZakoAI_Type09_CheckAttack_8013DA9C(z) == 0 && ZakoAI_Type09_CheckHit_8013D100(z) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 4;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 4:
        ZakoAI_Type09_FootstepShake_8013DD04(z, 9, 0x10);
        Zako_ChasePlayer_80055C20(z, 0x1E);
        Obj_ApplyVelocity_80055510(z);
        ZakoAI_Type09_CheckAttack_8013DA9C(z);
        ZakoAI_Type09_CheckHit_8013D100(z);
        ZakoAI_Type09_CheckReturnHome_8013D578(z);
        break;
    case 5:
        Zako_TurnToPlayer_8005698C(z);

        if (ZakoAI_Type09_CheckHit_8013D100(z) == 0) {
            if (z->anim != 3) {
                ZakoAI_Type09_FinishOrRewindToAnim_8013D9EC(z, 3);
            } else {
                frame = z->animFrame - ((Entry *)z->animTable)[z->anim].start;
                if (frame == 20 || frame == 33) {
                    Obj_PlaySE_80055424(z, 0x6D);
                }

                if (frame == 24 || frame == 37) {
                    ((void (*)(Zako *, s32, s16, s16, s16, s32, s32))Zako_AddHitSphereNear_80058240)(z, 200, z->posX + ((z->dir.vx * 125) >> 10), z->posY - z->height / 2,
                                  z->posZ + ((z->dir.vz * 125) >> 10), z->attack, z->collFlags);
                }

                if ((frame == 25 || frame == 38) && (z->contact >> 28) == 6 && (D_800EC2FE_playerState < 0x1D0 || D_800EC2FE_playerState > 0x210)) {
                    Effect_SpawnChunks_80070310((SVECTOR *)D_800B4E48_playerBodyPoint, (u8 *)D_80141158_type09HitChunks);
                    Effect_Spawn_80069918(0x112, (SVECTOR *)D_800B4E48_playerBodyPoint);
                    Effect_SpawnRings_800702E4((SVECTOR *)D_800B4E48_playerBodyPoint, (u8 *)D_800B1CB4_ringTemplates, 1, 0, (SVECTOR *)&z->dir);
                }

                if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
                    z->state = 14;
                    z->anim = 1;
                    z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                }
            }
        }
        break;
    case 14:
        if (ZakoAI_Type09_CheckHit_8013D100(z) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 6:
        if (z->animFrame == ((Entry *)z->animTable)[z->anim].end && z->anim != 7) {
            z->anim = 7;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }

        ZakoAI_Type09_Knockback_8013DB2C(z);
        break;
    case 7:
        ZakoAI_Type09_SlideUntilCrash_8013D5BC(z);
        break;
    case 8:
        ZakoAI_Type09_Skid_8013D4B8(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->radius = 0x118;
            z->state = 9;
            z->anim = 10;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 9:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 10;
            z->anim = 9;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 10:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 11:
        if (z->anim == 0) {
            ZakoAI_Type09_FootstepShake_8013DD04(z, 0x10, 0x38);

            if (ZakoAI_Type09_PlayerOutOfRange_8013D520(z) == 0) {
                z->state = 18;
                z->anim = 15;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            } else {
                Zako_WalkToXZ_80055AC0(z, z->homeX, z->homeZ, 5);
            }
        } else {
            Zako_WalkToXZ_80055AC0(z, z->homeX, z->homeZ, 0x1E);
        }

        Obj_ApplyVelocity_80055510(z);

        if (Math_InSquareXZ_80056E9C(z->homeX - z->posX, z->homeZ - z->posZ, 200) != 0) {
            z->state = 20;
        }

        ZakoAI_Type09_CheckHit_8013D100(z);
        break;
    case 20:
        Obj_ApplyVelocity_80055510(z);
        ZakoAI_Type09_CheckHit_8013D100(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (ZakoAI_Type09_PlayerOutOfRange_8013D520(z) != 0) {
                z->state = 19;
                z->anim = 5;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                z->animFrame = ((Entry *)z->animTable)[z->anim].end - 1;
            } else {
                z->state = 3;
                z->anim = 0;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            }
        }
        break;
    case 19:
        z->animFrame -= 2;
        if (z->animFrame <= ((Entry *)z->animTable)[z->anim].start) {
            z->state = 1;
            z->anim = 4;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 12:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->radius = 0x118;
            z->state = 13;
            z->anim = 12;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            Obj_Countdown_800558AC(z, 0x78);
        }
        break;
    case 13:
        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 17;
            z->anim = 13;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            z->life = 3;
            Obj_PlaySE_80055424(z, 0xB4);
        }
        break;
    case 17:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 9;
            z->anim = 10;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    }

    ZakoAI_Type09_SelectModel_8013D904(z);

    if (z->anim == 12 || z->anim == 8) {
        phase = D_800EC410_game.frame & 3;
        v.x = z->posX + z->dir.vx / 16;
        v.y = z->posY - 0x1B8;
        v.z = z->posZ + z->dir.vz / 16;

        if (phase == 0) {
            Effect_SpawnFrom_8006974C(200, &v, D_80141150_type09HeadStarEffect, 0);
        } else if (phase == 2) {
            Effect_SpawnFrom_8006974C(201, &v, D_80141150_type09HeadStarEffect, 0);
        }
    }
}

// ---- Zako type 0x38 -------------------------------------------------------

void ZakoAI_Type38_Leap_8013E7B8(Zako *z) {
    s32 speed;

    z->velY = (s16) (-(z->unkA8 + 7) * 11);

    if (z->unkA8 != 0) {
        speed = Vec_Length_80046638(D_800EC2A0_player.posX - z->posX, 0, D_800EC2A0_player.posZ - z->posZ) / 22;
    } else {
        speed = 0x11;
    }

    z->turnLeft = 0;
    z->unkDD = 0;
    z->flags.w = (z->flags.w | 0x400) & ~0x20;
    z->velX = (s16) ((z->dir.vx * speed) >> 12);
    z->velZ = (s16) ((z->dir.vz * speed) >> 12);
    Obj_PlaySE_80055424(z, 0x68);
}

void ZakoAI_Type38_AddHitSphere_8013E8A4(Zako *z) {
    z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xAA, (s16)z->posX, (s16) (z->rootTrans[1] - 0x78), (s16)z->posZ, 1, 0x202);
}

void ZakoAI_Type38_LandEffect_8013E8FC(Zako *z) {
    s16 pos[3];

    if (z->anim == 3) {
        if (z->animFrame == ((Unk88 *)z->animTable)[z->anim].start + 0x1F) {
            pos[0] = z->posX;
            pos[1] = Zako_GetGroundY_80056C78(z, 0, 0, 0);
            pos[2] = z->posZ;
            Effect_SpawnRings_800702E4((SVECTOR *)pos, (u8 *)&D_8014117C_type38LandRings, 1, 0, (SVECTOR *)0);
            Obj_PlaySE_80055424(z, 0x4B);
        }
    }
}

s32 ZakoAI_Type38_OnGround_8013E998(Zako *z) {
    return ((u32)((u32)z->animFrame - ((AnimEntry *)z->animTable)[z->anim].start - 9) < 0x17U) ^ 1;
}

// declared void, but Player_WithinXZ's v0 passes through and Hop / SnapHome test it
void ZakoAI_Type38_PlayerNearHome_8013E9C8(Zako *z) {
    Player_WithinXZ_80057114(z->homeX, z->homeZ, z->areaRadius);
}

s32 ZakoAI_Type38_AtHome_8013E9F8(Zako *z) {
    s32 dx;
    s32 dz;

    dx = z->homeX - z->posX;
    dz = z->homeZ - z->posZ;
    return ((dx * dx) + (dz * dz)) < 0x121;
}

void ZakoAI_Type38_SnapHome_8013EA34(Zako *z) {
    if (((s32 (*)(Zako *))ZakoAI_Type38_PlayerNearHome_8013E9C8)(z) == 0) {
        if (ZakoAI_Type38_AtHome_8013E9F8(z) != 0) {
            z->velZ = 0;
            z->velX = 0;
            z->posX = z->homeX;
            z->posZ = z->homeZ;
        }
    }
}

void ZakoAI_Type38_Hop_8013EA88(Zako *z) {
    if (ZakoAI_Type38_OnGround_8013E998(z) != 0) {
        if (((s32 (*)(Zako *))ZakoAI_Type38_PlayerNearHome_8013E9C8)(z) != 0) {
            Zako_TurnToPlayer_8005698C(z);
            z->unkA8 = 1;
        } else {
            Obj_TurnToward_8005687C(z, (s16)(z->homeX - z->posX), (s16)(z->homeZ - z->posZ), 0, z->turnSpeed);
            z->unkA8 = 0;

            if (ZakoAI_Type38_AtHome_8013E9F8(z) != 0) {
                z->state = 5;
                z->anim = 4;
                z->animFrame = ((Sub8013 *)z->animTable)[4].start;
            }
        }

        if (z->animFrame == ((Sub8013 *)z->animTable)[z->anim].start + 8) {
            ZakoAI_Type38_Leap_8013E7B8(z);
        }
    } else {
        z->velY = z->velY + z->unkA8;
        ZakoAI_Type38_SnapHome_8013EA34(z);

        if (z->unkDD == 0) {
            if (Zako_UpdateLeap_800572EC(z) != 0) {
                z->unkDD = 1;
            }
        }
    }

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        z->state = 4;
        Obj_Countdown_800558AC(z, 0x1E);
        return;
    }

    ZakoAI_Type38_AddHitSphere_8013E8A4(z);
}

void ZakoAI_Type38_Flee_8013EBE8(s32 z) {
    if (((int (*)())ZakoAI_Type38_OnGround_8013E998)() != 0) { // called without z: a0 still holds it
        Zako_RunFromPlayer_80056148(z, 0x11);
        return;
    }

    Zako_WalkSnap_80055480((Zako*)z);
}

void ZakoAI_Type38_UpdateHeight_8013EC2C(Zako *z) {
    if ((z->flags.w >> 2) & 1) {
        z->height = 0xF0;
        return;
    }

    z->height = ((z->posY - z->rootTrans[1]) + 0x78) * 2;
}

void ZakoAI_Type38_CheckHit_8013EC6C(Zako *z) {
    if ((z->state != 1) && ((z->contact >> 0x1C) == 0xB)) {
        z->prevAnim = 3;
        z->anim = 5;
        z->animFrame = ((SubStruct *)z->animTable)->anim5Start;
        Zako_TakeHit_80052600(z);
        Zako_PlayHitEffect_80052884(z);
    }
}

void ZakoAI_Type38_Update_8013ECD4(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        z->turnSpeed = 0x5B;
        z->shadowSize = 0x64;
        z->radius = 0x64;
        z->collFlags = -0x4000;
        z->life = 0xC;
        z->weight = 7;
        z->size = 6;
        z->drops = 1;
        z->unkDD = 1;
        z->anim = 0;
        z->unkA8 = 0;
        z->flags.w &= ~0x1000;
        z->animFrame = ((Entry *)z->animTable)[0].start;
        Obj_Countdown_800558AC(z, RND() >> 9);
        z->flags.w |= 8;
    }

    ZakoAI_Type38_UpdateHeight_8013EC2C(z);
    Zako_EmptyStub_80058154(z, z->radius);

    if ((z->flags.w >> 20) & 1) {
        z->flags.w &= ~0x100000;
        z->state = 3;
    }

    switch (z->state) {
    case 1:
        if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->searchRadius) != 0) {
            z->state = 2;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[2].start;
        }

        if (Obj_Countdown_800558AC(z, -1) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (z->anim == 0) {
                z->anim = 1;
                z->animFrame = ((Entry *)z->animTable)[1].start;
            } else {
                z->anim = 0;
                z->animFrame = ((Entry *)z->animTable)[0].start;
                Obj_Countdown_800558AC(z, (RND() >> 9) + 10);
            }
        }
        break;
    case 2:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 3;
            z->animFrame = ((Entry *)z->animTable)[3].start;
        }
        break;
    case 3:
        ZakoAI_Type38_Hop_8013EA88(z);
        break;
    case 4:
        ZakoAI_Type38_Flee_8013EBE8((s32)z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 3;
        }
        break;
    case 5:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 1;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[0].start;
            Obj_Countdown_800558AC(z, RND() >> 9);
        }
        break;
    }

    ZakoAI_Type38_LandEffect_8013E8FC(z);
    ZakoAI_Type38_CheckHit_8013EC6C(z);
}

// ---- Zako type 0x59 -------------------------------------------------------

// Nothing is drawn for the zako itself here: unless flags bit 2 is set it only adds a hit sphere (radius 0x78) and draws a
// shadow, both circling it at 797 units with the angle taken from its anim frame.
void ZakoAI_Type59_Update_8013EFBC(Zako *obj) {
    VECTOR v;
    Entry *e;
    s32 a;
    s32 s;
    s32 c;
    s32 t;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x3C;
        obj->turnSpeed = 0x5B;
        obj->radius = 100;
        obj->collFlags = -0x3EFF;
        obj->attack = 0;
        obj->posY = obj->homeY - 0xD7;
        obj->flags.w |= 0x200;
        obj->anim = 0;
        obj->flags.w &= ~0x1000;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        // this handler also serves other types: only 0x59..0x5B set flags bit 19 and start mid-anim
        if ((u8)(obj->type - 0x59) < 3) {
            obj->flags.w |= 0x80000;
            obj->animFrame = (((Entry *)obj->animTable)[obj->anim].start + ((Entry *)obj->animTable)[obj->anim].end) >> 1;
        } else {
            obj->flags.w &= ~0x80000;
        }

        Obj_Countdown_800558AC(obj, 0);
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if (obj->countdown != 0) {
        obj->countdown--;
    } else {
        Obj_Countdown_800558AC(obj, 0x16);

        if (Player_WithinXZ_80057114(obj->homeX, obj->homeZ, 0x800) != 0) {
            Obj_PlaySE_80055424(obj, 0x81);
        }
    }

    if ((obj->flags.w >> 19) & 1) {
        t = obj->animFrame - 2;
        if (t < obj->animTable[obj->anim * 2]) {
            s32 d = obj->animTable[obj->anim * 2] - t;
            s32 n = obj->animTable[obj->anim * 2 + 1] + 1;
            t = n - d;
        }

        obj->animFrame = t;
    }

    if (!((obj->flags.w >> 2) & 1)) {
        a = ((obj->animFrame - obj->animTable[obj->anim * 2]) << 12) / (obj->animTable[obj->anim * 2 + 1] - obj->animTable[obj->anim * 2] + 1);
        a = (a + 0x5FA) % 4096;
        s = (rcos(a) * 797) >> 12;
        c = (rsin(a) * 797) >> 12;
        ((s32 (*)(Zako *, s32, s16, s16, s16, s32, s32))Zako_AddHitSphereNear_80058240)(obj, 0x78, obj->posX + s, obj->posY, obj->posZ + c, 1, 0x203);
        v.vx = obj->posX + s;
        v.vy = obj->posY;
        v.vz = obj->posZ + c;
        Shadow_Draw_8001F624(&v, Ground_GetHeight_80043420(v.vx, v.vy, v.vz), 100, *(s32 *)0x1F8003FC);
    }
}

// ---- Zako type 0x26 -------------------------------------------------------

void ZakoAI_Type26_BindShotModel_8013F2EC(Zako *src, Unk8013F2EC *dst, void *asset) {
    Zako_SetTypeModel_80052058((Zako *)dst, (s32)asset);
    Zako_GetAnimTable_800520C8(dst, asset);
    dst->animFrame = 0;
    dst->dir.unk6 = 3;
    dst->dir = *(Unk60 *)&src->dir;
    dst->posX = src->posX;
    dst->posY = src->posY;
    dst->posZ = src->posZ;
}

void ZakoAI_Type26_DrawShot_8013F38C(s32 idx, s32 scale) {
    s32 scaleVec[3];
    Foo *model;
    s32 s;

    model = &((Foo *)&D_80141380_type26ShotModel)[idx];
    if (Obj_IsOffscreen_80051430((void *)((u8 *)model + 0x24), 0, 0) == 0) {
        s = scale << 8;
        scaleVec[2] = s;
        scaleVec[1] = s;
        scaleVec[0] = s;
        Matrix_FromDir_8001486C((void *)((u8 *)model + 0x60), model->boneMats);
        ScaleMatrix(model->boneMats, scaleVec);
        Model_PoseBones_800157A0(model, 3);
        Model_ProjectVerts_80016A80(model);
        Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, model);
    }
}

void ZakoAI_Type26_InitShots_8013F454(void *z) {
    s32 i;

    ZakoAI_Type26_BindShotModel_8013F2EC((Zako *)z, (Unk8013F2EC *)D_80141380_type26ShotModel, (void *)0x83);

    for (i = 7; i >= 0; i--) {
        D_801412E0_type26Shots[i].timer = 0;
    }
}

s32 ZakoAI_Type26_FindFreeShot_8013F49C(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_801412E0_type26Shots[i].timer == 0) {
            return i;
        }
    }

    return -1;
}

void ZakoAI_Type26_SpawnShot_8013F4D8(Ent *z, s32 height, s16 dist) {
    ZakoType26Shot *shot;
    s32 idx;
    s16 cosA;
    s16 sinA;

    idx = ZakoAI_Type26_FindFreeShot_8013F49C();
    if (idx != -1) {
        shot = &D_801412E0_type26Shots[idx];
        cosA = rcos(z->heading);
        sinA = rsin(z->heading);
        shot->x = z->posX + ((cosA * dist) >> 12);
        shot->y = z->posY - height;
        shot->z = z->posZ + ((sinA * dist) >> 12);
        shot->vx = cosA / 48;
        shot->vz = sinA / 48;
        shot->vy = -0x28;
        shot->timer = shot->timer + 1;
        shot->owner = (s8)z->slot;
        Obj_PlaySE_80055424((Zako *)z, 0x77);
    }
}

s32 ZakoAI_Type26_ShotInGround_8013F618(Unk8013F618 *shot) {
    return Ground_GetHeight_80043420(shot->x, shot->y, shot->z) < shot->y;
}

void ZakoAI_Type26_ShotTrailEffect_8013F654(Vec3s *shot) {
    Vec3s pos;

    pos.x = shot->x;
    pos.y = shot->y;
    pos.z = shot->z;
    Effect_Spawn_80069918(4, (SVECTOR *)&pos);
}

// D_800AF430_zakoHandlers[0] also holds 0x8013F694; that entry belongs to Dinosaur Valley (bns.033000), not to this helper.
void ZakoAI_Type26_ShotBurstEffect_8013F694(Vec3s *shot) {
    Vec3s pos;

    pos.x = shot->x;
    pos.y = shot->y;
    pos.z = shot->z;
    Effect_Spawn_80069918(0x102, (SVECTOR *)&pos);
}

void ZakoAI_Type26_UpdateShots_8013F6D4(Zako *self) {
    ZakoType26Shot *p;
    s32 i;
    s32 res;

    for (i = 7; i >= 0; i--) {
        p = &D_801412E0_type26Shots[i];
        if (p->timer != 0 && p->owner == self->slot) {
            p->timer++;
            p->vy += 4;
            ZakoAI_Type26_ShotTrailEffect_8013F654((Vec3s *)p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            res = Zako_PopHitResult_8005830C(self, 0);
            if (ZakoAI_Type26_ShotInGround_8013F618((Unk8013F618 *)p) != 0 || self->posY + 0x600 < p->y || res == 6) {
                p->timer = 0;
                ZakoAI_Type26_ShotBurstEffect_8013F694((Vec3s *)p);
                Obj_PlaySE_80055424(self, 0x4D);
            } else {
                ((ShotTarget *)&D_80141380_type26ShotModel)->posX = p->x;
                ((ShotTarget *)&D_80141380_type26ShotModel)->posY = p->y;
                ((ShotTarget *)&D_80141380_type26ShotModel)->posZ = p->z;
                ((ShotTarget *)&D_80141380_type26ShotModel)->dir.vx = p->vx;
                ((ShotTarget *)&D_80141380_type26ShotModel)->dir.vy = p->vy;
                ((ShotTarget *)&D_80141380_type26ShotModel)->dir.vz = p->vz;
                VectorNormalSS(&((ShotTarget *)&D_80141380_type26ShotModel)->dir, &((ShotTarget *)&D_80141380_type26ShotModel)->dir);
                ZakoAI_Type26_DrawShot_8013F38C(0, 3);
                self->hit[0] = Zako_AddHitSphere_8005815C(self, 0x1E, p->x, p->y, p->z, 1, 0x203);
            }
        }
    }
}

void ZakoAI_Type26_BurrowEffect_8013F89C(int z) {
    Zako_SpawnEffect_80057524(z, 0x106, 0, 0, 0);
}

void ZakoAI_Type26_CheckHit_8013F8C8(Zako *a) {
    if (((a->contact >> 0x1C) == 0xB) && !((a->flags.w >> 1) & 1)) {
        a->prevAnim = a->anim;
        a->anim = a->hitAnim;
        a->animFrame = ((Entry *)a->animTable)[a->anim].start;
        Zako_SpawnHitEffect_800573C0(a, 0, 0, 0);
        Zako_TakeHit_80052600(a);
        Zako_PlayHitEffect_80052884(a);
    }
}

void ZakoAI_Type26_Emerge_8013F958(Zako *z) {
    z->state = 3;
    z->anim = 1;
    z->animFrame = ((Sub *)z->animTable)->anim1Start;
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
    ZakoAI_Type26_BurrowEffect_8013F89C((int)z);
    Obj_TurnToward_8005687C(z, (s16)(D_800EC2A0_player.posX - z->posX), (s16)(D_800EC2A0_player.posZ - z->posZ), 0, 0x1000);
}

void ZakoAI_Type26_Fire_8013F9E8(int z) {
    ZakoAI_Type26_SpawnShot_8013F4D8((Ent *)z, 0x46, 0xA0);
}

void ZakoAI_Type26_Init_8013FA0C(Zako *actor)
{
    short x = actor->homeX;
    actor->hitAnim = 5;
    actor->radius = 200;
    actor->turnSpeed = 91;
    actor->collFlags = 0x8103;
    actor->weight = 8;
    actor->size = 14;
    actor->anim = 1;
    actor->drops = 5;
    actor->shadowSize = 0;
    actor->attack = 0;
    actor->flags.w &= ~0x1000;
    actor->animFrame = actor->animTable[2];
    Obj_Countdown_800558AC(actor, (short)(x % 60) + 60);
    ZakoAI_Type26_InitShots_8013F454(actor);
    Zako_DisableCollision_80051E54(actor);
}

void ZakoAI_Type26_Update_8013FAEC(Zako *a) {
    if(!((a->flags.w>>3)&1)) {
        ZakoAI_Type26_Init_8013FA0C(a);
        a->flags.w|=8;
    }

    Zako_EmptyStub_80058154(a,a->radius);

    if((a->flags.w>>20)&1) {
        a->flags.w&=~0x100000;
        a->state=6;
        a->anim=0;
        a->animFrame=((Anim *)a->animTable)[0].start;
        ZakoAI_Type26_BurrowEffect_8013F89C((int)a);
    }

    switch(a->state) {
    case 1:
        a->animFrame=((Anim *)a->animTable)[a->anim].start;
        Zako_FleePlayer_80055C9C(a,60);
        Zako_WalkSnap_80055480(a);

        if(!Obj_Countdown_800558AC(a,-1)) {
            ZakoAI_Type26_Emerge_8013F958(a);
            Zako_EnableCollision_80051DEC(a);
        }
        break;
    case 3:
        a->shadowSize+=5;

        if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
            a->state=2;
            a->anim=2;
            a->animFrame=((Anim *)a->animTable)[2].start;
        }
        break;
    case 2:
        if(Zako_SeesPlayer_800567D8(a,360,-0x1000,0x800)) {
            a->state=7;
            a->anim=4;
            a->animFrame=((Anim *)a->animTable)[4].start;
            Obj_PlaySE_80055424(a,0x61);
        }
        else {
            if(Zako_SeesPlayer_800567D8(a,180,0,0x300)) {
                a->state=8;
                a->anim=4;
                a->animFrame=((Anim *)a->animTable)[4].start;
            }

            if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
                a->state=6;
                a->anim=0;
                a->animFrame=((Anim *)a->animTable)[0].start;
            }
        }
        break;
    case 8:
        Zako_TurnToPlayer_8005698C(a);

        if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
            a->state=6;
            a->anim=0;
            a->animFrame=((Anim *)a->animTable)[0].start;
            ZakoAI_Type26_BurrowEffect_8013F89C((int)a);
        }
        break;
    case 7:
        Zako_TurnToPlayer_8005698C(a);

        if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
            a->state=4;
            a->anim=3;
            a->animFrame=((Anim *)a->animTable)[3].start;
        }
        break;
    case 4:
        Zako_TurnToPlayer_8005698C(a);

        if((a->contact>>28)==6 || !Zako_SeesPlayer_800567D8(a,180,0,0x800) || Zako_SeesPlayer_800567D8(a,180,0,0x300)) {
            a->state=6;
            a->anim=0;
            a->animFrame=((Anim *)a->animTable)[0].start;
            ZakoAI_Type26_BurrowEffect_8013F89C((int)a);
        }
        else if(a->animFrame==((Anim *)a->animTable)[a->anim].start+20) ZakoAI_Type26_Fire_8013F9E8((int)a);
        break;
    case 5:
        if(Zako_SeesPlayer_800567D8(a,180,0,0x300) || !Zako_SeesPlayer_800567D8(a,180,0,0x800) || !Zako_IsSpikeInBoxXZ_80057084(a,0x600)) {
            a->state=6;
            a->anim=0;
            a->animFrame=((Anim *)a->animTable)[0].start;
        }

        if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
            if(Zako_SeesPlayer_800567D8(a,180,0,0x800)) {
                a->state=4;
                a->anim=3;
                a->animFrame=((Anim *)a->animTable)[3].start;
                Zako_TurnToPlayer_8005698C(a);
            }
            else {
                a->state=6;
                a->anim=0;
                a->animFrame=((Anim *)a->animTable)[0].start;
                ZakoAI_Type26_BurrowEffect_8013F89C((int)a);
            }
        }
        break;
    case 6:
        if(a->shadowSize) a->shadowSize-=5;
        Zako_DisableCollision_80051E54(a);

        if((u32)a->animFrame>=(u32)((Anim *)a->animTable)[a->anim].end) {
            a->shadowSize=0;
            Obj_Countdown_800558AC(a,45);
            a->state=1;
            a->anim=1;
            a->animFrame=((Anim *)a->animTable)[1].start;
            Zako_SetRandomDir_80055D48(a,60,0);
            ZakoAI_Type26_BurrowEffect_8013F89C((int)a);
        }
        break;
    }

    ZakoAI_Type26_CheckHit_8013F8C8(a);
    ZakoAI_Type26_UpdateShots_8013F6D4(a);
}

// ---- Zako type 0x13 -------------------------------------------------------

void ZakoAI_Type13_StartReturn_8013FFD4(Zako *z) {
    z->state = 4;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->flags.w &= 0xFF3FFFFF;
    z->orbitAngle = (Math_AngleXZ_80046360(z->homeX - z->posX, z->homeZ - z->posZ) + 0x1000) % 0x1000;
}

void ZakoAI_Type13_StartAttack_80140060(Zako *z) {
    z->state = 2;
    z->anim = 2;
    z->animFrame = z->animTable[4];
    Obj_PlaySE_80055424(z, 0x62);
}

void ZakoAI_Type13_ReturnHome_80140098(Zako *z) {
    s16 tx;
    s16 tz;

    tx = z->homeX + ((rcos(z->orbitAngle) * z->areaRadius) >> 12);
    tz = z->homeZ + ((rsin(z->orbitAngle) * z->areaRadius) >> 12);
    if (Zako_MoveToPoint_80055738(z, tx, z->posY, tz, 0x14) != 0) {
        z->state = 1;
        Obj_Countdown_800558AC(z, 0x1E);
    }

    Zako_ReturnToHomeY_80055BBC(z, 8);
    Zako_MoveAboveGround_80056400(z, 0x14);
}

void ZakoAI_Type13_Charge_80140160(Zako *z) {
    Vec3s *dst;

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        Obj_PlaySE_80055424(z, 0x5F);
        ZakoAI_Type13_StartReturn_8013FFD4(z);
        return;
    }

    if (z->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(z, 0x53, 0x37, 0);
    }

    if (Zako_MoveToPoint_80055738(z, z->unkBC, z->unkBE, z->unkC0, (s32) ((s16) z->unkA8) >> 3) != 0) {
        ZakoAI_Type13_StartReturn_8013FFD4(z);
        return;
    }

    dst = (Vec3s *) &z->dir;
    dst->x = z->velX;
    dst->y = z->velY;
    dst->z = z->velZ;
    z->flags.w = (z->flags.w & 0xFF3FFFFF) | 0x800000;
    Obj_ApplyVelocity_80055510(z);
    z->hit[0] = ((s32 (*)(Zako *, s16, s16, s16, s32, s32, s32))Zako_AddHitSphereNear_80058240)(z, (s16) (z->radius + 0x32), z->posX, (s16) (z->posY - 0x1E), (s16) z->posZ, 1, 0x103);
}

void ZakoAI_Type13_StartCharge_80140284(Zako *z) {
    z->state = 3;
    z->unkA8 = 0;
    z->flags.w |= 0x10000;
    z->unkBC = D_800EC2A0_player.posX;
    z->unkC0 = D_800EC2A0_player.posZ;
    z->unkBE = D_800EC2A0_player.posY - 0xC8;
    z->unk8F = 0;
}

void ZakoAI_Type13_EndKnockback_801402D4(Zako *obj) {
    if (obj->life == 0) {
        obj->flags.w &= ~0x200000;
    } else if (obj->velY >= 0x39) {
        obj->kbMode = 0;
        obj->unk8F = 0;
        obj->anim = 0;
        obj->flags.w &= ~0x100000;
        obj->animFrame = *obj->animTable;
        obj->state = 5;
    }
}

void ZakoAI_Type13_Update_80140348(Zako *z) {
    s16 y;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->radius = 0x3C;
        z->attack = 0x201;
        z->collFlags = -0x7EFD;
        z->height = 0x64;
        z->hitAnim = 1;
        z->life = 6;
        z->drops = 8;
        y = z->homeY - 0xC8;
        z->homeY = y;
        z->posY = y;
        z->anim = 0;
        z->flags.w |= 0x200000;
        z->animFrame = ((Entry *)z->animTable)->start;
        Zako_InitOrbit_80055F3C(z, 8);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->kbMode != 0) {
        z->flags.w &= ~0xC00000;
        ZakoAI_Type13_EndKnockback_801402D4(z);
        return;
    }

    switch (z->state) {
    case 1:
        Zako_OrbitHome_80055E8C(z, 8);
        Zako_ReturnToHomeY_80055BBC(z, 8);
        Zako_MoveAboveGround_80056400(z, 0x14);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            if (Zako_SeesPlayer_800567D8(z, 0x168, -0x1000, 0x400) != 0) {
                ZakoAI_Type13_StartAttack_80140060(z);
            }
        }
        break;
    case 2:
        Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end - 0xA) {
            ZakoAI_Type13_StartCharge_80140284(z);
        }
        break;
    case 3:
        if (z->unk8F < 3) {
            z->unk8F++;
            if (z->unk8F == 3) {
                Obj_PlaySE_80055424(z, 0xA6);
            }
        }

        ZakoAI_Type13_Charge_80140160(z);

        if (Zako_GetGroundY_80056C78(z, 0, 0, 0) < z->posY) {
            ZakoAI_Type13_StartReturn_8013FFD4(z);
        } else if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (z->anim != 4) {
                z->anim = 4;
                z->animFrame = ((Entry *)z->animTable)[4].start;
            }
        }
        break;
    case 4:
        ZakoAI_Type13_ReturnHome_80140098(z);
        break;
    case 5:
        Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (++z->unk8F == 3) {
                if (Zako_SeesPlayer_800567D8(z, 0x168, -0x1000, 0x400) != 0) {
                    ZakoAI_Type13_StartAttack_80140060(z);
                } else {
                    z->state = 1;
                    z->countdown = 0;
                }
            }
        }
        break;
    }

    Zako_PlayCycleSE_80054240(z);
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_FallingFloorInit_801406E0(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    obj->baseY = obj->y;
    e->state = 0;
    e->unk6 = 0;
    return 0;
}

// Once Spike stands on its object (playerFloorObj) it waits delayFrames + 1 frames, plays SE 0xB1 and falls (speed unk6 grows
// by fallAccel per frame until it passes fallEndSpeed), then hides at baseY with collision off; it comes back once Spike is
// further than resetDist away (3D distance). In room 0x21 its 17 entries (delayFrames = 2, resetDist = 0x19CE-0x1D52, read
// from a PCSX-Redux save state of room 0x21) sit in the room that has the letter at PAL .bin 0x2B9AF5 / 0x2B9B42 ("a bridge made of
// ice ahead ... before the ice breaks under your feet"; message 62 = room 0x21's MessageObj entry 24); these entries
// are that bridge: ice blocks over the water that drop away under Spike (seen in PCSX-Redux, in-game tests round 14).
s32 Mechanism_FallingFloorUpdate_80140730(Ctrl *ctrl) {
    RoomObj *o = &D_800EC410_game.roomObjs[ctrl->roomObj];
    s32 dx, dy, dz;
    s32 d;
    s16 v;
    u8 unused[8];

    switch (ctrl->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == ctrl->roomObj) {
            ctrl->state = 1;
            ctrl->unk6 = 0;
        }
        break;
    case 1:
        ctrl->unk6++;
        if (ctrl->delayFrames < ctrl->unk6) {
            ctrl->state = 2;
            ctrl->unk6 = 0;
            Sound_PlaySEAt_80087AF8(0xB1, o);
        }
        break;
    case 2:
        ctrl->unk6 += ctrl->fallAccel;
        if (ctrl->fallEndSpeed < ctrl->unk6) {
            ctrl->state = 3;
            ctrl->unk6 = 0;
            o->flags |= 0x8000;
            v = o->baseY;
            o->y = v;

            if (o->model >= 0) {
                D_800B4E24_roomModels[o->model].posY = v;
                D_800B4E24_roomModels[o->model].areaMask = 0;
            }
        } else {
            o->y += ctrl->unk6;

            if (o->model >= 0) {
                D_800B4E24_roomModels[o->model].posY = o->y;
            }
        }
        break;
    case 3:
        dx = D_800EC2A0_player.posX - o->x;
        dy = D_800EC2A0_player.posY - o->y;
        dz = D_800EC2A0_player.posZ - o->z;
        d = SquareRoot0(dx * dx + dy * dy + dz * dz);
        if (ctrl->resetDist < d) {
            ctrl->state = 0;
            ctrl->unk6 = 0;
            o->flags &= 0x7FFF;

            if (o->model >= 0) {
                D_800B4E24_roomModels[o->model].areaMask = 0xFFFF;
            }
        }
        break;
    }

    return 0;
}

s32 Mechanism_GeyserInit_80140968(Struct80140968 *ent) {
    u16 rnd;

    ent->state = 0;
    ent->timer = 0;
    ent->loopSE = -1;
    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;
    ent->waitFrames = (s16) (((rnd >> 8) & 7) * 0x1E);
    return 0;
}

s32 Mechanism_GeyserUpdate_801409B0(GeyserUpdateEnt *ent) {
    SVECTOR pos;
    SVECTOR dir;
    s32 i;
    s32 dx;
    s32 dz;
    s16 y;
    Obj *obj;

    switch (ent->state) {
    case 0:
        ent->timer++;
        if (ent->waitFrames < ent->timer) {
            ent->timer = 0;
            ent->state = 1;
        }
        break;
    case 1:
        ent->timer++;
        if (ent->timer >= 0x15) {
            ent->timer = 0;
            ent->state = 2;
            ent->loopSE = Sound_PlayLooped_800879B8(1, 0xB2);
        }

        pos.vx = ent->x + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
        pos.vy = ent->y - ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) + 0x20);
        pos.vz = ent->z + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
        Effect_Spawn_80069918(5, &pos);
        break;
    case 2:
        ent->timer++;
        if (ent->timer >= 0xD) {
            ent->state = 3;
            break;
        }

        Sound_SetSEPosVolume_80087C0C(0xB2, ent->loopSE, 0x1000, &ent->x);

        for (i = 0; i < ent->timer; i++) {
            pos.vx = ent->x + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
            pos.vy = (ent->y - ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) + 0x20)) - (i << 7);
            pos.vz = ent->z + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
            Effect_Spawn_80069918(5, &pos);
        }

        dx = D_800EC2A0_player.posX - ent->x;
        dz = D_800EC2A0_player.posZ - ent->z;
        if (SquareRoot0(dx * dx + dz * dz) < 0xC0) {
            y = ent->y;
            if (D_800EC2A0_player.posY < y + 0x40 && (y - (ent->timer << 7)) < D_800EC2A0_player.posY) {
                dir.vx = D_800EC2A0_player.posX - ent->x;
                dir.vy = D_800EC2A0_player.posY - ent->y;
                dir.vz = D_800EC2A0_player.posZ - ent->z;
                VectorNormalSS(&dir, &dir);
                obj = Collision_AllocShape_80072280();
                if (obj != 0) {
                    obj->unk18 = dir;
                    obj->x = ent->x;
                    obj->y = ent->y;
                    obj->z = ent->z;
                    obj->radius = 0x80;
                    obj->unk24 = 1;
                    obj->flags = 0x202;
                    Collision_Set_80071EA4(6, obj, 0);
                }
            }
        }
        break;
    case 3:
        ent->timer -= 2;
        if (ent->timer < 0) {
            ent->timer = 0;
            ent->state = 0;
            ent->waitFrames = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7) * 30;
            Sound_StopSE_80088144(0xB2, ent->loopSE);
            break;
        }

        Sound_SetSEPosVolume_80087C0C(0xB2, ent->loopSE, 0x1000, &ent->x);

        for (i = 0; i < ent->timer; i++) {
            pos.vx = ent->x + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
            pos.vy = (ent->y - ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F) + 0x20)) - (i << 7);
            pos.vz = ent->z + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x3F);
            Effect_Spawn_80069918(5, &pos);
        }

        dx = D_800EC2A0_player.posX - ent->x;
        dz = D_800EC2A0_player.posZ - ent->z;
        if (SquareRoot0(dx * dx + dz * dz) < 0xC0) {
            y = ent->y;
            if (D_800EC2A0_player.posY < y + 0x40 && (y - (ent->timer << 7)) < D_800EC2A0_player.posY) {
                dir.vx = D_800EC2A0_player.posX - ent->x;
                dir.vy = D_800EC2A0_player.posY - ent->y;
                dir.vz = D_800EC2A0_player.posZ - ent->z;
                VectorNormalSS(&dir, &dir);
                obj = Collision_AllocShape_80072280();
                if (obj != 0) {
                    obj->unk18 = dir;
                    obj->x = ent->x;
                    obj->y = D_800EC2A0_player.posY;
                    obj->z = ent->z;
                    obj->radius = 0xC4;
                    obj->unk24 = 1;
                    obj->flags = 0x202;
                    Collision_Set_80071EA4(6, obj, 0);
                }
            }
        }
        break;
    }

    return 0;
}

// Runs from the room 0x23 table entry whose init is the empty Mechanism_EmptyInit_80090F90.
s32 Mechanism_AmbientSEUpdate_80140F94(s32 ent) {
    u32 rnd;

    if (D_800EC410_game.frame % 10 == 0) {
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        Sound_PlaySEAt_80087AF8(((rnd >> 8) & 3) + 0xB6, (RoomObj *)(ent + 8));
    }

    return 0;
}
