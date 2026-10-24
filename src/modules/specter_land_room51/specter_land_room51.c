// specter_land_room51.c: Specter Land room 0x51: its enemies and mechanisms, 0x8013D000-0x8013F948,
// Mechanism_DebrisInit_8013D000 .. Mechanism_ShockFenceHit_8013F6BC in address order (33 functions). One of the
// developers' original files, recovered from the link layout: it opens the module, at its load address; it runs to
// the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here,
// so only 9 of its function starts could begin an object unseen (16-aligned, no padding before them); none of them
// shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string in the
// module names a source file. It builds in 2 parts (docs/build.md), because no single setting of this build
// reproduces the whole file: most of it with GCC 2.8.1 -O2 -G0 -mhard-float and gas;
// Mechanism_ShockFenceUpdate_8013F370: GCC 2.8.1 -O2 -G0 with maspsx.
#include "ctx.h"
#include "inline_n.h"
#include "game.h"
#include "zako.h"
#include "player.h"
#include "roomobj.h"

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

typedef struct Unk8013FAD0 {
    s8 pad0[0xB];
    s8 life;                            // frames left; 0 = free slot (Mechanism_DebrisUpdate's Debris.life)
} Unk8013FAD0;

typedef struct {
    s16 x;                              // spawn position x; burst position x
    s16 y;                              // spawn position y; burst position y
    s16 z;                              // spawn position z; burst position z
    s16 unk6;
} Struct8013D6B8;

typedef struct {
    s16 x;                              // position x (Debris.x)
    s16 y;                              // position y (Debris.y)
    s16 z;                              // position z (Debris.z)
    s16 floor;                          // ground height it bounces on (Debris.floor)
    s8 vx;                              // x step (Debris.vx)
    s8 vy;                              // y step (Debris.vy)
    s8 vz;                              // z step (Debris.vz)
    u8 life;                            // frames left, 0 = free (Debris.life)
} Debris;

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
} Scratch;

typedef struct Obj {
    s32 x;
    s32 y;
    s32 z;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 radius;                         // CollisionShape.radius
    s16 unk22;
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Obj;

typedef struct Emitter {
    Obj *obj;
    s16 x;
    s16 y;
    s16 z;
} Emitter;

typedef struct Unk8013FB90 {
    u8 unk00[0x18];
    u8 state;                           // beam state, 0 = free
    u8 unk19[0x17];
} Unk8013FB90;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec;

typedef struct {
    u8 pad0[0x14];
    s32 owner;                          // object that fired it (collision owner, SE source)
    u8 state;                           // beam state, 0 = free
    u8 pad19[0x7];
    s32 src;                            // point the beam starts from
    Vec vel;                            // per-frame step
    s32 se;                             // SE id played when it fires
} Entry;

typedef struct {
    u8 pad0[0x2C];
    u32 contact;                        // CollisionShape.contact: kind << 28 | node; 6 = this beam's own hit sphere touched a body
} Ent;

typedef struct {
    Ent *shape;                         // this frame's collision shape (0 = none)
    SVECTOR a;
    SVECTOR b;
    void *owner;                        // object that fired it
    u8 state;
    u8 pad19;
    s8 width;                           // ribbon width (Effect_DrawStrip k)
    u8 pad1B;
    u16 timer;
    u16 elapsed;                        // frames since the beam fired: 0 on entering state 2, +1 per frame, 16 ends the flight; copied to timer for state 3
    SVECTOR *src;
    s16 vel[3];
    u8 pad2A[2];
    s32 se;                             // SE id played when it fires
} Beam;

typedef struct Type6CUpdateBonePointsEntry {
    s32 unk0;
    s32 unk4;
    s16 bone;                           // bone index for Zako_GetBonePoint_80051640 (D_800F47F0_poseMats)
    s16 vertex;                         // vertex index for Zako_GetBonePoint_80051640 (-1 = the bone origin)
} Type6CUpdateBonePointsEntry;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    s16 bone;                           // bone index for Zako_GetBonePoint_80051640 (D_8013FC50_bonePoints); bone index for Zako_GetBonePoint_80051640 (D_800F47F0_poseMats)
    s16 vertex;                         // vertex index for Zako_GetBonePoint_80051640 (D_8013FC50_bonePoints); vertex index for Zako_GetBonePoint_80051640 (-1 = the bone origin)
} Node;

typedef struct {
    s16 x, y, z;
    s16 unk6, bone, vertex;             // vertex index for Zako_GetBonePoint_80051640 (D_8013FC68_bonePoint2 = D_8013FC50_bonePoints[2])
} Unk12;

typedef struct {
    u8 pad0[0x54];
} Unk84;

typedef struct Pt8 {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} Pt8;

typedef struct Type6CPickPathPointEnt {
    u8 pad0[0x24];
    u16 x;
    u16 pad24;
    u16 y;
    u16 pad28;
    u16 z;
    u8 pad2E[0x8C - 0x2E];
    u16 pathLen;                        // Zako.pathLen: patrol point count
    u8 pathIdx;                         // Zako.pathIdx: current patrol point
    u8 unk8F;
    Pt8 *path;                          // Zako.path: patrol points
} Type6CPickPathPointEnt;

typedef struct Point8 {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} Point8;

typedef struct SubB {
    u8 pad0[0x10];
    u16 anim4Start;                     // animTable[4].start
    u8 pad12[0xA];
    u16 anim7Start;                     // animTable[7].start
} SubB;

typedef struct Anim {
    u16 start;                          // animTable entry start frame
    u16 unk2;
} Anim;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Unk88 {
    char pad0[8];
    u16 anim2Start;                     // animTable[2].start
} Unk88;

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
} Type6CCheckHitEntry;

