// game_over.c: the GAME OVER screen (mode 0xF), 0x80136000-0x80136DE8, GameOver_LookAt_80136000 ..
// GameOver_PickVariant_80136C94 in address order (10 functions). One of the developers' original files, recovered
// from the link layout: it opens the module, at its load address; it runs to the end of the module's code, where
// the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 2 of its function starts
// could begin an object unseen (16-aligned, no padding before them); none of them shows anything either way, so it
// is one file as far as the layout shows. The file name is ours: no string in the module names a source file. One
// setting builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned for each of its functions
// (tools/compiler_assignments.json).
#include "ctx.h"
#include "cd.h"
#include "game.h"
#include "roomgrid.h"
#include "tag24.h"
#include "libgpu.h"
#include "pad.h"

typedef struct {
    u8 tag[3];
    u8 len;
    u32 tpage;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} SprtT;

typedef struct {
    u8 tag[3];
    u8 len;
    union {
        u32 rgbc;
        struct {
            u8 r, g, b, code;
        } c;
    } u;

    u32 xy;
    u32 wh;
} TileP;

typedef struct {
    u8 pad0[0x10];
    SVECTOR pos;
    SVECTOR tgt;
    u8 pad20[0x14];
    s16 dx, dy, dz;
    s16 steps;
    u8 pad3C[0x20];
    s32 frame;
} Cam;

typedef struct {
    u16 off;
    u16 pad;
} Ent;

typedef struct {
    u32 unk0;
    Ent m[2];
    Ent t[2];
    Ent s[1];
} Hdr;

typedef struct {
    u8 pad0[0x18];
    u32 *animData;                      // animation data (after the anim table)
    u8 pad1C[0x40];
    s16 animFrame;                      // current animation frame
    s16 anim;                           // current animation
    s16 dirX;                           // facing direction x
    s16 dirY;                           // facing direction y
    s16 dirZ;                           // facing direction z
    u8 pad66[0xA];
    s16 loopAnim;                       // animation started when the current one passes its end; < 0 holds the last frame in GameOver_DrawCharacter_80136AA0 (the character)
    s16 unk72;
    u32 *anims;                         // {start, end} per animation
    u8 pad78[0x10];
} Model;

typedef struct {
    u16 start;                          // first frame of the animation
    s16 end;                            // last frame of the animation
} AnimEntry;

typedef struct {
    s8 pad0[0x14];
    MATRIX *boneMats;                   // MATRIX * per bone
    s8 pad18[0xC];
    s32 posX;                           // position x
    s32 posY;                           // position y
    s32 posZ;                           // position z
    s8 pad30[0x2C];
    u16 animFrame;                      // current animation frame
    u16 anim;                           // current animation
    s8 pad60[0x10];
    u16 loopAnim;                       // animation started when the current one passes its end
    s8 pad72[2];
    AnimEntry *anims;                   // {start, end} per animation
} Actor;

typedef struct AnimKey {
    u16 start;                          // first frame of the animation
    s16 end;                            // last frame of the animation
} AnimKey;

typedef struct UnkA {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 boneMats;                       // MATRIX * per bone
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 posX;                           // position x
    s32 posY;                           // position y
    s32 posZ;                           // position z
    s32 unk30[11];
    u16 animFrame;                      // current animation frame
    u16 anim;                           // current animation
    s32 dir[4];                         // facing direction (dirX/Y/Z as s16 in the other copies)
    s16 loopAnim;                       // animation started when the current one passes its end; < 0 holds the last frame
    s16 unk72;
    AnimKey *anims;                     // {start, end} per animation
} UnkA;

typedef struct UnkB {
    s32 pad[21];
    u32 startDelay;                     // frames before the character animates and draws (variant +4: 0xB4 / 0xE6)
    u32 unk58;
    u32 frame;                          // frames since the screen started
} UnkB;

typedef struct UnkD {
    s32 unk0;
    s32 unk4;
} UnkD;

typedef struct Unk80136E4C {
    u8 unk0;
    u8 anim;                            // animation the character starts with
    u8 unk2;
    u8 unk3;
    s32 unk4;
    s32 unk8;
} Unk80136E4C;

