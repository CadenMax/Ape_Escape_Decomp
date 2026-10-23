// model_mid.c: drawing models, the middle of their original file (model.c): drawing the room's models,
// lighting a model's colours (plain, with a CLUT offset, unlit), drawing a room model, walking a prim list
// and the G3 / G4 emitters, 0x80016F54-0x80018EC0, RoomModels_Draw .. Model_EmitG4 in address order. The
// link layout shows one original file from Model_CopyNthFace at 0x80015F90 to Model_SubdivFT4 (nop padding
// on both sides: 2 words after Matrix_Copy, 1 before Ot_SkipEmptyRuns at 0x8001F3C0, no boundary in
// between); it is split in three only because no single setting of this build reproduces all of it:
// RoomModels_Draw and Model_EmitG4 need MASPSX (RoomModels_Draw also the default register count), while
// Model_CopyNthFace and the FT3/GT3/FT4/GT4 emitters need -mhard-float with GNU as. This part builds with
// 2.8.1 -O2 -G0 and MASPSX.
#include "ctx.h"
#include "game.h"
#include "roommodel.h"
#include "player.h"
#include "roomgrid.h"
#include "tag24.h"

// gte_SetTransVectorI (include/gte_extra.h): gte_SetTransVector with the SetTransMatrix interleave (lw,lw,ctc2,lw,ctc2,ctc2)
// gte_strgb_r (include/gte_extra.h): SWC2 RGB2 through a register operand, no memory clobber

//  RFC/GFC/BFC (control regs 21-23) written one at a time from a general
// register -- local, gte_extra.h style (gte_ldfcdir writes all three at once)
#define gte_ldRFC( r0 ) __asm__ volatile ( \
        "ctc2   %0, $21"                    \
        :                                   \
        : "r"( r0 ) )
#define gte_ldGFC( r0 ) __asm__ volatile ( \
        "ctc2   %0, $22"                    \
        :                                   \
        : "r"( r0 ) )
#define gte_ldBFC( r0 ) __asm__ volatile ( \
        "ctc2   %0, $23"                    \
        :                                   \
        : "r"( r0 ) )
#define gte_ldsxy012( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $12;"                             \
        "nop;"                                        \
        "mtc2   %1, $13;"                             \
        "nop;"                                        \
        "mtc2   %2, $14"                              \
        :                                             \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )
#define gte_ldsz1_m( r0 ) __asm__ volatile ( "lwc2   $17, %0" : : "m"( *(r0) ) )
#define gte_ldsz2_m( r0 ) __asm__ volatile ( "lwc2   $18, %0" : : "m"( *(r0) ) )
#define gte_ldsz3_m( r0 ) __asm__ volatile ( "lwc2   $19, %0" : : "m"( *(r0) ) )
#define gte_ldrgb0_m( r0 ) __asm__ volatile ( "lwc2   $20, %0" : : "m"( *(r0) ) )
#define gte_ldrgb1_m( r0 ) __asm__ volatile ( "lwc2   $21, %0" : : "m"( *(r0) ) )
#define gte_ldrgb2_m( r0 ) __asm__ volatile ( "lwc2   $22, %0" : : "m"( *(r0) ) )
#define gte_stotz_m( r0 ) __asm__ volatile ( "swc2   $7, %0" : "=m"( *(r0) ) )

// The Game fields above +0x8000, read through D_800F4410_gameHi (= D_800EC410_game + 0x8000).
typedef struct GameHi {
    u8 pad0[0x262];
    u16 cameraEyeY;                     // Game.cameraEye.vy (game.h:179)
} GameHi;

// The scratchpad (0x1F800000) as RoomModels_Draw_80016F54 sets it up for the emitters.
typedef struct RoomDrawScratch {
    u8 pad0[0x3C0];
    u16 fogScale;                       // copy of D_800EC060_roomGrid.fogScale for the prim emitters
    u16 fogStart;                       // copy of D_800EC060_roomGrid.fogStart
    u16 unk3C4;                         // clut offset the emitters add to textured prims (0 here)
    u16 unk3C6;
    SVECTOR v;
    VECTOR p;
    MATRIX m;
} RoomDrawScratch;

// A model header as Model_Draw_80017CF4 and Model_DrawWithClut_80017DB4 read it: the colour count.
typedef struct ColourCountHdr {
    s8 pad0[8];
    u16 colourCount;                    // colour count
} ColourCountHdr;

// A model's words as Model_Draw_80017CF4 and Model_DrawWithClut_80017DB4 read them.
typedef struct LitModel {
    ColourCountHdr *model;              // model header
    CVECTOR *colours;                   // CVECTOR colours lit into the scratchpad
    void *prims;                        // polygon list
} LitModel;

// The scratchpad (0x1F800000) as Model_Draw_80017CF4 and Model_DrawWithClut_80017DB4 fill it: the lit colours, then the emitters' settings.
typedef struct EmitScratch {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u16 clutOffset;                     // added into each textured prim's clut (clutOffset << 16 onto the u0/v0/clut word) by the emitters
    u16 uvOffset;                       // added to each vertex's u/v halfword by Model_EmitGT4 (low byte u, high byte v; Radar_UpdateGadget scrolls v by the frame counter)
    s8 pad3C8[0x3F4 - 0x3C8];
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} EmitScratch;

// A model header as Model_DrawFlags0_80017E7C reads it.
typedef struct {
    u8 pad[0xE];
    u16 count;
} Flags0Hdr;

// A model's words as Model_DrawFlags0_80017E7C reads them.
typedef struct {
    Flags0Hdr *hdr;
    u32 *colors;
    s32 prims;                          // polygon list
} Flags0Model;