typedef struct Type6CUpdateEntry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Type6CUpdateEntry;

typedef struct Unk8013F360 {
    u8 unk00[0x16];
    s16 loopSE;                         // looping SE 0x66 handle, -1 = none
} Unk8013F360;

typedef struct Ctrl {
    s16 unk0;
    s16 unk2;
    s16 roomObj;                        // Mechanism.roomObj
    s16 unk6;
    s16 mode;                           // push direction mode for Mechanism_ShockFenceHit (0-3 fixed, 4 away from the centre, 5/6 by side)
    s16 sizeX;                          // fence half-width (box sizeX, bolts span x +- this)
    s16 sizeY;                          // box sizeY: height above the box base (object y + 0x100); the bolts are drawn inside it
    s16 sizeZ;                          // box half-depth (box sizeZ)
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 loopSE;                         // looping SE 0x66 handle, -1 = none
} Ctrl;

typedef struct {
    s16 x;                              // box centre x
    s16 y;                              // box base y (y grows down: the box spans y - sizeY .. y)
    s16 z;                              // box centre z
    s16 sizeX;                          // half-width (radius for mode 4); box sizeZ for Mechanism_ShockFenceHit
    s16 sizeY;                          // height above y; box sizeZ for Mechanism_ShockFenceHit
    s16 sizeZ;                          // half-depth; box sizeZ for Mechanism_ShockFenceHit
} Box;

typedef struct Shape {
    s32 x;                              // CollisionShape.x
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    u8 padC[0xC];
    SVECTOR unk18;
    s16 radius;                         // CollisionShape.radius
    u8 pad22[0x2];
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Shape;

extern Debris D_8013FAD0_debris[];
extern u16 D_800AE9D0_rand1;
extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern unsigned short D_800AE9D2_rand2;
extern Player D_800EC2A0_player;
extern Beam D_8013FB90_beams[];
extern u8 D_800B1D08_ringTemplate1[];
extern u8 D_8013F990_beamTexture[];
extern Node D_8013FC50_bonePoints[];
extern Unk12 D_8013FC68_bonePoint2[];
extern Unk84 D_8013F998_footJetEffect[];
extern s32 D_800EC2C8_playerPosY;
extern u8 D_800E69C8_camRadarView;

extern s16 Ground_GetHeight_80043420(s16, s16, s16);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void Effect_Spawn_80069918(int, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void memset(void *, s32, s32);
extern void Effect_SpawnGlow_8006EDD8(SVECTOR *, s32, s32, s32);
extern int rcos(int);
extern int rsin(int);
extern void Effect_SpawnZigzag_80070BD0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);
extern Shape *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Shape *, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, void *);
extern void Camera_Shake_80048A20(s32);
extern void Effect_DrawStrip_8006F430(SVECTOR *, s32, void *, s32);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Zako *, s32);
extern void Zako_GetBonePoint_80051640(Zako *, s32, s32, Type6CUpdateBonePointsEntry *);
extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Obj_TurnToward_8005687C(Zako *a, s16 b, s16 c, s32 d, s32 e);
extern s32 Zako_IsNearPathPoint_8005848C(Zako *, void *, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *arg0, s32 arg1);
extern Type6CCheckHitEntry *Collision_GetShape_800721D0(s32);
extern void Zako_TakeDamage_800525C0(Zako *, Type6CCheckHitEntry *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_AddFrameHook_800575A8(void *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);
extern void Effect_DrawBolt_8006F2D4(SVECTOR *, SVECTOR *, s32);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);
extern void Sound_StopSE_80088144(s32, s32);

s32 Mechanism_ShockFenceHit_8013F6BC(s16 kind, Box *box, s16 radius);

// ---- Mechanisms -----------------------------------------------------------

// The room 0x51 handler table has six entries. This pair is the sixth; its group word lies past the end of the file, in BSS.
s32 Mechanism_DebrisInit_8013D000(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        D_8013FAD0_debris[i].life = 0;
    }

    return 0;
}

void Mechanism_DebrisSpawn_8013D028(Struct8013D6B8 *pos, s32 count) {
    u16 x;
    u16 y;
    u16 z;
    s16 groundY;
    s32 i;

    x = pos->x;
    y = pos->y;
    z = pos->z;
    groundY = Ground_GetHeight_80043420(pos->x, pos->y, pos->z);

    for (i = 15; i >= 0; i--) {
        if (D_8013FAD0_debris[i].life == 0) {
            D_8013FAD0_debris[i].life = ((RAND() >> 8) & 0x1F) + 0x28;
            D_8013FAD0_debris[i].floor = groundY;
            D_8013FAD0_debris[i].x = x + (((s32) (RAND() >> 8) - 0x80) / 4);
            D_8013FAD0_debris[i].y = y - (((s32) (RAND() >> 8) - 0x80) / 4);
            D_8013FAD0_debris[i].z = z + (((s32) (RAND() >> 8) - 0x80) / 4);
            D_8013FAD0_debris[i].vx = ((s32) (RAND() >> 8) - 0x80) / 8;
            D_8013FAD0_debris[i].vy = -((RAND() >> 8) & 0x1F) - 0x18;
            D_8013FAD0_debris[i].vz = ((s32) (RAND() >> 8) - 0x80) / 8;

            if (--count == 0) {
                break;
            }
        }
    }
}