typedef struct Unk80136F88 {
    s32 unk00[10];
    s32 posY;                           // position y
    s32 unk2C[11];
    s16 unk58;
    s16 unk5A;
    s16 animFrame;                      // current animation frame
    s16 anim;                           // current animation
    s16 dirX;                           // facing direction x
    s16 unk62;
    s16 dirZ;                           // facing direction z
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s16 loopAnim;                       // -1 = hold the last frame
    s16 unk72;
    u16 *anims;                         // {start, end} per animation (read as u16 pairs)
} Unk80136F88;

typedef struct { u16 a,xaTrack; s16 startDelay,d; u16 modelFile,f; } Entry; // file id (0x45-0x49) of the model file loaded to 0x80154000 (load list D_80136E34_loadList entry 1) and bound by GameOver_LoadModels_80136780

typedef struct { char pad[0x48]; s32 variantIndex,xaTrack,d,startDelay; } State; // frames before the character appears

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern Game D_800EC410_game;
extern RECT D_80136DF0_clearRect;
extern u16 D_80136E30_timer;
extern u8 D_80136E34_loadList[];
extern Cam D_80137010_camera;
extern CdManager D_800E3950_cd;
extern Pad D_800E53E0_pad;
extern u32 *D_800B4E24_roomModels;
extern Actor D_80136F00_models;
extern MATRIX D_800E7DC0_projVerts;
extern Unk80136F88 D_80136F88_character;
extern s32 D_80137060_variantCharacterY;
extern s32 D_80137058_variantIndex;
extern Entry D_80136E4C_variants[];
extern void *D_8013705C_voiceTrack;
extern u16 D_80136E3C_loadListModelFile;