// The scratchpad (0x1F800000) as Model_DrawFlags0_80017E7C sets it.
typedef struct {
    u8 pad0[0x3C4];
    u16 clutOffset;                     // added into each textured prim's clut (clutOffset << 16 onto the u0/v0/clut word) by the emitters
    u16 uvOffset;                       // added to each vertex's u/v halfword by Model_EmitGT4 (low byte u, high byte v; Radar_UpdateGadget scrolls v by the frame counter)
    u8 pad1[0x2C];
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} Flags0Scratch;

// A room model header as RoomModel_Draw_80017F1C reads it: colour frames.
typedef struct {
    u32 flags;
    u16 nframes;
    u8 pad6[6];
    u16 tblofs;
    u16 count;
} RoomDrawHdr;

// A placed room model as RoomModel_Draw_80017F1C reads it (RoomModel, include/roommodel.h).
typedef struct {
    RoomDrawHdr *hdr;
    u32 *colors;
    u8 *prims;
    u8 padC[0xC];
    u16 frame;
} DrawnRoomModel;

// The scratchpad (0x1F800000) as RoomModel_Draw_80017F1C fills it.
typedef struct {
    u32 cols[0xF0];
    u16 fogScale;                       // copy of D_800EC060_roomGrid.fogScale for the prim emitters
    u16 fogStart;                       // copy of D_800EC060_roomGrid.fogStart
    u16 unk3C4;                         // clut offset the emitters add to textured prims (0 here)
    u16 unk3C6;
    s8 pad3C8[0x3F4 - 0x3C8];
    u8 unk3F4;                          // emit flags the prim emitters test (arg3 here)
} RoomColourScratch;

// A projected vertex (D_800E7DC0_projVerts): screen xy and depth.
typedef struct {
    u32 sxy;
    s32 sz;
} ProjVert;

// The scratchpad (0x1F800000) as Model_EmitG3_80018270 uses it.
typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u8 pad3C4[4];
    u8 ci[4];
    DVECTOR sxy[3];
    u8 pad3D8[4];
    s32 otz;
    s32 opz;
    u8 pad3E4[4];
    u8 w0[4];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} EmitG3Scratch;

// The head of a prim record of a model's prim list.
typedef struct {
    u8 b0, b1, b2, code;
    u32 w1;
    u32 w2;
    u32 cols;
} PrimPkt;

// EmitG3Scratch's address, kept as a pointer or an integer.
typedef union { EmitG3Scratch *p; u32 i; } EmitG3ScratchPtr;

// The scratchpad (0x1F800000) as Model_EmitG4_80018624 uses it.
typedef struct {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u8 pad3C4[4];
    u8 ci[4];
    DVECTOR sxy[4];
    s32 otz;
    s32 opz;
    s32 opz2;
    u8 w0[4];
    volatile u16 idx[4];                // volatile: each read is a fresh lhu sign-extended with sll/sra (combine cannot fold a volatile load into lh); needed for the byte match
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
    u8 clip;
} EmitG4Scratch;

// EmitG4Scratch's address, kept as a pointer or an integer.
typedef union { EmitG4Scratch *p; u32 i; } EmitG4ScratchPtr;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern MATRIX D_800E7980_viewMatrix;
extern s32 D_800E7DC0_projVerts[];
extern RoomModel *D_800B4E24_roomModels;
extern MATRIX D_800AE920_identityMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern MATRIX D_800EC090_viewCameraRotMatrix;
extern GameHi D_800F4410_gameHi;
extern u16 D_800EC084_fogScale;
extern u8 *D_800EC414_gamePrim;