s32 Mechanism_DebrisUpdate_8013D218(void) {
    Scratch *sp = (Scratch *)0x1F800000;
    Debris *p;
    PolyG3 *prim;
    Tag *ot;
    s32 i;
    s32 v;

    sp->base = D_800E7980_viewMatrix;
    v = 0x1C;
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
    prim = (PolyG3 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    for (i = 15; i >= 0; i--) {
        p = &D_8013FAD0_debris[i];
        if (p->life != 0) {
            p->life--;
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            p->vy += 4;

            if (p->y > p->floor) {
                p->y = p->floor;
                p->vy = -p->vy / 3;
                Effect_Spawn_80069918(4, (SVECTOR *)p);

                if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 3) == 0) {
                    Sound_PlaySE_800878D0(0x67);
                }

                if (p->vy >= -0xB) {
                    p->life = 0;
                    continue;
                }
            }

            sp->rot.vx = (p->life << 7) & 0xFFF;
            sp->rot.vy = (p->life << 7) & 0xFFF;
            sp->rot.vz = (p->life << 7) & 0xFFF;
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
                prim->c0 = 0x323C8028;
                prim->c1 = 0x1E4014;
                prim->c2 = 0xA1C00;
                prim->xy0 = sp->sxy[0];
                prim->xy1 = sp->sxy[1];
                prim->xy2 = sp->sxy[2];
                prim->tag.addr = ot[sp->otz].addr;
                ot[sp->otz].addr = (u32)prim;
                prim++;
                ((Tpage *)prim)->tag.len = 1;
                ((Tpage *)prim)->code = 0xE1000220;
                ((Tpage *)prim)->tag.addr = ot[sp->otz].addr;
                ot[sp->otz].addr = (u32)prim;
                prim = (PolyG3 *)((Tpage *)prim + 1);
            }
        }
    }

    D_800EC414_gamePrim = (u8 *)prim;
    return 0;
}

// ---- Zako type 0x3A -------------------------------------------------------

// Called from main's handler for types 0x3A and 0x43 (ZakoAI_Type3A_43) when the room is 0x51. Same code as bns.0A3000's
// ZakoAI_Type3A_DefeatBurst_8013D6B8 and bns.0AB000's ZakoAI_Type3A_BreakBurst_80141418.
void ZakoAI_Type3A_BreakBurst_8013D6B8(s16 x, s32 y, s16 z) {
    Struct8013D6B8 pos;

    memset(&pos, 0, 8);
    pos.x = x;
    pos.y = y - 0x60;
    pos.z = z;
    Mechanism_DebrisSpawn_8013D028(&pos, 0x10);
    Effect_Spawn_80069918(0x112, (SVECTOR *)&pos);
    Effect_SpawnGlow_8006EDD8((SVECTOR *)&pos, 5, 0x80, 0);
}

// ---- Zako type 0x6C -------------------------------------------------------

void ZakoAI_Type6C_DamageSmoke_8013D73C(Zako *actor)
{
    int angle;
    SVECTOR position;
    angle = (actor->heading + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 4096) / 510 + 3072) % 4096;
    position.vx = actor->posX + ((rcos(angle) * 256) >> 12);
    position.vy = actor->posY - ((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) - 300;
    position.vz = actor->posZ + ((rsin(angle) * 256) >> 12);
    Effect_Spawn_80069918(7, &position);
}

void ZakoAI_Type6C_DamageZigzag_8013D840(s32 z) {
    u16 r;

    Effect_SpawnZigzag_80070BD0(z + 0x24, 1, 0, 0x12C);
    r = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = r;

    if (((r >> 8) & 0xF) == 0) {
        Obj_PlaySE_80055424((Zako *)z, 0x5B);
    }
}

void ZakoAI_Type6C_DamagePuffs_8013D8A8(Zako *actor)
{
    int angle;
    SVECTOR position;
    angle = (actor->heading + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 4096) / 510 + 3072) % 4096;
    position.vx = actor->posX + ((rcos(angle) * 256) >> 12);
    position.vy = actor->posY - ((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 9) - 200;
    position.vz = actor->posZ + ((rsin(angle) * 256) >> 12);
    Effect_SpawnPuff_8006D5A8(&position);
}

void ZakoAI_Type6C_DyingBlast_8013D9A8(Zako *z) {
    s16 pos[3];
    s32 angle;
    s32 delta;
    s32 base;

    D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
    delta = (((s32) (D_800AE9D0_rand1 >> 8)) << 12) / 510;
    base = z->heading + delta;
    angle = (base + 0xC00) % 0x1000;
    pos[0] = z->posX + ((rcos(angle) << 8) >> 12);
    D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
    pos[1] = z->posY - ((D_800AE9D0_rand1 >> 9) + 0xFA);
    pos[2] = z->posZ + ((rsin(angle) << 8) >> 12);
    Effect_Spawn_80069918(0x102, (SVECTOR *)pos);
    Obj_PlaySE_80055424(z, 0x6C);
    Obj_PlaySE_80055424(z, 0x4D);
}

void ZakoAI_Type6C_DyingBlasts_8013DAC8(Zako *z, u8 arg1, void *arg2) {
    if (((D_800EC410_game.frame % 5) == 0) || ((D_800EC410_game.frame % 17) == 0)) {
        ZakoAI_Type6C_DyingBlast_8013D9A8(z);
    }
}

void ZakoAI_Type6C_BeamHitSphere_8013DB34(Emitter *em, s32 owner, s32 radius, s16 collFlags) {
    s32 dx;
    s32 dz;
    Obj *obj;

    dx = D_800EC2A0_player.posX - em->x;
    dz = D_800EC2A0_player.posZ - em->z;
    if (((dx * dx) + (dz * dz)) > 0x24000) {
        em->obj = 0;
        return;
    }

    obj = (Obj *)Collision_AllocShape_80072280();
    em->obj = obj;
    if (obj != 0) {
        obj->x = em->x;
        em->obj->y = em->y;
        em->obj->z = em->z;
        em->obj->radius = radius;
        em->obj->unk24 = 1;
        em->obj->flags = collFlags;
        Collision_Set_80071EA4(7, (Shape *)em->obj, owner);
    }
}