extern void VectorNormal(VECTOR *, VECTOR *);
extern s32 SquareRoot0(s32);
extern void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void ScaleMatrixL(MATRIX *, VECTOR *);
extern void Mem_Init_8008C0FC(void);
extern void Gfx_InitBuffers_8005D00C(void);
extern void ClearImage(void *, s32, s32, s32);
extern void DrawSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void VSync(s32);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void Cd_Sync_8001256C(s32);
extern void Sound_StopSEResetVolume_80086248(void);
extern void SetGeomScreen(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern void *Mem_Smalloc_8008C17C(s32);
extern void RoomModel_Bind_80015C54(void *, u32 *);
extern void Model_Bind_80015AE0(Model *, u32 *);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void Model_PoseBones_800157A0(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void Model_Draw_80017CF4(void *, MATRIX *, Actor *);
extern void RoomModel_Project_8001610C(void *, MATRIX *, MATRIX *);
extern void RoomModel_Draw_80017F1C(void *, MATRIX *, void *, s32);
extern s32 rsin(s32);
extern void ScaleMatrix(MATRIX *, VECTOR *);
extern void VectorNormalSS(s32 *, UnkD *);
extern void Matrix_FromDirXZ_80014824(UnkD *, s32);
extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern void Cd_PlayXA_80011F6C(void *arg0);
extern s32 Save_StageStatus_80096660(s32);
extern s32 Save_ProgressByte_8009648C(s32);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }

s32 GameOver_CheckExit_80136724(void);
s32 GameOver_LoadModels_80136780(void);
void GameOver_DrawSpinModels_801368CC(void);
void GameOver_DrawCharacter_80136AA0(void);
void GameOver_StartCharacterAnim_80136C04(void);
void GameOver_PlayVoice_80136C6C(void);
void GameOver_PickVariant_80136C94(void);

void GameOver_LookAt_80136000(SVECTOR *a, SVECTOR *b) {
    VECTOR d;
    VECTOR out;
    MATRIX m;
    VECTOR scale;
    s32 x1;
    s32 z1;
    s32 y2;
    s32 r;

    D_800E7980_viewMatrix.t[0] = -a->vx;
    D_800E7980_viewMatrix.t[1] = -a->vy;
    D_800E7980_viewMatrix.t[2] = -a->vz;

    d.vx = b->vx - a->vx;
    d.vy = 0;
    d.vz = b->vz - a->vz;
    if (d.vx == 0 && d.vz == 0) {
        d.vz = 0x1000;
    }

    VectorNormal(&d, &out);
    x1 = -out.vx;
    z1 = out.vz;
    d.vy = b->vy - a->vy;
    VectorNormal(&d, &out);
    y2 = out.vy;
    r = SquareRoot0(out.vz * out.vz + out.vx * out.vx);

    D_800E7980_viewMatrix.m[0][0] = z1;
    D_800E7980_viewMatrix.m[0][1] = 0;
    D_800E7980_viewMatrix.m[0][2] = x1;
    D_800E7980_viewMatrix.m[1][0] = (x1 * y2) >> 12;
    D_800E7980_viewMatrix.m[1][1] = r;
    D_800E7980_viewMatrix.m[1][2] = (-(y2 * z1)) >> 12;
    D_800E7980_viewMatrix.m[2][0] = (-(r * x1)) >> 12;
    D_800E7980_viewMatrix.m[2][1] = y2;
    D_800E7980_viewMatrix.m[2][2] = (r * z1) >> 12;

    ApplyMatrixLV(&D_800E7980_viewMatrix, (VECTOR *)&D_800E7980_viewMatrix.t[0], (VECTOR *)&D_800E7980_viewMatrix.t[0]);
    CompMatrix(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);

    Matrix_Identity_8004639C(&m);
    scale.vx = 0x2000;
    scale.vy = 0x2000;
    scale.vz = 0x2000;
    ScaleMatrixL(&m, &scale);
    CompMatrix(&m, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
}

u8 *GameOver_NthString_801361D8(u8 *strs, s32 n) {
    s32 var_v0;
    s32 count;
    u8 *p;

    p = strs;
    count = 0;

    if (n > 0) {
        do {
            if (*p == 0) {
                count += 1;
            }

            var_v0 = count < n;
            p += 1;
        } while (var_v0 != 0);
    }

    return p;
}

s32 GameOver_Main_80136208(void) {
    RECT r;
    SprtT *p;
    TileP *t;
    u32 *ot;
    u32 *ot2;
    s32 n;
    s32 dx, dy, dz;

    r = D_80136DF0_clearRect;
    Mem_Init_8008C0FC();
    Gfx_InitBuffers_8005D00C();
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    D_800EC410_game.bufIdx = 0;
    PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    VSync(0);
    D_80136E30_timer = 0;
    GameOver_PickVariant_80136C94();
    Load_StartList_80011194(D_80136E34_loadList);

    while (Load_Poll_800116C0() >= 0) {
        VSync(2);
        Cd_Manage_800125B8();
    }

    Cd_Sync_8001256C(0);
    GameOver_LoadModels_80136780();
    Sound_StopSEResetVolume_80086248();
    SetGeomScreen(0x148);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.fogStart = 0x1000;
    D_800EC060_roomGrid.modelFarZ = 0x1000;
    D_800EC060_roomGrid.fogScale = 0;
    D_80137010_camera.pos.vx = 0;
    D_80137010_camera.pos.vy = -0x100;
    D_80137010_camera.pos.vz = -0x200;
    D_80137010_camera.dx = 0;
    D_80137010_camera.dy = -0x100;
    D_80137010_camera.dz = -0x200;
    D_80137010_camera.steps = 0x3C;
    D_80137010_camera.tgt.vx = 0;
    D_80137010_camera.tgt.vy = -0x80;
    D_80137010_camera.tgt.vz = 0;
    D_80137010_camera.frame = 0;
    GameOver_LookAt_80136000(&D_80137010_camera.pos, &D_80137010_camera.tgt);
    GameOver_StartCharacterAnim_80136C04();
    GameOver_PlayVoice_80136C6C();

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        p = (SprtT *)D_800EC410_game.prim;
        ot = D_800EC410_game.ot;
        p->len = 5;
        p->code = 0x65;
        p->y = 0x20;
        p->w = 0xC0;
        p->h = 0x40;
        p->tpage = 0xE1000206;
        p->x = 0x60;
        p->u = 0;
        p->v = 0;
        p->clut = 0x3C1B;
        addp(ot + 0xFFF, p);
        D_800EC410_game.prim = (u8 *)(p + 1);
        GameOver_DrawSpinModels_801368CC();
        GameOver_DrawCharacter_80136AA0();
        t = (TileP *)D_800EC410_game.prim;
        t->u.rgbc = 0;
        t->len = 3;
        t->u.c.code = 0x60;
        t->xy = 0;
        t->wh = 0x1000180;
        ot2 = &D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF];
        addp(ot2, t);
        D_800EC410_game.prim = (u8 *)(t + 1);

        if (GameOver_CheckExit_80136724() < 0 && D_800E3950_cd.state == 0) {
            break;
        }

        DrawSync(0);
        VSync(0);
        D_800EC410_game.frame++;
        PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
        n = D_80137010_camera.steps;
        if (n > 0) {
            dx = (D_80137010_camera.dx - D_80137010_camera.pos.vx) / n;
            dy = (D_80137010_camera.dy - D_80137010_camera.pos.vy) / n;
            dz = (D_80137010_camera.dz - D_80137010_camera.pos.vz) / n;
            n--;
            D_80137010_camera.steps = n;
            D_80137010_camera.pos.vx += dx;
            D_80137010_camera.pos.vy += dy;
            D_80137010_camera.pos.vz += dz;
        }

        GameOver_LookAt_80136000(&D_80137010_camera.pos, &D_80137010_camera.tgt);
        D_80137010_camera.frame++;
    }

    D_800EC410_game.gameMode = 0xD;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    Gfx_InitBuffers_8005D00C();
    PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    VSync(0);
    return 0;
}

