// specter_land_room53_mechanism.c: Specter Land room 0x53's mechanisms (debris, the boss trigger, the step lift),
// 0x80140D60-0x80141830, Mechanism_DebrisInit_80140D60 .. Mechanism_StepLiftUpdate_801416D8 in address order (7
// functions). One of the developers' original files, recovered from the link layout: it starts right after the data of
// the object before it (0x80140274-0x80140D60, specter_land_room53_boss.c's); it runs to the end of the module's code,
// where the data begins (build/tu-map/bns.tsv). None of its other function starts is 16-aligned, and every object
// starts 16-aligned here, so nothing inside can begin another object. Mechanism_DebrisInit was data words in the
// disassembly until 2026-10-24 (docs/hidden-code.md); it is the same code as bns.0B9000's and bns.0A3000's
// Mechanism_DebrisInit. The file name is ours: no string in the module names a source file. One setting builds the
// whole file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned for each of its functions
// (tools/compiler_assignments.json).
#include "ctx.h"
#include "room53boss.h"
#include "inline_n.h"
#include "game.h"
#include "player.h"
#include "roomobj.h"

#define RND ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8)

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4s;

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

typedef struct Unk8014149C {
    s16 type;                           // Mechanism.type
    s16 state;                          // Mechanism.state: loaded from unk8; a 5 becomes 2 unless Save_ProgressByte(3) is 5
    s16 roomObj;                        // Mechanism.roomObj
    s16 unk6;
    u16 unk8;
} Unk8014149C;

typedef struct Obj {
    s16 type;                           // Mechanism.type
    s16 state;
    s16 index;
} Obj;

typedef struct Effect {
    s32 type;
    s32 x;
    s32 y;
    s32 z;
    s32 r;                              // trigger zone r (Room_CheckTriggerZones Zone.r): distance limit when checked with mode 0; 0x800 here
    s32 hx;                             // trigger zone hx (Zone.hx): half size x of box zones; type-0 zones (this one, 0x200) use it as the distance limit when checked with mode != 0
    s32 hy;                             // trigger zone hy (Zone.hy): half size y of box zones; unread for the type-0 zone set here
    s32 hz;                             // trigger zone hz (Zone.hz): half size z of box zones; unread for the type-0 zone set here
    s32 room;                           // destination room (0x56)
    s32 entrance;                       // entrance in the destination room (0)
} Effect;

typedef struct Actor {
    s16 type;                           // Mechanism.type
    s16 state;
    s16 index;
    s16 riderLatch;                     // set 1 when a run starts; a run starts only while 0; cleared whenever Spike is not standing on it (state 0); at the end of a run = whether he stands on it
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 stopStep;                       // the run ends (flags mode 1, state 0, SE 0x9C) when RoomObj.unk32 reaches stopStep * 2 + 1
    s16 seStep1;                        // SE 0x9C also plays when RoomObj.unk32 equals seStep1 * 2 + 1 (state 3)
    s16 seStep2;                        // second step that plays SE 0x9C (see seStep1)
} Actor;

extern Room53BossDebris D_80141880_debris[16];
extern u16 D_800AE9D0_rand1;
extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern Player D_800EC2A0_player;
extern s16 D_800EC2F8_playerFloorObj;
extern u16 D_800E6A7E_zako0Status;

extern s16 Ground_GetHeight_80043420(s16 x, s16 y, s16 z);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void Effect_Spawn_80069918(s32, void *);
extern void Sound_PlaySE_800878D0(s32);
extern void memset(void *dst, s32 val, s32 len);
extern void Effect_SpawnGlow_8006EDD8(Vec4s *p, s32 a, s32 b, s32 c);
extern s32 Save_ProgressByte_8009648C(s32);
extern void Sound_SetBGMVolume_80086488(s32, s32);
extern void Cutscene_Request_8009B890(s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void SpecterLand_Room53Boss_Activate_8013FC74(void);
extern void Player_SetMode_8007B3D4(s32);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_DebrisInit_80140D60(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        D_80141880_debris[i].life = 0;
    }

    return 0;
}

void Mechanism_DebrisSpawn_80140D88(Vec4s *p, s32 n) {
    s32 i;
    s32 count;
    s16 groundY;
    u16 x;
    u16 y;
    u16 z;

    count = n;
    x = p->x;
    y = p->y;
    z = p->z;
    groundY = Ground_GetHeight_80043420(p->x, p->y, p->z);

    for (i = 15; i >= 0; i--) {
        if (D_80141880_debris[i].life == 0) {
            D_80141880_debris[i].life = (RND & 0x1F) + 0x28;
            D_80141880_debris[i].floor = groundY;
            D_80141880_debris[i].x = x + ((s32)(RND - 0x80) / 4);
            D_80141880_debris[i].y = y - ((s32)(RND - 0x80) / 4);
            D_80141880_debris[i].z = z + ((s32)(RND - 0x80) / 4);
            D_80141880_debris[i].vx = (s8)((s32)(RND - 0x80) / 8);
            D_80141880_debris[i].vy = (s8)(-(RND & 0x1F) - 0x18);
            D_80141880_debris[i].vz = (s8)((s32)(RND - 0x80) / 8);

            if (--count == 0) {
                break;
            }
        }
    }
}