void ZakoAI_Type6C_ClearBeams_8013DC3C(void) {
    s32 i;
    Unk8013FB90 *p;

    i = 3;
    p = ((Unk8013FB90 *)&D_8013FB90_beams);
    do {
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}

void ZakoAI_Type6C_FireBeam_8013DC60(s32 src, Vec *vel, s32 owner, s32 se) {
    s32 i;
    Entry *entry = ((Entry *)&D_8013FB90_beams);

    for (i = 3; i >= 0; i--, entry++) {
        if (entry->state == 0) {
            entry->state = 1;
            entry->src = src;
            entry->vel = *vel;
            entry->owner = owner;
            entry->se = se;
            return;
        }
    }
}

void ZakoAI_Type6C_UpdateBeams_8013DCC8(void) {
    SVECTOR pts[16];
    Beam *e;
    s32 i;
    s32 k;
    s16 r;
    s32 d;
    SVECTOR *q;

    for (i = 3, e = D_8013FB90_beams; i >= 0; i--, e++) {
        if (e->state == 0) {
            continue;
        }

        switch (e->state) {
        case 1:
            e->b = *e->src;
            e->a = e->b;
            Effect_SpawnGlow_8006EDD8(&e->b, 3, 0x300, 0);
            e->state = 2;
            e->elapsed = 0;
            e->width = 0xC;
            Effect_Spawn_80069918(0x114, &e->b);
            Effect_SpawnRings_800702E4(&e->b, D_800B1D08_ringTemplate1, 1, 0, e->vel);
            Camera_Shake_80048A20(0);
            Obj_PlaySE_80055424(e->owner, e->se);
            break;
        case 2:
            e->elapsed++;

            if (e->width < 0x24) {
                e->width += 4;
            }

            e->a.vx += e->vel[0];
            e->a.vy += e->vel[1];
            e->a.vz += e->vel[2];
            r = Ground_GetHeight_80043420(e->a.vx, e->a.vy, e->a.vz);
            if (e->elapsed >= 16 || e->a.vy > r || (e->shape != 0 && (e->shape->contact >> 28) == 6)) {
                if (((e->a.vy - r) < 0 ? -(e->a.vy - r) : (e->a.vy - r)) < 0x100) {
                    e->a.vy = r - 0x20;
                }

                e->state = 3;
                e->timer = e->elapsed;
                Effect_Spawn_80069918(0x114, &e->a);
                Effect_SpawnRings_800702E4(&e->a, D_800B1D08_ringTemplate1, 1, 0, 0);
            } else {
                ZakoAI_Type6C_BeamHitSphere_8013DB34((Emitter *)e, (s32)e->owner, 0x80, 0x200);
            }
            break;
        case 3:
            e->b.vx += e->vel[0];
            e->b.vy += e->vel[1];
            e->b.vz += e->vel[2];
            e->width -= 8;
            if (e->width < 4) {
                e->width = 4;
            }

            if (--e->timer == 0) {
                e->state = 0;
            }
            break;
        }
    }

    for (i = 3, e = D_8013FB90_beams; i >= 0; i--, e++) {
        if (e->state >= 2) {
            q = pts;
            pts[0] = e->b;

            for (k = 16; k > 0; k--) {
                q->vx = (e->b.vx * k + e->a.vx * (16 - k)) / 16;
                q->vy = (e->b.vy * k + e->a.vy * (16 - k)) / 16;
                q->vz = (e->b.vz * k + e->a.vz * (16 - k)) / 16;
                q++;
            }

            Effect_DrawStrip_8006F430(pts, 16, D_8013F990_beamTexture, e->width);
            Effect_Spawn_80069918(0x2F, &e->a);
        }
    }
}

// D_800AF430_zakoHandlers[0x16] also holds 0x8013E134. That entry is Tranquil Temple's ZakoAI_Type16_Update, not this function.
s32 ZakoAI_Type6C_UpdateBonePoints_8013E134(Zako *z) {
    s32 i;

    if (((z->flags.w >> 2) & 1) == 0) {
        Matrix_FromDirXZ_80014824(&z->dir, z->boneMats);
        Model_PoseBones_800157A0(z, 3);

        for (i = 4; i >= 0; i--) {
            Zako_GetBonePoint_80051640(z, ((Type6CUpdateBonePointsEntry *)&D_8013FC50_bonePoints)[i].bone, ((Type6CUpdateBonePointsEntry *)&D_8013FC50_bonePoints)[i].vertex, &((Type6CUpdateBonePointsEntry *)&D_8013FC50_bonePoints)[i]);
        }
    }
}

void ZakoAI_Type6C_InitBonePoints_8013E1C4(void)
{
    Node *entry = D_8013FC50_bonePoints;

    entry->bone = 10;
    entry->vertex = 0x121;
    entry++;
    entry->bone = 9;
    entry->vertex = 0x102;
    entry++;
    entry->bone = 4;
    entry->vertex = 0x89;
    entry++;
    entry->bone = 6;
    entry->vertex = 0xBF;
    entry++;
    entry->bone = 6;
    entry->vertex = 0xB6;
}

void ZakoAI_Type6C_StartLoopSE_8013E22C(Zako *ent) {
    if (ent->loopSE == -1) {
        ent->loopSE = Sound_AddLoopEntry_8008850C(0x7065, 0x1000, &ent->posX);
    }
}

void ZakoAI_Type6C_StopLoopSE_8013E26C(Zako *z) {
    s8 slot;

    slot = z->loopSE;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
    }

    z->loopSE = -1;
}