void RoomModel_Draw_80017F1C(void *ot, void *verts, DrawnRoomModel *m, s32 emitFlags);
void Model_EmitPrims_800180D8(void *ot, u8 *p, void *verts);
PrimPkt *Model_EmitG3_80018270(u32 *ot0, PrimPkt *p, ProjVert *v);
PrimPkt *Model_EmitG4_80018624(u32 *ot, PrimPkt *p, ProjVert *v);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern s32 Room_AreaMaskAt_8004628C(s32, s32, s32, s32);
extern void RoomModel_ProjectTurned_800162B4(RoomModel *, void *);
extern void RoomModel_ProjectMorph_800168E8(RoomModel *, void *);
extern void RoomModel_StepFrame_80016E88(RoomModel *);
extern void Model_DrawFlags7_8001A434(void *, void *, RoomModel *);
extern void RoomModel_Project_8001610C(RoomModel *, MATRIX *, void *);
extern void Effect_SpawnPuff_8006D5A8(void *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern u8 *Model_EmitF3_80018EC0(void *, u8 *, void *);
extern u8 *Model_EmitFT3_8001980C(void *, u8 *, void *);
extern u8 *Model_EmitF4_800191F8(void *, u8 *, void *);
extern u8 *Model_EmitFT4_8001A5B8(void *, u8 *, void *);
extern u8 *Model_EmitGT3_80019DFC(void *, u8 *, void *);
extern u8 *Model_EmitGT4_8001B3EC(void *, u8 *, void *);


void RoomModels_Draw_80016F54(void) {
    u8 *base;
    s32 far;
    s32 fl;
    s32 i;
    s32 mask;
    u32 w;
    void *cam;
    s32 r;
    s32 z;
    s32 d;
    s32 t;
    void *pv;
    GameHi *st;
    MATRIX *vm; // the view matrix for case 3; never gets a register, so each use reloads the constant

    base = (u8 *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    far = D_800EC060_roomGrid.modelFarZ;
    SetRotMatrix((MATRIX *)(D_800E7DC0_projVerts - 0x110));
    SetTransMatrix((MATRIX *)(D_800E7DC0_projVerts - 0x110));
    {
    RoomDrawScratch *sc = (RoomDrawScratch *)0x1F800000;
    sc->unk3C6 = 0;
    sc->unk3C4 = 0;
    i = D_800EC410_game.modelCount - 1;
    sc->fogScale = D_800EC060_roomGrid.fogScale;
    sc->fogStart = D_800EC060_roomGrid.fogStart;
    mask = Room_AreaMaskAt_8004628C(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ, 1);
    mask |= Room_AreaMaskAt_8004628C(D_800EC410_game.cameraEye.vx, D_800EC410_game.cameraEye.vy, D_800EC410_game.cameraEye.vz, 1);
    fl = *(u32 *)D_800EC410_game.roomHeader & 4;

    while (i >= 0) {
        // set per model so loop.c hoists its %hi first (the case 3 %hi then merges into it)
        vm = &D_800E7980_viewMatrix;
        w = *D_800B4E24_roomModels[i].model;

        if (!(D_800B4E24_roomModels[i].areaMask & mask)) {
            i--;
            continue;
        }

        switch (w & 0xFF) {
        case 4:
        case 5:
            {
            void *cam45;
            s32 four;
            four = 4;
            st = &D_800F4410_gameHi;
            // the do/while(0) nest only shifts loop.c's hoisting thresholds; needed for the byte match
            do { do { cam45 = (u8 *)&D_800E7980_viewMatrix + 0x440; } while (0); } while (0);

            do {
                gte_SetTransMatrix(&D_800AE920_identityMatrix);
                sc->v.vz = 0;
                sc->v.vy = 0;
                sc->v.vx = 0;

                if ((w & 0xFF) == four) {
                    sc->v.vy = -st->cameraEyeY;
                } else {
                    sc->v.vy = 0;
                }

                sc->fogScale = 0;
                RoomModel_ProjectTurned_800162B4(&D_800B4E24_roomModels[i], cam45);
                Model_DrawFlags7_8001A434(base + 0x3FFC, cam45, &D_800B4E24_roomModels[i]);
                // same address as &D_800E7980_viewMatrix; the other symbol keeps this %hi local (built in a0)
                SetTransMatrix((MATRIX *)(D_800E7DC0_projVerts - 0x110));
                i--;
                if (i < 0) {
                    break;
                }

                w = *D_800B4E24_roomModels[i].model;
            } while ((w & 0xFF) - 4 < 2);

            sc->fogScale = D_800EC084_fogScale;
            }
            break;
        case 0:
        default:
            do { void *camL;

                *(u32 *)&sc->v.vz = *(u32 *)&D_800B4E24_roomModels[i].posZ;

                if (*(u16 *)&sc->v.pad & mask) {
                    *(u32 *)&sc->v.vx = *(u32 *)&D_800B4E24_roomModels[i].posX;
                    gte_ldv0(&sc->v);
                    gte_rtv0tr();
                    // do/while(0) nest: loop depth only, for loop.c's hoisting thresholds; needed for the byte match
                    if (w & 0x1000) {
                        do { do { camL = (void *)0x1F800080; } while (0); } while (0);
                    } else {
                        camL = D_800E7DC0_projVerts;
                    }

                    gte_stlvnl(&sc->p);
                    { s32 z;
                    r = (w >> 28) << 9;
                    t = r + 0x200;
                    z = sc->p.vz;
                    d = z + t;
                    if (d >= 0 && d >= sc->p.vx * 2 && d >= -sc->p.vx * 2 && d >= sc->p.vy * 3 &&
                        d >= -sc->p.vy * 3 && (far >= z - r || (w & 0xF00) == 0xF00)) {
                        if ((w & 0x300000) && !(w & 0x2000)) {
                            RoomModel_StepFrame_80016E88(&D_800B4E24_roomModels[i]);
                        }

                        if (w & 0x200000) {
                            RoomModel_ProjectMorph_800168E8(&D_800B4E24_roomModels[i], camL);
                        } else {
                            RoomModel_ProjectTurned_800162B4(&D_800B4E24_roomModels[i], camL);
                        }

                        RoomModel_Draw_80017F1C(base + ((w >> 12) & 0xF0), camL, (DrawnRoomModel *)&D_800B4E24_roomModels[i], fl | ((w >> 24) & 0xF));
                    }
                    }
                }

                i--;
                if (i < 0) {
                    break;
                }

                w = *D_800B4E24_roomModels[i].model;
            } while ((w & 0xFF) == 0);
            break;
        case 7: {
            s32 off = i << 5;
            do {

                *(u32 *)&sc->v.vz = *(u32 *)&(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).posZ;

                if (*(u16 *)&sc->v.pad & mask) {
                    *(u32 *)&sc->v.vx = *(u32 *)&(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).posX;
                    gte_ldv0(&sc->v);
                    gte_rtv0tr();
                    gte_stlvnl(&sc->p);
                    z = sc->p.vz;
                    d = z + ((w >> 28) << 9);
                    // goto next7: folding these tests into the frustum if inverts the
                    // first branch (bgez/j instead of bltz) -- needed for the byte match
                    if ((w & 0xF00) == 0xF00) {
                        if (d < 0) {
                            goto next7;
                        }
                    } else if (d < 0 || far < z) {
                        goto next7;
                    }

                    if (d >= sc->p.vx * 2 && d >= -sc->p.vx * 2 && d >= sc->p.vy * 3 && d >= -sc->p.vy * 3) {
                        if (w & 0x1000) {
                            cam = (void *)0x1F800080;
                        } else {
                            cam = D_800E7DC0_projVerts;
                        }

                        RoomModel_ProjectTurned_800162B4(&(*(RoomModel *)((u8 *)D_800B4E24_roomModels + off)), cam);
                        RoomModel_Draw_80017F1C(base + 0x10, cam, (DrawnRoomModel *)&(*(RoomModel *)((u8 *)D_800B4E24_roomModels + off)), fl);
                    }
                }

            next7:
                off -= 32;
                i--;
                if (i < 0) {
                    break;
                }

                w = *(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).model;
            } while ((w & 0xFF) == 0);
            }
            break;
        case 1:
            pv = &sc->p;
            { s32 off = i << 5;
            do {

                *(u32 *)&sc->v.vz = *(u32 *)&(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).posZ;

                if (*(u16 *)&sc->v.pad & mask) {
                    *(u32 *)&sc->v.vx = *(u32 *)&(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).posX;
                    gte_ldv0(&sc->v);
                    gte_rtv0tr();
                    gte_stlvnl(pv);
                    d = sc->p.vz + ((w >> 28) << 9);
                    if (d >= 0 && far >= d && d >= sc->p.vx * 2 && d >= -sc->p.vx * 2 &&
                        d >= sc->p.vy * 3 && d >= -sc->p.vy * 3) {
                        gte_SetRotMatrix(&D_800AF180_aspectMatrix);
                        gte_SetTransVectorI(pv);
                        sc->v.vz = 0;
                        sc->v.vy = 0;
                        sc->v.vx = 0;

                        if (w & 0x1000) {
                            cam = (void *)0x1F800080;
                        } else {
                            cam = D_800E7DC0_projVerts;
                        }

                        RoomModel_ProjectTurned_800162B4((RoomModel *)((u8 *)D_800B4E24_roomModels + off), cam);
                        RoomModel_Draw_80017F1C(base, cam, (DrawnRoomModel *)((u8 *)D_800B4E24_roomModels + off), fl | ((w >> 24) & 0xF));
                        gte_SetRotMatrix(&D_800E7980_viewMatrix);
                        gte_SetTransMatrix(&D_800E7980_viewMatrix);
                    }
                }

                off -= 32;
                i--;
                if (i < 0) {
                    break;
                }

                w = *(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).model;
            } while ((w & 0xFF) == 1);
            }
            break;
        case 8:
            pv = &sc->p;
            { s32 off = i << 5;
            do {

                *(u32 *)&sc->v.vz = *(u32 *)&(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).posZ;

                if (*(u16 *)&sc->v.pad & mask) {
                    *(u32 *)&sc->v.vx = *(u32 *)&(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).posX;
                    gte_ldv0(&sc->v);
                    gte_rtv0tr();
                    gte_stlvnl(pv);
                    { s32 zz = sc->p.vz;
                    d = zz + ((w >> 28) << 9);
                    if (d >= 0 && far >= zz && d >= sc->p.vx * 2 && d >= -sc->p.vx * 2 &&
                        d >= sc->p.vy * 3 && d >= -sc->p.vy * 3) {
                        gte_SetRotMatrix(&D_800EC090_viewCameraRotMatrix);
                        gte_SetTransVectorI(pv);
                        sc->v.vz = 0;
                        sc->v.vy = 0;
                        sc->v.vx = 0;

                        if (w & 0x1000) {
                            cam = (void *)0x1F800080;
                        } else {
                            cam = D_800E7DC0_projVerts;
                        }

                        RoomModel_ProjectTurned_800162B4((RoomModel *)((u8 *)D_800B4E24_roomModels + off), cam);
                        RoomModel_Draw_80017F1C(base, cam, (DrawnRoomModel *)((u8 *)D_800B4E24_roomModels + off), fl | ((w >> 24) & 0xF));
                        gte_SetRotMatrix(&D_800E7980_viewMatrix);
                        gte_SetTransMatrix(&D_800E7980_viewMatrix);
                    }
                }
                }

                off -= 32;
                i--;
                if (i < 0) {
                    break;
                }

                w = *(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).model;
            } while ((w & 0xFF) == 8);
            }
            break;
        case 3:
            pv = &sc->m;
            { s32 off = i << 5;
            do {

                *(u32 *)&sc->v.vz = *(u32 *)&(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).posZ;

                if (*(u16 *)&sc->v.pad & mask) {
                    *(u32 *)&sc->v.vx = *(u32 *)&(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).posX;
                    gte_ldv0(&sc->v);
                    gte_rtv0tr();
                    gte_stlvnl(&sc->p);
                    { s32 zz = sc->p.vz;
                    d = zz + ((w >> 28) << 9);
                    if (d >= 0 && far >= zz && d >= sc->p.vx * 2 && d >= -sc->p.vx * 2 &&
                        d >= sc->p.vy * 3 && d >= -sc->p.vy * 3) {
                        sc->m = *(MATRIX *)(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).rotOrMtx;
                        sc->m.t[0] = (*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).posX;
                        sc->m.t[1] = (*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).posY;
                        sc->m.t[2] = (*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).posZ;
                        CompMatrix(&D_800E7980_viewMatrix, pv, pv);

                        if ((w & 0x102000) == 0x100000) {
                            RoomModel_StepFrame_80016E88((RoomModel *)((u8 *)D_800B4E24_roomModels + off));
                        }

                        if (w & 0x1000) {
                            cam = (void *)0x1F800080;
                        } else {
                            cam = D_800E7DC0_projVerts;
                        }

                        RoomModel_Project_8001610C((RoomModel *)((u8 *)D_800B4E24_roomModels + off), &sc->m, cam);
                        RoomModel_Draw_80017F1C(base + ((w >> 12) & 0xF0), cam, (DrawnRoomModel *)((u8 *)D_800B4E24_roomModels + off), fl | ((w >> 24) & 0xF));
                        SetRotMatrix(vm);
                        SetTransMatrix(vm);
                    }
                }
                }

                off -= 32;
                i--;
                if (i < 0) {
                    break;
                }

                w = *(*(RoomModel *)(off + (u32)D_800B4E24_roomModels)).model;
            } while ((w & 0xFF) == 3);
            }
            break;
        case 16:
            pv = &sc->v;
            do { s32 *gp0;
                ((u32 *)&sc->v)[1] = *(u32 *)&D_800B4E24_roomModels[i].posZ;
                gp0 = (s32 *)&D_800EC410_game.frame;
                *(u32 *)&sc->v.vx = *(u32 *)&D_800B4E24_roomModels[i].posX;
                gte_ldv0(pv);
                gte_rtv0tr();
                gte_stlvnl(&sc->p);
                { s32 zz = sc->p.vz;
                d = zz + ((w >> 28) << 9);
                if (d >= 0 && far >= zz && d >= sc->p.vx * 2 && d >= -sc->p.vx * 2 &&
                    d >= sc->p.vy * 3 && d >= -sc->p.vy * 3 && (*gp0 & 1)) {
                    Effect_SpawnPuff_8006D5A8(&D_800B4E24_roomModels[i].posX);
                }
                }

                i--;
                if (i < 0) {
                    break;
                }

                w = *D_800B4E24_roomModels[i].model;
            } while ((w & 0xFF) == 16);
            break;
        }
    }
    }
}

// Lights the model's vertex colours (GTE colour calc into the scratchpad) and
// emits its polygons into ordering table `ot` via Model_EmitPrims.
void Model_Draw_80017CF4(void *ot, void *verts, LitModel *mdl) {
    EmitScratch *s;
    CVECTOR *src;
    void *p;
    s32 i;
    s32 n;

    s = (EmitScratch *)0x1F800000;
    n = mdl->model->colourCount;
    p = mdl->prims;
    src = mdl->colours;

    for (i = 0; i < n; i++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[i]);
        gte_cc();
        gte_strgb(&s->cols[i]);
    }

    s->uvOffset = 0;
    s->clutOffset = 0;
    s->emitFlags = 2;
    s->fogScale = D_800EC060_roomGrid.fogScale;
    s->fogStart = D_800EC060_roomGrid.fogStart;
    Model_EmitPrims_800180D8(ot, p, verts);
}

// Model_Draw_80017CF4 with emit flags 6 (scratch +0x3F4) and clut offset clut (scratch +0x3C4, added into each textured prim's clut word). Callers: Monkey_Draw (lampClut + variant, or 0 at lod 3), Capture_Draw, Title_DrawScene, MessageObj_DrawAll_80071A58.
void Model_DrawWithClut_80017DB4(void *ot, void *verts, LitModel *mdl, s32 clut) {
    EmitScratch *s;
    CVECTOR *src;
    void *p;
    s32 i;
    s32 n;

    s = (EmitScratch *)0x1F800000;
    p = mdl->prims;
    s->uvOffset = 0;
    s->clutOffset = clut;
    s->emitFlags = 6;
    s->fogScale = D_800EC060_roomGrid.fogScale;
    s->fogStart = D_800EC060_roomGrid.fogStart;
    n = mdl->model->colourCount;
    src = mdl->colours;

    for (i = 0; i < n; i++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[i]);
        gte_cc();
        gte_strgb(&s->cols[i]);
    }

    Model_EmitPrims_800180D8(ot, p, verts);
}