s32 GameOver_CheckExit_80136724(void) {
    u16 temp;

    if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x800) {
        return -1;
    }

    temp = D_80136E30_timer + 1;
    D_80136E30_timer = temp;

    if ((s16) temp >= 0x259) {
        return -1;
    }

    return 0;
}

s32 GameOver_LoadModels_80136780(void) {
    Hdr *hdr = (Hdr *)0x80154000;
    u32 *q;
    s32 i;

    D_800EC410_game.modelCount = 2;
    D_800B4E24_roomModels = Mem_Smalloc_8008C17C(0x40);

    for (i = 0; i < D_800EC410_game.modelCount; i++) {
        RoomModel_Bind_80015C54(D_800B4E24_roomModels + i * 8, (u32 *)hdr + hdr->s[i].off);
    }

    for (i = 0; i < 2; i++) {
        Model_Bind_80015AE0(&((Model *)&D_80136F00_models)[i], (u32 *)hdr + hdr->m[i].off);
        q = (u32 *)(hdr->t[i].off * 4 + (s32)hdr);
        ((Model *)&D_80136F00_models)[i].animData = q + *q + 1;
        ((Model *)&D_80136F00_models)[i].anims = (u32 *)hdr + hdr->t[i].off + 1;
        ((Model *)&D_80136F00_models)[i].animFrame = 0;
        ((Model *)&D_80136F00_models)[i].anim = 0;
        ((Model *)&D_80136F00_models)[i].loopAnim = 0;
        ((Model *)&D_80136F00_models)[i].unk72 = 0;
        ((Model *)&D_80136F00_models)[i].dirX = 0;
        ((Model *)&D_80136F00_models)[i].dirY = 0;
        ((Model *)&D_80136F00_models)[i].dirZ = -0x1000;
    }

    return 0;
}

void GameOver_DrawSpinModels_801368CC(void) {
    MATRIX mtx;
    SVECTOR rot;
    VECTOR scale;
    s32 temp;

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_800EC410_game.frame * 12;
    RotMatrixZYX(&rot, D_80136F00_models.boneMats);

    D_80136F00_models.posX = 0;
    D_80136F00_models.posY = 0;
    D_80136F00_models.posZ = 0;
    D_80136F00_models.animFrame = D_80136F00_models.animFrame + 1;
    if (D_80136F00_models.anims[D_80136F00_models.anim].end < D_80136F00_models.animFrame) {
        D_80136F00_models.animFrame = D_80136F00_models.anims[(s16)D_80136F00_models.loopAnim].start;
        D_80136F00_models.anim = D_80136F00_models.loopAnim;
    }

    Model_PoseBones_800157A0(&D_80136F00_models, 1);
    Model_ProjectVerts_80016A80(&D_80136F00_models);
    Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, &D_80136F00_models);
    RoomModel_Project_8001610C((*(u8 **)&D_800B4E24_roomModels), D_80136F00_models.boneMats, &D_800E7DC0_projVerts);
    RoomModel_Draw_80017F1C(D_800EC410_game.ot, &D_800E7DC0_projVerts, (*(u8 **)&D_800B4E24_roomModels), 0);

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = -(D_800EC410_game.frame * 64);
    RotMatrixZYX(&rot, &mtx);

    temp = rsin(D_800EC410_game.frame * 128) >> 3;
    scale.vx = 0x1000 - temp;
    scale.vz = 0x1000 - temp;
    scale.vy = temp + 0x1000;
    ScaleMatrix(&mtx, &scale);

    mtx.t[0] = 0;
    mtx.t[1] = -0x80;
    mtx.t[2] = 0x60;
    CompMatrix(D_80136F00_models.boneMats, &mtx, &mtx);

    RoomModel_Project_8001610C((*(u8 **)&D_800B4E24_roomModels) + 0x20, &mtx, &D_800E7DC0_projVerts);
    RoomModel_Draw_80017F1C(D_800EC410_game.ot, &D_800E7DC0_projVerts, (*(u8 **)&D_800B4E24_roomModels) + 0x20, 0);
}