void ZakoAI_Type6C_Emitters_8013E2B0(Zako *z, s32 idx) {
    SVECTOR axis;
    SVECTOR pos;
    Unk84 *jet;
    Unk12 *a;
    Unk12 *b;
    Unk12 *c;
    s32 dx, dz;

    if (((z->flags.w >> 2) & 1) == 0) {
        a = &D_8013FC68_bonePoint2[0];
        b = &D_8013FC68_bonePoint2[1];
        c = &D_8013FC68_bonePoint2[2];
        axis.vx = c->x - b->x;
        axis.vy = c->y - b->y;
        axis.vz = c->z - b->z;
        VectorNormalSS(&axis, &axis);

        jet = &D_8013F998_footJetEffect[idx];
        dx = -((z->dir.vz * 75) >> 11);
        dz = (z->dir.vx * 75) >> 11;
        pos.vx = (a->x + b->x) / 2 + dx;
        pos.vy = (a->y + b->y) / 2;
        pos.vz = (a->z + b->z) / 2 + dz;
        Effect_SpawnRings_800702E4(&pos, jet, 1, 0, &axis);
        pos.vx = (a->x + b->x) / 2 - dx;
        pos.vz = (a->z + b->z) / 2 - dz;
        Effect_SpawnRings_800702E4(&pos, jet, 1, 0, &axis);
    }
}

s32 ZakoAI_Type6C_PickPathPoint_8013E494(Type6CPickPathPointEnt *self, s32 away) {
    SVECTOR toPlayer;
    SVECTOR toNext;
    SVECTOR toPrev;
    s32 d1;
    s32 d2;
    u16 count;
    s32 idx;
    Pt8 *pts;
    Pt8 *next;
    Pt8 *prev;

    if (self->pathIdx == 0) {
        return 1;
    }

    count = self->pathLen;
    idx = self->pathIdx;
    if (idx == count - 1) {
        return count - 2;
    }

    pts = self->path;
    toPlayer.vx = D_800EC2A0_player.posX - self->x;
    toPlayer.vy = D_800EC2A0_player.posY - self->y;
    toPlayer.vz = D_800EC2A0_player.posZ - self->z;
    next = &pts[idx + 1];
    toNext.vx = next->x - self->x;
    toNext.vy = next->y - self->y;
    toNext.vz = next->z - self->z;
    prev = &pts[idx - 1];
    toPrev.vx = prev->x - self->x;
    toPrev.vy = prev->y - self->y;
    toPrev.vz = prev->z - self->z;
    VectorNormalSS(&toPlayer, &toPlayer);
    VectorNormalSS(&toNext, &toNext);
    VectorNormalSS(&toPrev, &toPrev);
    d1 = ((toPlayer.vx * toNext.vx) + (toPlayer.vz * toNext.vz)) / 4096;
    d2 = ((toPlayer.vx * toPrev.vx) + (toPlayer.vz * toPrev.vz)) / 4096;

    if (away != 0) {
        if (d2 < d1) {
            return self->pathIdx - 1;
        }

        return self->pathIdx + 1;
    }

    if (d2 < d1) {
        return self->pathIdx + 1;
    }

    return self->pathIdx - 1;
}

void ZakoAI_Type6C_SetPathTarget_8013E670(Zako *z, s32 arg1) {
    u8 idx;
    u16 *vel;
    Point8 *pt;

    idx = ((u8 (*)(void))ZakoAI_Type6C_PickPathPoint_8013E494)();
    z->pathIdx = idx;
    pt = (Point8 *)z->path + (idx & 0xFF);
    z->velX = pt->x - z->posX;
    vel = (u16 *)&z->velX;
    z->velY = pt->y - z->homeY;
    z->velZ = pt->z - z->posZ;
    VectorNormalSS((SVECTOR *)vel, (SVECTOR *)vel);

    if (arg1 != 0) {
        Obj_TurnToward_8005687C(z, -z->velX, -z->velZ, 0, z->turnSpeed);
    } else {
        Obj_TurnToward_8005687C(z, z->velX, z->velZ, 0, z->turnSpeed);
    }
}

void ZakoAI_Type6C_Brake_8013E740(Zako *z) {
    s32 speed;

    z->unkA8 -= 0x46;
    if (z->unkA8 < 0) {
        z->unkA8 = 0;
    }

    speed = z->unkA8 >> 3;
    z->posX += (z->velX * speed) >> 12;
    z->homeY += (z->velY * speed) >> 12;
    z->posZ += (z->velZ * speed) >> 12;
}

s32 ZakoAI_Type6C_MoveToPathPoint_8013E7CC(Zako *z, s32 speed) {
    s32 step;
    u16 cur;

    if ((Zako_IsNearPathPoint_8005848C(z, &z->posX, speed * 2, z->pathIdx) << 16) != 0) {
        return 1;
    }

    cur = z->unkA8;
    if (((s32) (s16) cur >> 3) < speed) {
        z->unkA8 = cur + 0x32;
    }

    step = (s32) (s16) z->unkA8 >> 3;
    z->posX += (z->velX * step) >> 12;
    z->homeY += (z->velY * step) >> 12;
    z->posZ += (z->velZ * step) >> 12;
    return 0;
}