// Like RoomModel_Draw's non-animated path: lights header +0xE vertex colours into the scratchpad with emit mode 0, then Model_EmitPrims. Callers: Effect_UpdateDebris, bns.0B0000.
void Model_DrawFlags0_80017E7C(void *ot, MATRIX *verts, Flags0Model *model) {
    Flags0Scratch *scr;
    u32 *src;
    u32 *dst;
    s32 i;
    s32 n;
    s32 prims;

    prims = model->prims;
    scr = (Flags0Scratch *)0x1F800000;
    scr->emitFlags = 0;
    scr->uvOffset = 0;
    scr->clutOffset = 0;

    n = model->hdr->count;
    src = model->colors;
    dst = (u32 *)0x1F800000;

    for (i = 0; i < n; i++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[i]);
        gte_cc();
        gte_strgb(&dst[i]);
    }

    Model_EmitPrims_800180D8(ot, (u8 *)prims, verts);
}

void RoomModel_Draw_80017F1C(void *ot, void *verts, DrawnRoomModel *m, s32 emitFlags) {
    RoomColourScratch *s;
    RoomDrawHdr *h;
    u8 *prims;
    u32 *a;
    u32 *b;
    u32 c;
    u32 k;
    u16 f;
    s32 i;
    s32 n;

    prims = m->prims;
    h = m->hdr;
    s = (RoomColourScratch *)0x1F800000;
    ((RoomColourScratch *)0x1F800000)->unk3F4 = emitFlags;
    s->unk3C6 = 0;
    s->unk3C4 = 0;

    if (h->flags & 0x100000) {
        u16 *tbl = (u16 *)((u32 *)h + h->tblofs);
        u32 fr = m->frame;

        if (h->flags & 0x2000) {
            k = fr;
        } else {
            k = tbl[fr + 1];
        }

        f = k >> 12;
        a = &m->colors[f * h->count];

        if (f == h->nframes - 1) {
            b = m->colors;
        } else {
            b = &a[h->count];
        }

        k &= 0xFFF;
        n = h->count;
        for (i = 0; i < n; i++) {
            c = *b;
            gte_ldRGB(*a);
            { u32 t; t = (c << 4) & 0xFF0; gte_ldRFC(t);
            t = (c >> 4) & 0xFF0; gte_ldGFC(t);
            t = (c >> 12) & 0xFF0; gte_ldBFC(t); }
            gte_lddp_n(k);
            gte_dpcs();
            a++;
            b++;
            gte_strgb(&s->cols[i]);
        }

        gte_ldRFC(D_800EC060_roomGrid.fogColour.r);
        gte_ldGFC(D_800EC060_roomGrid.fogColour.g);
        gte_ldBFC(D_800EC060_roomGrid.fogColour.b);
    } else {
        {
        u32 *cc = m->colors;

        for (i = 0; i < h->count; i++) {
            gte_ldirv(0x1000, 0, 0);
            gte_ldrgb(&cc[i]);
            gte_cc();
            gte_strgb_r(&s->cols[i]);
        }
        }
    }

    Model_EmitPrims_800180D8(ot, prims, verts);
}

