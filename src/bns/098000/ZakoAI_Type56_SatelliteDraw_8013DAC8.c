#include "ctx.h"
#include "game.h"

typedef struct {
    s32 a, b, c, d, e, f, g, h;
} Mat32;

typedef struct {
    u8 pad00[0x14];
    s32 unk14;
    u8 pad18[0xC];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x30];
    s32 unk60;
} Obj;

extern Game D_800EC410_game;
extern Mat32 T_80140850;
extern u8 D_800E7DC0_projVerts[];

extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Shadow_Draw_8001F624(void *, s16, s32, s32);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void func_80030A50(s32, Mat32 *);
extern void func_8002FF70(s32, Mat32 *, s32);
extern void func_80030E80(s32, s32 *);
extern void Model_PoseBones_800157A0(Obj *, s32);
extern void Model_ProjectVerts_80016A80(Obj *);
extern void Zako_DrawModel_80051AC4(void *, void *, Obj *, s32);

void ZakoAI_Type56_SatelliteDraw_8013DAC8(Obj *obj, s32 size, s8 *flash) {
    s32 scale[3];
    Mat32 mat;
    s32 tint;
    s32 phase;
    s32 temp;
    s32 temp2;
    s8 t;

    Shadow_Draw_8001F624(&obj->unk24, (s16)Ground_GetHeight_80043420(obj->unk24, obj->unk28, obj->unk2C), 100, *(s32 *)0x1F8003FC);
    Matrix_FromDirXZ_80014824(&obj->unk60, obj->unk14);
    if (*flash != 0) {
        mat = T_80140850;
        phase = D_800EC410_game.frame % 5;
        if (phase >= 3) {
            phase = 5 - phase;
        }
        tint = (phase * 255) / 2;
        t = *(u8 *)flash - 1;
        *flash = t;
        func_80030A50(0x1000 - t * 10, &mat);
        temp2 = obj->unk14;
        func_8002FF70(temp2, &mat, temp2);
    } else {
        tint = 0;
    }
    temp = (size << 12) / 10;
    scale[2] = temp;
    scale[1] = temp;
    scale[0] = temp;
    func_80030E80(obj->unk14, scale);
    Model_PoseBones_800157A0(obj, 3);
    Model_ProjectVerts_80016A80(obj);
    Zako_DrawModel_80051AC4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, obj, tint);
}