void ZakoAI_Type6C_StartMove_8013E8A0(Zako *e) {
    if (Player_WithinXZ_80057114(e->posX, e->posZ, 0x800) != 0) {
        ZakoAI_Type6C_SetPathTarget_8013E670(e, 1);
        e->anim = 7;
        e->flags.w |= 0x40;
        e->animFrame = ((SubB *)e->animTable)->anim7Start;
    } else {
        ZakoAI_Type6C_SetPathTarget_8013E670(e, 0);
        e->anim = 4;
        e->flags.w &= ~0x40;
        e->animFrame = ((SubB *)e->animTable)->anim4Start;
    }

    e->state = 6;
    e->unkA8 = 0;
    ZakoAI_Type6C_StartLoopSE_8013E22C(e);
}

void ZakoAI_Type6C_Hover_8013E948(Zako *z) {
    s32 bob;
    Zako_StepOrbitAngle_80055A08(z, 0x10);
    bob = ((rsin(z->orbitAngle) << 7) >> 12) + 0xC8;
    z->posY = z->homeY - bob;
}

void ZakoAI_Type6C_Shoot_8013E994(Zako *e) {
    Vec3s aim;
    Node *p;
    s32 dx;
    s32 dy;

    if (e->animFrame == ((Anim *)e->animTable)[e->anim].start + 0xD) {
        if (!((e->flags.w >> 2) & 1)) {
            dx = (e->dir.vz * 55) >> 11;
            e->unkBC = D_8013FC50_bonePoints[0].x + dx;
            e->unkBE = D_8013FC50_bonePoints[0].y;
            dy = -((e->dir.vx * 55) >> 11);
            e->unkC0 = D_8013FC50_bonePoints[0].z + dy;
            p = &D_8013FC50_bonePoints[1];
            e->scaleX = p->x - dx;
            e->scaleY = p->y;
            e->scaleZ = p->z - dy;

            aim.x = e->dir.vx;
            aim.y = 0x578;
            aim.z = e->dir.vz;
            VectorNormalSS((SVECTOR *)&aim, (SVECTOR *)&aim);
            aim.x = aim.x / 16;
            aim.y = aim.y / 16;
            aim.z = aim.z / 16;
            ZakoAI_Type6C_FireBeam_8013DC60((s32)&e->unkBC, (Vec *)&aim, (s32)e, 0x8F);
            ZakoAI_Type6C_FireBeam_8013DC60((s32)&e->scaleX, (Vec *)&aim, (s32)e, 0x8F);
        }
    }
}

void ZakoAI_Type6C_StartShoot_8013EB00(Zako *z) {
    z->state = 4;
    z->anim = 2;
    z->animFrame = ((Unk88 *)z->animTable)->anim2Start;
    Obj_Countdown_800558AC(z, 0x3C);
}

void ZakoAI_Type6C_CheckHit_8013EB3C(Zako *z) {
    Type6CCheckHitEntry *entry;

    if (z->unk8F != 0) {
        z->unk8F--;
        return;
    }

    if (z->state == 9) {
        return;
    }

    if (z->contact >> 28 == 0xB) {
        entry = Collision_GetShape_800721D0((u16)z->contact & 0xFFF);
        if ((entry->unk24 & 0xFF00) != 0xD00) {
            Zako_TakeDamage_800525C0(z, entry);
            z->hitFlash = 0x14;
            ZakoAI_Type6C_StopLoopSE_8013E26C(z);
            Zako_PlayHitEffect_80052884(z);

            if (z->life != 0) {
                z->state = 9;
                z->anim = 0xB;
                z->animFrame = z->animTable[0x16];
            } else {
                z->state = 0xA;
                z->anim = 1;
                z->animFrame = z->animTable[2];
                Zako_DisableCollision_80051E54(z);
                Obj_Countdown_800558AC(z, 0x3C);
            }
        }
    }
}

void ZakoAI_Type6C_DamageEffects_8013EC44(Zako *z) {
    u8 life;

    if (D_800EC410_game.frame & 1) {
        life = z->life;
        if (life < 5) {
            ZakoAI_Type6C_DamageSmoke_8013D73C(z);
            ZakoAI_Type6C_DamageSmoke_8013D73C(z);
            ZakoAI_Type6C_DamagePuffs_8013D8A8(z);
            ZakoAI_Type6C_DamagePuffs_8013D8A8(z);
            ZakoAI_Type6C_DamageZigzag_8013D840((s32)z);
        } else if (life < 0xA) {
            ZakoAI_Type6C_DamageSmoke_8013D73C(z);
            ZakoAI_Type6C_DamageSmoke_8013D73C(z);
            ZakoAI_Type6C_DamageZigzag_8013D840((s32)z);
        } else if (life < 0xF) {
            ZakoAI_Type6C_DamageSmoke_8013D73C(z);
        }
    }
}

void ZakoAI_Type6C_Init_8013ECE8(Zako *z) {
    z->shadowSize = 0xC8;
    z->turnSpeed = 0x88;
    z->height = 0x280;
    z->radius = 0x12C;
    z->life = 0x14;
    z->drops = 9;
    z->size = 0;
    z->unk8F = 0;
    z->flags.w &= ~0x1000;
    z->loopSE = -1;
    z->flags.w = (z->flags.w & 0xFCFFFFFF) | 0x1000000;
    Zako_WarpToPathPoint_80058658(z, 0);
    z->posY = z->posY + 0x2B8;
    ZakoAI_Type6C_InitBonePoints_8013E1C4();
    z->state = 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
    ((s32 (*)(void))ZakoAI_Type6C_ClearBeams_8013DC3C)();
    Zako_AddFrameHook_800575A8(ZakoAI_Type6C_UpdateBeams_8013DCC8);
    Zako_DisableCollision_80051E54(z);
}

