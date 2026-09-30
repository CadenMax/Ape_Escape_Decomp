#include "ctx.h"
#include "game.h"

typedef struct {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x30];
    u16 unk60;
    u16 unk62;
} Obj;

typedef struct {
    char pad0[0x20];
    SVECTOR rot;
    SVECTOR scale;
    char pad30[0x10];
    VECTOR sv;
} Scratch;

extern s16 D_8013F442;
extern MATRIX D_800E9D20_boneMats;
extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;

extern void Matrix_FromDirUp_80014AA4(SVECTOR *, SVECTOR *, MATRIX *, int);
extern void Matrix_Identity_8004639C(Scratch *);
extern void func_80030A50(s32, Scratch *);
extern void func_80031490(MATRIX *, Scratch *);
extern void func_800305D0(MATRIX *, VECTOR *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void RoomModel_Project_8001610C(Obj *, MATRIX *, MATRIX *);

void GalaxyMonkey_UpdateEnemy4_8013C3A8(Obj *arg0) {
    Scratch *sc = (Scratch *)0x1F800000;

    arg0->unk2C = 0xA40;
    if (D_8013F442 != 1) {
        arg0->unk24 += (s16)arg0->unk60 >> 8;
        arg0->unk28 += (s16)arg0->unk62 >> 8;
        sc->rot.vx = arg0->unk60;
        sc->rot.vy = arg0->unk62;
        sc->rot.vz = 0;
    } else {
        sc->rot.vx = -0x1000;
        sc->rot.vy = 0;
        sc->rot.vz = 0;
    }
    sc->scale.vx = 0;
    sc->scale.vy = 0;
    sc->scale.vz = 0x1000;
    Matrix_FromDirUp_80014AA4(&sc->rot, &sc->scale, &D_800E9D20_boneMats, 0);
    Matrix_Identity_8004639C(sc);
    func_80030A50(D_800EC410_game.frame * 32, sc);
    func_80031490(&D_800E9D20_boneMats, sc);
    D_800E9D20_boneMats.t[0] = arg0->unk24;
    D_800E9D20_boneMats.t[1] = arg0->unk28;
    D_800E9D20_boneMats.t[2] = 0xA40;
    if (D_8013F442 == 1) {
        sc->sv.vx = 0x800;
        sc->sv.vy = 0x800;
        sc->sv.vz = 0x800;
        func_800305D0(&D_800E9D20_boneMats, &sc->sv);
    }
    func_8002FF70(&D_800E7980_viewMatrix, &D_800E9D20_boneMats, &D_800E9D20_boneMats);
    RoomModel_Project_8001610C(arg0, &D_800E9D20_boneMats, &D_800E7DC0_projVerts);
}