void GameOver_DrawCharacter_80136AA0(void) {
    UnkD dir;
    s32 flag;
    UnkA *p;

    flag = 0;
    p = ((UnkA *)&D_80136F88_character);

    if (((UnkB *)&D_80137010_camera)->frame >= ((UnkB *)&D_80137010_camera)->startDelay) {
        p->animFrame = p->animFrame + 1;
        if (p->anims[p->anim].end < (s32) p->animFrame) {
            if (p->loopAnim < 0) {
                p->animFrame = p->animFrame - 1;
                flag = 1;
            } else {
                p->animFrame = p->anims[p->loopAnim].start;
                p->anim = p->loopAnim;
            }
        }

        VectorNormalSS(p->dir, &dir);
        Matrix_FromDirXZ_80014824(&dir, p->boneMats);

        if (flag != 0) {
            p->posX = Math_StepToward_800463C4(p->posX, 0x13C, 0x10);
            p->posZ = -0x12C;
        } else {
            p->posX = 0x40;
            p->posZ = -0x12C;
            p->posY = (p->posY + D_80137060_variantCharacterY + 0x30) >> 1;
        }

        Model_PoseBones_800157A0((Actor *)p, 1);
        Model_ProjectVerts_80016A80((Actor *)p);
        Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, (MATRIX *)&D_800E7DC0_projVerts, (Actor *)p);
    }
}

void GameOver_StartCharacterAnim_80136C04(void) {
    s32 i;
    s32 idx;
    u16 val;

    i = D_80137058_variantIndex;
    idx = ((Unk80136E4C *)&D_80136E4C_variants)[i].anim;
    val = D_80136F88_character.anims[idx * 2];
    D_80136F88_character.dirX = -0x400;
    D_80136F88_character.dirZ = -0x1000;
    D_80136F88_character.loopAnim = -1;
    D_80136F88_character.anim = idx;
    D_80136F88_character.posY = 0x200;
    D_80136F88_character.animFrame = val;
}

void GameOver_PlayVoice_80136C6C(void) {
    Cd_PlayXA_80011F6C(D_8013705C_voiceTrack);
}

// Chooses one of 14 game-over variants (XA line, delay, animation, model file), adjusted by story progress.
void GameOver_PickVariant_80136C94(void) {
    s32 index = D_800EC410_game.frame % 14;
    switch (index) {
    case 0: case 1: case 2:
        if (Save_StageStatus_80096660(0x11) > 0 && Save_ProgressByte_8009648C(4) != 5) index += 6;
        break;
    case 3: case 4: case 5:
        if (Save_StageStatus_80096660(0x11) > 0 && Save_ProgressByte_8009648C(5) != 5) index += 3;
        break;
    case 9: case 10:
        if (Save_ProgressByte_8009648C(8) == 5) index -= 2;
        break;
    case 11: case 12: case 13:
        if (Save_ProgressByte_8009648C(0xC) == 5) index -= 5;
        break;
    case 6: case 7: case 8: break;
    }

    ((State *)&D_80137010_camera)->variantIndex = index;
    ((State *)&D_80137010_camera)->xaTrack = D_80136E4C_variants[index].xaTrack;
    ((State *)&D_80137010_camera)->d = D_80136E4C_variants[index].d;
    ((State *)&D_80137010_camera)->startDelay = D_80136E4C_variants[index].startDelay;
    D_80136E3C_loadListModelFile = D_80136E4C_variants[index].modelFile;
}