// A flier with 20 life that waits 0x2B8 below its first path point. When Spike comes within 0x800 (x/z) and is higher than it, it rises, hovers, and fires two beams from bone points 0 and 1. It then flies to the neighbouring path point on Spike's side, or, when he is within 0x800, to the one away from him, and brakes and fires again. When it dies it spins and blasts for 60 frames before it drops its items.
void ZakoAI_Type6C_Update_8013EDBC(Zako *z) {
    Vec3s pos;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type6C_Init_8013ECE8(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type6C_UpdateBonePoints_8013E134(z);
    ZakoAI_Type6C_CheckHit_8013EB3C(z);

    switch (z->state) {
    case 1:
        if (Player_WithinXZ_80057114(z->posX, z->posZ, 0x800) != 0 && D_800EC2C8_playerPosY < z->posY) {
            z->state = 2;
            z->animFrame = ((Type6CUpdateEntry *)z->animTable)[z->anim].start;
            z->size = 15;
            z->velY = -0x70;
            z->orbitAngle = 0;
            ZakoAI_Type6C_StartLoopSE_8013E22C(z);
        }
        break;
    case 2:
        Zako_ClampAnimFrame_800570F4(z, ((Type6CUpdateEntry *)z->animTable)[z->anim].end);
        Zako_TurnToPlayer_8005698C(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 0);
        z->posY += z->velY;
        z->velY += 7;
        if (z->velY >= 0) {
            z->state = 3;
            z->anim = 1;
            z->animFrame = ((Type6CUpdateEntry *)z->animTable)[z->anim].start;
            ZakoAI_Type6C_StopLoopSE_8013E26C(z);
            Obj_PlaySE_80055424(z, 0x9F);
        }
        break;
    case 3:
        ZakoAI_Type6C_Hover_8013E948(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 1);
        Zako_TurnToPlayer_8005698C(z);

        if (z->animFrame >= ((Type6CUpdateEntry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6C_StartShoot_8013EB00(z);
            Zako_EnableCollision_80051DEC(z);
        }
        break;
    case 4:
        ZakoAI_Type6C_Hover_8013E948(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 1);
        Zako_TurnToPlayer_8005698C(z);
        ZakoAI_Type6C_Shoot_8013E994(z);

        if (((s32 (*)(Zako *, s32))Obj_Countdown_800558AC)(z, -1) == 0 && z->animFrame >= ((Type6CUpdateEntry *)z->animTable)[z->anim].end) {
            z->state = 5;
            z->anim = 3;
            z->animFrame = ((Type6CUpdateEntry *)z->animTable)[z->anim].start;
        }
        break;
    case 5:
        ZakoAI_Type6C_Hover_8013E948(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 1);
        Zako_TurnToPlayer_8005698C(z);
        ZakoAI_Type6C_StartMove_8013E8A0(z);
        break;
    case 6:
        ZakoAI_Type6C_Hover_8013E948(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 0);
        ZakoAI_Type6C_MoveToPathPoint_8013E7CC(z, 0x5A);

        if (z->animFrame >= ((Type6CUpdateEntry *)z->animTable)[z->anim].end) {
            z->state = 7;

            if ((z->flags.w >> 6) & 1) {
                z->anim = 8;
                z->animFrame = ((Type6CUpdateEntry *)z->animTable)[z->anim].start;
            } else {
                z->anim = 5;
                z->animFrame = ((Type6CUpdateEntry *)z->animTable)[z->anim].start;
            }
        }
        break;
    case 7:
        ZakoAI_Type6C_Hover_8013E948(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 0);

        if (ZakoAI_Type6C_MoveToPathPoint_8013E7CC(z, 0x5A) != 0) {
            z->state = 8;

            if ((z->flags.w >> 6) & 1) {
                z->anim = 9;
                z->animFrame = ((Type6CUpdateEntry *)z->animTable)[z->anim].start;
            } else {
                z->anim = 6;
                z->animFrame = ((Type6CUpdateEntry *)z->animTable)[z->anim].start;
            }

            ZakoAI_Type6C_StopLoopSE_8013E26C(z);
            Obj_PlaySE_80055424(z, 0x9F);
        }
        break;
    case 8:
        ZakoAI_Type6C_Hover_8013E948(z);
        ZakoAI_Type6C_Brake_8013E740(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 0);

        if (z->animFrame >= ((Type6CUpdateEntry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6C_StartShoot_8013EB00(z);
        }
        break;
    case 9:
        ZakoAI_Type6C_Emitters_8013E2B0(z, 1);

        if (z->animFrame >= ((Type6CUpdateEntry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6C_StartMove_8013E8A0(z);
            z->unk8F = 0x3C;
        }
        break;
    case 10:
        z->flags.bits.rotMode = 1;
        z->rotX = (z->rotX + 3) % 0x1000;
        z->rotZ = (z->rotZ + 5) % 0x1000;

        if (((Type6CUpdateEntry *)z->animTable)[z->anim].start + 3 < z->animFrame) {
            z->animFrame = ((Type6CUpdateEntry *)z->animTable)[z->anim].start;
        }

        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        if (((D_800AE9D0_rand1 >> 8) & 3) == 0) {
            ZakoAI_Type6C_Emitters_8013E2B0(z, 0);
        }

        ((void (*)(Zako *))ZakoAI_Type6C_DyingBlasts_8013DAC8)(z);

        if (((s32 (*)(Zako *, s32))Obj_Countdown_800558AC)(z, -1) == 0) {
            Zako_Kill_80051EB8(z, 1);
            Zako_DropItems_8005218C(z);
            Obj_PlaySE_80055424(z, 0x6E);
            pos.x = z->posX;
            pos.y = z->posY - 200;
            pos.z = z->posZ;
            Effect_SpawnGlow_8006EDD8((SVECTOR *)&pos, 0, 800, 8);
            pos.y -= 0x80;
            Effect_SpawnRings_800702E4((SVECTOR *)&pos, D_800B1D08_ringTemplate1, 1, 8, (void *)0);
        }
        break;
    }

    ZakoAI_Type6C_DamageEffects_8013EC44(z);
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_ShockFenceInit_8013F360(Unk8013F360 *self) {
    self->loopSE = -1;
    return 0;
}

// Draws 6 rows of 2 bolts and calls Mechanism_ShockFenceHit with the box (object y + 0x100). Seen in the running game (ledger: 2026-10-08-ingame-tests-round2 L6, fence-walk / fence-in): stacked rows of jagged lightning across a gap; Spike inside the box is pushed out and hurt. Looped SE 0x66 plays while Spike (or the camera, in transition 0x18 or radar view) is within 0x1000 of (x, y - sizeY/2, z), 0x100 above the box middle.
s32 Mechanism_ShockFenceUpdate_8013F370(Ctrl *p) {
    RoomObj *sp;
    Box st;
    SVECTOR v0;
    SVECTOR v1;
    s16 i;

    sp = &D_800EC410_game.roomObjs[p->roomObj];
    sp->flags |= 0x8000;
    st.x = sp->x;
    st.y = sp->y + 0x100;
    st.z = sp->z;
    st.sizeX = p->sizeX;
    st.sizeY = p->sizeY;
    st.sizeZ = p->sizeZ;
    Mechanism_ShockFenceHit_8013F6BC(p->mode, &st, 0x80);

    for (i = 0; i < 6; i++) {
        v0.vx = sp->x - p->sizeX;
        v0.vy = sp->y - ((p->sizeY - 0x100) * i) / 6;
        v0.vz = sp->z;
        v1.vx = sp->x + p->sizeX;
        v1.vy = sp->y - ((p->sizeY - 0x100) * i) / 6;
        v1.vz = sp->z;
        Effect_DrawBolt_8006F2D4(&v0, &v1, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
        Effect_DrawBolt_8006F2D4(&v0, &v1, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
    }

    if (D_800EC410_game.transitionReq.b == 0x18 || D_800E69C8_camRadarView == 1) {
        v0 = D_800EC410_game.cameraEye;
    } else {
        v0.vx = D_800EC2A0_player.posX;
        v0.vy = D_800EC2A0_player.posY;
        v0.vz = D_800EC2A0_player.posZ;
    }

    st.y = sp->y - p->sizeY / 2;
    if (Vec_Length_80046638(v0.vx - st.x, v0.vy - st.y, v0.vz - st.z) < 0x1000) {
        if (p->loopSE < 0) {
            p->loopSE = Sound_PlayLooped_800879B8(1, 0x66);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x66, p->loopSE, 0x1000, &st);
        }
    } else if (p->loopSE >= 0) {
        Sound_StopSE_80088144(0x66, p->loopSE);
        p->loopSE = -1;
    }

    return 0;
}

s32 Mechanism_ShockFenceHit_8013F6BC(s16 kind, Box *box, s16 radius) {
    SVECTOR dir;
    VECTOR pos;
    Shape *shape;
    s16 mode;
    s32 size;

    mode = kind;

    if (box->x - box->sizeX < D_800EC2A0_player.posX && D_800EC2A0_player.posX < box->x + box->sizeX &&
        box->y > D_800EC2A0_player.posY && box->y - box->sizeY < D_800EC2A0_player.posY &&
        box->z - box->sizeZ < D_800EC2A0_player.posZ && D_800EC2A0_player.posZ < box->z + box->sizeZ) {
        if (kind == 5) {
            mode = D_800EC2A0_player.posX < box->x;
        } else if (kind == 6) {
            if (D_800EC2A0_player.posZ < box->z) {
                mode = 3;
            } else {
                mode = 2;
            }
        }

        pos.vx = D_800EC2A0_player.posX;
        pos.vy = D_800EC2A0_player.posY;
        pos.vz = D_800EC2A0_player.posZ;
        size = radius;
        dir.vz = 0;
        dir.vy = 0;
        dir.vx = 0;

        switch (mode) {
        case 0:
            dir.vx = 0x1000;
            pos.vx -= 0x40;
            break;
        case 1:
            dir.vx = -0x1000;
            pos.vx += 0x40;
            break;
        case 2:
            dir.vz = 0x1000;
            pos.vz -= 0x40;
            break;
        case 3:
            dir.vz = -0x1000;
            pos.vz += 0x40;
            break;
        case 4:
            dir.vx = D_800EC2A0_player.posX - box->x;
            dir.vy = D_800EC2A0_player.posY - box->y;
            dir.vz = D_800EC2A0_player.posZ - box->z;
            VectorNormalSS(&dir, &dir);
            pos.vx = box->x;
            pos.vy = box->y;
            pos.vz = box->z;
            size = box->sizeX;
            break;
        }

        shape = Collision_AllocShape_80072280();
        if (shape != 0) {
            shape->unk18 = dir;
            shape->x = pos.vx;
            shape->y = pos.vy;
            shape->z = pos.vz;
            shape->unk24 = 0x401;
            shape->radius = size;
            shape->flags = 0x202;
            Collision_Set_80071EA4(6, shape, 0);
        }
    }

    return 0;
}