// Emits a model's polygons from projected vertices into an ordering table.
void Model_EmitPrims_800180D8(void *ot, u8 *p, void *verts) {
    s32 code;

    code = p[3] & 0xFC;
    gte_ldRFC(0);
    gte_ldGFC(0);
    gte_ldBFC(0);

    if (code == 0x24) {
        p = Model_EmitFT3_8001980C(ot, p, verts);
        code = p[3] & 0xFC;
    }

    if (code == 0x2C) {
        p = Model_EmitFT4_8001A5B8(ot, p, verts);
        code = p[3] & 0xFC;
    }

    if (code == 0x34) {
        p = Model_EmitGT3_80019DFC(ot, p, verts);
        code = p[3] & 0xFC;
    }

    if (code == 0x3C) {
        p = Model_EmitGT4_8001B3EC(ot, p, verts);
        code = p[3] & 0xFC;
    }

    gte_ldRFC(D_800EC060_roomGrid.fogColour.r);
    gte_ldGFC(D_800EC060_roomGrid.fogColour.g);
    gte_ldBFC(D_800EC060_roomGrid.fogColour.b);

    if (code == 0x20) {
        p = Model_EmitF3_80018EC0(ot, p, verts);
        code = p[3] & 0xFC;
    }

    if (code == 0x28) {
        p = Model_EmitF4_800191F8(ot, p, verts);
        code = p[3] & 0xFC;
    }

    if (code == 0x30) {
        p = (u8 *)Model_EmitG3_80018270(ot, (PrimPkt *)p, verts);
        code = p[3] & 0xFC;
    }

    if (code == 0x38) {
        Model_EmitG4_80018624(ot, (PrimPkt *)p, verts);
    }
}