// The pool's init is 0x80140D60, a 10-instruction function that the segment dump keeps inside T_80140280 (no C file).
s32 Mechanism_DebrisUpdate_80140F78(void) {
    Scratch *sp = (Scratch *)0x1F800000;
    Room53BossDebris *p;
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
        p = &D_80141880_debris[i];
        if (p->life != 0) {
            p->life--;
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            p->vy += 4;

            if (p->y > p->floor) {
                p->y = p->floor;
                p->vy = -p->vy / 3;
                Effect_Spawn_80069918(4, p);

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

// Called from main's handler for types 0x3A and 0x43 (ZakoAI_Type3A_43) in rooms other than 0x51/0x52. Same C as the
// 0x8013D6B8 burst in bns.0A3000 (DefeatBurst) and bns.0B9000 (BreakBurst); each calls its own module's debris spawner.
void ZakoAI_Type3A_BreakBurst_80141418(s16 x, s16 y, s16 z) {
    Vec4s pos;

    memset(&pos, 0, 8);
    pos.x = x;
    pos.y = y - 0x60;
    pos.z = z;
    Mechanism_DebrisSpawn_80140D88(&pos, 0x10);
    Effect_Spawn_80069918(0x112, &pos);
    Effect_SpawnGlow_8006EDD8(&pos, 5, 0x80, 0);
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_BossTriggerInit_8014149C(Unk8014149C *self) {
    s16 mode;

    self->state = self->unk8;
    self->unk6 = 0;
    mode = self->state;
    if (mode == 5) {
        if (Save_ProgressByte_8009648C(3) != mode) {
            self->state = 2;
        }
    }

    return 0;
}

// State 3 calls Game_Transition(0x1F): Game_InGame turns exit reason 31 into game mode 0x1A with cutscene 8 (SFIN_D2). Nothing here sets state 4 (it comes from the entry's initial state unk8, or Mechanism_Signal 9 with value 3); once no cutscene is active it turns the first type-3 trigger zone into a type-0 zone at Spike's position that leads to room 0x56, entrance 0.
s32 Mechanism_BossTriggerUpdate_801414F8(Obj *self) {
    Effect *e;
    s32 i, n;
    Effect *list;

    switch (self->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == self->index) {
            self->state = 1;
            Sound_SetBGMVolume_80086488(2, 0x28);
            Cutscene_Request_8009B890(9);
        }
        break;
    case 1:
        if (Cutscene_IsActive_8009B880() == 0) {
            Sound_SetBGMVolume_80086488(0, 0);
            self->state = 3;
            SpecterLand_Room53Boss_Activate_8013FC74();
        }
        break;
    case 2:
        if (D_800EC2F8_playerFloorObj == self->index) {
            self->state = 3;
            SpecterLand_Room53Boss_Activate_8013FC74();
        }
        break;
    case 3:
        if (D_800E6A7E_zako0Status == 1) {
            self->state = 5;
            Player_SetMode_8007B3D4(0xB);
            Game_Transition_8005D130(0x1F, D_800EC410_game.room, D_800EC410_game.entrance);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            self->state = 5;
            Sound_SetBGMVolume_80086488(0, 0);
            Player_SetMode_8007B3D4(0xB);
            n = D_800EC410_game.triggerZoneCount;
            list = D_800EC410_game.triggerZones;

            for (i = 0; i < n; i++) {
                e = &list[i];
                if (e->type == 3) {
                    e->type = 0;
                    e->x = D_800EC2A0_player.posX;
                    e->y = D_800EC2A0_player.posY;
                    e->z = D_800EC2A0_player.posZ;
                    e->r = 0x800;
                    e->hx = 0x200;
                    e->hy = 0x200;
                    e->hz = 0x200;
                    e->room = 0x56;
                    e->entrance = 0;
                    break;
                }
            }
        }
        break;
    case 5:
        break;
    }

    return 0;
}

s32 Mechanism_StepLiftUpdate_801416D8(Actor *self) {
    RoomObj *obj;
    s16 state;
    s16 idx;
    s16 frame;

    idx = self->index;
    state = self->state;
    obj = D_800EC410_game.roomObjs + idx;

    switch (state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == idx) {
            if (self->riderLatch == 0) {
                obj->flags = (obj->flags & 0xFFF0) | 2;
                self->riderLatch = 1;
                self->state = 3;
                Sound_PlaySEAt_80087AF8(0x9C, obj);
            }
        } else {
            self->riderLatch = 0;
        }
        break;
    case 3:
        frame = obj->unk32;
        if ((frame == (self->seStep1 * 2) + 1) || (frame == (self->seStep2 * 2) + 1)) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }

        if (obj->unk32 >= (self->stopStep * 2) + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 0;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
            self->riderLatch = (D_800EC2F8_playerFloorObj == self->index);
        }
        break;
    }

    return 0;
}
