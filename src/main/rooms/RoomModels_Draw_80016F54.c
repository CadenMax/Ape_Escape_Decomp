#include "ctx.h"
#include "game.h"
#include "roommodel.h"
#include "player.h"
#include "roomgrid.h"

// gte_SetTransVector with the SetTransMatrix interleave (lw,lw,ctc2,lw,ctc2,ctc2)

typedef struct St4410 {
    u8 pad0[0x262];
    u16 cameraEyeY;                     // Game.cameraEye.vy (game.h:171)
} St4410;

typedef struct Scratch {
    u8 pad0[0x3C0];
    u16 fogScale;                       // copy of D_800EC060_roomGrid.fogScale for the prim emitters
    u16 fogStart;                       // copy of D_800EC060_roomGrid.fogStart
    u16 unk3C4;                         // probably the clut offset added to textured prims (0 here)
    u16 unk3C6;
    SVECTOR v;
    VECTOR p;
    MATRIX m;
} Scratch;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern MATRIX D_800E7980_viewMatrix;
extern s32 D_800E7DC0_projVerts[];
extern RoomModel *D_800B4E24_roomModels;
extern MATRIX D_800AE920_identityMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern MATRIX D_800EC090;
extern St4410 D_800F4410_gameHi;
extern u16 D_800EC084_fogScale;

extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern s32 Room_AreaMaskAt_8004628C(s32, s32, s32, s32);
extern void RoomModel_ProjectTurned_800162B4(RoomModel *, void *);
extern void RoomModel_ProjectMorph_800168E8(RoomModel *, void *);
extern void RoomModel_StepFrame_80016E88(RoomModel *);
extern void RoomModel_Draw_80017F1C(void *, void *, RoomModel *, s32);
extern void Model_DrawFlags7_8001A434(void *, void *, RoomModel *);
extern void RoomModel_Project_8001610C(RoomModel *, MATRIX *, void *);
extern void Effect_SpawnSmoke_8006D5A8(void *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);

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
    St4410 *st;
    MATRIX *vm; // the view matrix for case 3; never gets a register, so each use reloads the constant

    base = (u8 *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    far = D_800EC060_roomGrid.unk2C;
    func_8002FB20((MATRIX *)(D_800E7DC0_projVerts - 0x110));
    func_8002FB50((MATRIX *)(D_800E7DC0_projVerts - 0x110));
    {
    Scratch *sc = (Scratch *)0x1F800000;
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
            // the empty do/while(0) nests only shift loop.c's hoisting thresholds
            do { do { do { do { do { do { do { do { cam45 = (u8 *)&D_800E7980_viewMatrix + 0x440; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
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
                func_8002FB50((MATRIX *)(D_800E7DC0_projVerts - 0x110));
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
                    // do/while(0) nests: loop depth only, for loop.c's hoisting thresholds
                    if (w & 0x1000) {
                        do { do { do { do { do { do { do { do { camL = (void *)0x1F800080; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                    } else {
                        do { do { do { do { do { do { do { do { camL = D_800E7DC0_projVerts; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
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
                        RoomModel_Draw_80017F1C(base + ((w >> 12) & 0xF0), camL, &D_800B4E24_roomModels[i], fl | ((w >> 24) & 0xF));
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
                        RoomModel_Draw_80017F1C(base + 0x10, cam, &(*(RoomModel *)((u8 *)D_800B4E24_roomModels + off)), fl);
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
                        RoomModel_Draw_80017F1C(base, cam, (RoomModel *)((u8 *)D_800B4E24_roomModels + off), fl | ((w >> 24) & 0xF));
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
                        gte_SetRotMatrix(&D_800EC090);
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
                        RoomModel_Draw_80017F1C(base, cam, (RoomModel *)((u8 *)D_800B4E24_roomModels + off), fl | ((w >> 24) & 0xF));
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
                        func_8002FF70(&D_800E7980_viewMatrix, pv, pv);
                        if ((w & 0x102000) == 0x100000) {
                            RoomModel_StepFrame_80016E88((RoomModel *)((u8 *)D_800B4E24_roomModels + off));
                        }
                        if (w & 0x1000) {
                            cam = (void *)0x1F800080;
                        } else {
                            cam = D_800E7DC0_projVerts;
                        }
                        RoomModel_Project_8001610C((RoomModel *)((u8 *)D_800B4E24_roomModels + off), &sc->m, cam);
                        RoomModel_Draw_80017F1C(base + ((w >> 12) & 0xF0), cam, (RoomModel *)((u8 *)D_800B4E24_roomModels + off), fl | ((w >> 24) & 0xF));
                        func_8002FB20(vm);
                        func_8002FB50(vm);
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
                // do/while(0) nest: loop depth only, for loop.c's hoisting thresholds
                do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { ((u32 *)&sc->v)[1] = *(u32 *)&D_800B4E24_roomModels[i].posZ; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                gp0 = (s32 *)&D_800EC410_game.frame;
                *(u32 *)&sc->v.vx = *(u32 *)&D_800B4E24_roomModels[i].posX;
                gte_ldv0(pv);
                gte_rtv0tr();
                gte_stlvnl(&sc->p);
                { s32 zz = sc->p.vz;
                d = zz + ((w >> 28) << 9);
                if (d >= 0 && far >= zz && d >= sc->p.vx * 2 && d >= -sc->p.vx * 2 &&
                    d >= sc->p.vy * 3 && d >= -sc->p.vy * 3 && (*gp0 & 1)) {
                    Effect_SpawnSmoke_8006D5A8(&D_800B4E24_roomModels[i].posX);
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