#define s (sp.p)

PrimPkt *Model_EmitG3_80018270(u32 *ot0, PrimPkt *p, ProjVert *v) {
    EmitG3ScratchPtr sp = { (EmitG3Scratch *)0x1F800000 };
    u8 *prim;
    u8 *cp;
    u32 w0, w1;
    u32 a, b, c;
    s32 x0; s16 x2;
    s16 y2; s32 y0;
    s32 mn, mx;
    s32 t;
    s32 i0, i1, i2;
    s32 c0, c1, c2;

    prim = D_800EC414_gamePrim;
    cp = prim + 7;
    // the primitive loop is built from goto loop / goto test rather than while/do-while,
    // so loop.c does not strength-reduce it; needed for the byte match
loop:
    do {
        w0 = p->w1;
        w1 = p->w2;
        a = w0 & 0xFFFF;
        b = w0 >> 16;
        *(u32 *)&s->idx[0] = w0;
        a = v[a].sxy;
        b = v[b].sxy;
        c = w1 & 0xFFFF;
        *(u32 *)&s->idx[2] = w1;
        c = v[c].sxy;
        gte_ldsxy012(a, b, c);
        *(u32 *)&s->sxy[0] = a;
        *(u32 *)&s->sxy[1] = b;
        *(u32 *)&s->sxy[2] = c;
        gte_nclip_b();
        x0 = s->sxy[0].vx;
        i0 = s->sxy[1].vx;
        x2 = s->sxy[2].vx;
        mn = x2;

        if (i0 < x0) {
            mx = mn;
            if (mx < x0) mx = x0;

            if (i0 < mn) mn = i0;
        } else {
            mx = mn;
            if (mx < i0) mx = i0;

            if (x0 < mn) mn = x0;
        }

        if (mx < 0 || mn > 0x180) goto skip;
        x0 = s->sxy[0].vy;
        i0 = s->sxy[1].vy;
        y2 = s->sxy[2].vy;
        mn = y2;

        if (i0 < x0) {
            mx = mn;
            if (mx < x0) mx = x0;

            if (i0 < mn) mn = i0;
        } else {
            mx = mn;
            if (mx < i0) mx = i0;

            if (x0 < mn) mn = x0;
        }

        if (mx < 0 || mn > 0x100) goto skip;
        gte_stopz(&s->opz);
        i0 = (s16)s->idx[0];
        i1 = (s16)s->idx[1];
        i2 = (s16)s->idx[2];
        gte_ldsz1_m(&v[i0].sz);
        gte_ldsz2_m(&v[i1].sz);
        gte_ldsz3_m(&v[i2].sz);
        gte_avsz3();
        gte_stotz_m(&s->otz);

        if (s->opz < 0) goto skip;

        if (s->otz < 0x1B) goto skip;

        if (!(s->emitFlags & 1) && s->otz - s->fogStart > 0x100) {
        skip:
            p++;
            goto test;
        }

        *(u32 *)s->w0 = *(u32 *)p;
        *(u32 *)s->ci = p->cols;
        y0 = s->ci[0];
        c1 = s->ci[1];
        c2 = s->ci[2];
        gte_ldrgb0_m(&s->cols[y0]);
        gte_ldrgb1_m(&s->cols[c1]);
        gte_ldrgb2_m(&s->cols[c2]);

        if (!(s->emitFlags & 4) && s->fogStart < s->otz) {
            s->w0[3] |= 2;
            s->w0[2] &= 0x60;
        }

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        b = (u32)ot0;

        if (!(s->emitFlags & 1)) {
            b += s->otz << 2;
        }

        t = getaddr24(b);
        setaddr24m(b, (u32)prim << 8);
        setaddr24m(cp - 7, t);
        mn = ((s->otz - s->fogStart) * s->fogScale) >> 12;
        s->otz = mn;

        if (mn >= 0) {
            if (mn < 0x1001) {
                x0 = mn;
            } else {
                x0 = 0x1000;
            }
        } else {
            x0 = 0;
        }

        s->otz = x0;

        if (s->fogScale != 0) {
            gte_lddp(x0);
            gte_dpct();
        }

        if (s->w0[3] & 2) {
            c0 = s->w0[2];
            cp[-4] = 7;
            *(u32 *)(cp - 3) = (c0 << 2) | 0xE1000200;
            cp += 4;
            prim += 4;
        } else {
            cp[-4] = 6;
        }

        p++;
        gte_strgb3_g3(prim);
        gte_stsxy3_g3(prim);
        prim += 0x1C;
        *cp = s->w0[3];
        cp += 0x1C;
        t = mx; // dead: keeps mx canonical over mn in cse; needed for the byte match
    } while (0); // loop notes: weights refs without loop.c strength reduction
test:
    if ((p->code & 0xFC) == 0x30) goto loop;
    D_800EC414_gamePrim = prim;
    return p;
}

#undef s

#define s (sp.p)

PrimPkt *Model_EmitG4_80018624(u32 *ot, PrimPkt *p, ProjVert *v) {
    EmitG4ScratchPtr sp = { (EmitG4Scratch *)0x1F800000 };
    u8 *prim;
    u8 *cp;
    u32 w0, w1;
    u32 a, b;
    u32 o0, o1, o2;
    s32 x0, x1, x2, x3;
    s32 mn, mx;
    s32 z0, z1, z2, z3, nr;
    s32 i0, i1;
    u32 t;
    u32 ec;
    u8 k7;

    prim = D_800EC414_gamePrim;
    ec = 0xE1000200;
    k7 = 7;
    cp = prim + 7;
loop:
    // do/while(0) around the loop body: its loop notes change register allocation; needed for the byte match
    do {
        w0 = p->w1;
        w1 = p->w2;
        a = w0 & 0xFFFF;
        b = w0 >> 16;
        *(u32 *)&s->idx[0] = w0;
        w0 = w1 & 0xFFFF;
        a = v[a].sxy;
        b = v[b].sxy;
        gte_ldsxy01r(a, b);
        *(u32 *)&s->idx[2] = w1;
        w1 = w1 >> 16;
        w0 = v[w0].sxy;
        w1 = v[w1].sxy;
        *(u32 *)&s->sxy[0] = a;
        *(u32 *)&s->sxy[1] = b;
        gte_ldsxy2r(w0);
        *(u32 *)&s->sxy[2] = w0;
        *(u32 *)&s->sxy[3] = w1;
        gte_nclip_b();
        // do/while(0) around the screen-bounds test: changes scheduling/allocation of the tests; needed for the byte match
        do {
        x0 = s->sxy[0].vx;
        //  high half of the (never stored) unaligned word at sxy[0].vy: lh with no HI temp,
        //            so the then-branch reload of sxy[1].vx survives cse
        x1 = *(s32 *)&s->sxy[0].vy >> 16;
        if (x1 < x0) {
            x1 = x0;
            x0 = s->sxy[1].vx;
        }

        x2 = s->sxy[2].vx;
        x3 = *(s32 *)&s->sxy[2].vy >> 16;
        if (x3 < x2) {
            x3 = x2;
            x2 = s->sxy[3].vx;
        }

        mx = x3;
        if (mx < x1) mx = x1;
        mn = x2;
        if (x0 < mn) mn = x0;
        if (mx < 0 || mn > 0x180) goto skip;
        gte_stopz_m(&s->opz);
        gte_ldsxy0_m(&s->sxy[3]);
        gte_nclip();
        x0 = s->sxy[0].vy;
        x1 = (s32)(*(u32 *)&s->sxy[1].vy << 16) >> 16;
        if (x1 < x0) {
            x1 = x0;
            x0 = s->sxy[1].vy;
        }

        x2 = s->sxy[2].vy;
        x3 = (s32)(*(u32 *)&s->sxy[3].vy << 16) >> 16;
        if (x3 < x2) {
            x3 = x2;
            x2 = s->sxy[3].vy;
        }

        mx = x3;
        if (mx < x1) mx = x1;
        mn = x2;
        if (x0 < mn) mn = x0;
        if (mx < 0 || mn > 0x100) goto skip;
        } while (0);

        gte_stopz(&s->opz2);
        i1 = (s16)s->idx[1];
        i0 = (s16)s->idx[0];
        gte_ldsz0_m(&v[i0].sz);
        gte_ldsz1_m(&v[i1].sz);
        i1 = (s16)s->idx[3];
        i0 = (s16)s->idx[2];
        gte_ldsz2_m(&v[i0].sz);
        gte_ldsz3_m(&v[i1].sz);
        gte_avsz4();
        gte_stotz_m(&s->otz);

        if (s->otz < 0x1B) goto skip;
        nr = s->fogStart << 2;
        gte_ReadSZ4r(z0, z1, z2, z3);
        z0 = (z0 - nr) << 2;
        z1 = (z1 - nr) << 2;
        z2 = (z2 - nr) << 2;
        z3 = (z3 - nr) << 2;

        if (z0 < 0) z0 = 0;
        gte_ldszn_r(16, z0);

        if (z1 < 0) z1 = 0;
        gte_ldszn_r(17, z1);

        if (z2 < 0) z2 = 0;
        gte_ldszn_r(18, z2);

        if (z3 < 0) z3 = 0;
        gte_ldszn_r(19, z3);

        if (!(z0 != 0 || z1 != 0 || z2 != 0 || z3 != 0)
            || !(z0 < 0x1001 || z1 < 0x1001 || z2 < 0x1001 || z3 < 0x1001)
            || (s->emitFlags & 1)) {
            s->clip = 0;
        } else {
            s->clip = 1;
        }

        if (!(s->emitFlags & 1) && s->fogStart < s->otz && !s->clip) goto skip;

        if (s->otz >= 0xFC0) {
            s->otz = 0xFBF;
        }

        *(u32 *)s->w0 = *(u32 *)p;

        if (!(s->emitFlags & 4) && s->fogStart < s->otz) {
            s->w0[3] |= 2;
            s->w0[2] &= 0x60;
        }

        switch (((s->opz >> 31) & 2) | (s->opz2 > 0)) {
        case 0:
            o0 = (u32)ot;
            *(u32 *)s->ci = p->cols;

            if (!(s->emitFlags & 1)) {
                o0 = (u32)ot + (s->otz << 2);
            }

            t = getaddr24(o0);
            setaddr24m(o0, (u32)prim << 8);
            setaddr24m(cp - 7, t);

            if (s->w0[3] & 2) {
                prim += 4;
                *(u32 *)(cp - 3) = ((s->w0[2] << 2) & 0x9FF) | ec;
                cp[-4] = 9;
                cp += 4;
            } else {
                cp[-4] = 8;
            }

            if (s->clip) {
                s32 zz, c0;
                c0 = s->ci[0];
                gte_stszn_r(16, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[1];
                gte_strgb_m(cp - 3);
                gte_stszn_r(17, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[2];
                gte_strgb_m(cp + 5);
                gte_stszn_r(18, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[3];
                gte_strgb_m(cp + 13);
                gte_stszn_r(19, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                gte_strgb_m(cp + 21);
            } else {
                s32 c0, c1, c2;
                c0 = s->ci[0];
                c1 = s->ci[1];
                gte_ldrgb0_m(&s->cols[c0]);
                gte_ldrgb1_m(&s->cols[c1]);
                c0 = s->ci[2];
                c1 = s->ci[3];
                gte_strgbn_mm(20, cp - 3);
                gte_strgbn_mm(21, cp + 5);
                gte_ldrgb0_m(&s->cols[c0]);
                gte_ldrgb1_m(&s->cols[c1]);
                gte_strgbn_nmm(20, cp + 13);
                gte_strgbn_mm(21, cp + 21);
            }

            *(u32 *)(cp + 1) = *(u32 *)&s->sxy[0];
            p++;
            *cp = s->w0[3];
            gte_stsxy_mm(12, prim + 0x20);
            gte_stsxy_mm(13, prim + 0x10);
            gte_stsxy_mm(14, prim + 0x18);
            cp += 0x24;
            prim += 0x24;
            break;
        case 1:
            o1 = (u32)ot;
            *(u32 *)s->ci = p->cols;

            if (!(s->emitFlags & 1)) {
                o1 = (u32)ot + (s->otz << 2);
            }

            t = getaddr24(o1);
            setaddr24m(o1, (u32)prim << 8);
            setaddr24m(cp - 7, t);

            if (s->w0[3] & 2) {
                prim += 4;
                *(u32 *)(cp - 3) = ((s->w0[2] << 2) & 0x9FF) | ec;
                cp[-4] = k7;
                cp += 4;
            } else {
                cp[-4] = 6;
            }

            if (s->clip) {
                s32 zz, c0;
                c0 = s->ci[0];
                gte_stszn_r(16, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[1];
                gte_strgb_m(cp - 3);
                gte_stszn_r(17, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[2];
                gte_strgb_m(cp + 5);
                gte_stszn_r(18, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                gte_strgb_m(cp + 13);
            } else {
                s32 c0, c1, c2;
                c0 = s->ci[0];
                c1 = s->ci[1];
                c2 = s->ci[2];
                gte_ldrgb0_m(&s->cols[c0]);
                gte_ldrgb1_m(&s->cols[c1]);
                gte_ldrgb2_m(&s->cols[c2]);
                gte_strgbn_nmm(20, cp - 3);
                gte_strgbn_mm(21, cp + 5);
                gte_strgbn_mm(22, cp + 13);
            }

            *(u32 *)(cp + 1) = *(u32 *)&s->sxy[0];
            p++;
            gte_stsxy_mm(13, cp + 9);
            gte_stsxy_mm(14, cp + 17);
            prim += 0x1C;
            *cp = s->w0[3] ^ 8;
            cp += 0x1C;
            break;
        case 2:
            o2 = (u32)ot;
            *(u32 *)s->ci = p->cols;

            if (!(s->emitFlags & 1)) {
                o2 += s->otz << 2;
            }

            t = getaddr24(o2);
            setaddr24m(o2, (u32)prim << 8);
            setaddr24m(cp - 7, t);

            if (s->w0[3] & 2) {
                prim += 4;
                *(u32 *)(cp - 3) = ((s->w0[2] << 2) & 0x9FF) | ec;
                cp[-4] = k7;
                cp += 4;
            } else {
                cp[-4] = 6;
            }

            if (s->clip) {
                s32 zz, c0;
                c0 = s->ci[1];
                gte_stszn_r(16, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[2];
                gte_strgb_m(cp - 3);
                gte_stszn_r(17, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                c0 = s->ci[3];
                gte_strgb_m(cp + 5);
                gte_stszn_r(18, zz);
                gte_ldrgb_m(&s->cols[c0]);
                gte_lddp_n(zz);
                gte_dpcs();
                gte_strgb_m(cp + 13);
            } else {
                s32 c0, c1, c2;
                c0 = s->ci[1];
                c1 = s->ci[2];
                c2 = s->ci[3];
                gte_ldrgb0_m(&s->cols[c0]);
                gte_ldrgb1_m(&s->cols[c1]);
                gte_ldrgb2_m(&s->cols[c2]);
                gte_strgbn_nmm(20, cp - 3);
                gte_strgbn_mm(21, cp + 5);
                gte_strgbn_mm(22, cp + 13);
            }

            p++;
            gte_stsxy_mm(12, cp + 17);
            gte_stsxy_mm(13, cp + 1);
            gte_stsxy_mm(14, cp + 9);
            prim += 0x1C;
            *cp = s->w0[3] ^ 8;
            cp += 0x1C;
            break;
        case 3:
        // culled quads from the bounds/depth/fog tests above jump here; a break or continue there would need the
        // do/while(0) wrappers as targets, which is no plainer
        skip:
            p++;
            break;
        }
    } while (0);

    // goto rather than a do/while on this test: a real loop's notes change register allocation (byte match)
    if ((p->code & 0xFC) == 0x38) goto loop;
    D_800EC414_gamePrim = prim;
    return p;
}

#undef s
