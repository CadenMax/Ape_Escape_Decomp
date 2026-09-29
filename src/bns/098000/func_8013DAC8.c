#include "ctx.h"

typedef struct {
    u8 unk[0x4078];
} SubElem;

typedef struct {
    u32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    u8 pad10[0x70];
    SubElem arr[1];
} GlobalStruct;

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

extern GlobalStruct D_800EC410;
extern Mat32 T_80140850;
extern u8 D_800E7DC0[];

extern s32 func_80043420(s32, s32, s32);
extern void func_8001F624(void *, s16, s32, s32);
extern void func_80014824(void *, s32);
extern void func_80030A50(s32, Mat32 *);
extern void func_8002FF70(s32, Mat32 *, s32);
extern void func_80030E80(s32, s32 *);
extern void Model_PoseBones_800157A0(Obj *, s32);
extern void Model_ProjectVerts_80016A80(Obj *);
extern void func_80051AC4(void *, void *, Obj *, s32);

void func_8013DAC8(Obj *obj, s32 arg1, s8 *arg2) {
    s32 sp10[3];
    Mat32 sp20;
    s32 var_s3;
    s32 var_a0;
    s32 temp;
    s32 temp2;
    s8 t;

    func_8001F624(&obj->unk24, (s16)func_80043420(obj->unk24, obj->unk28, obj->unk2C), 100, *(s32 *)0x1F8003FC);
    func_80014824(&obj->unk60, obj->unk14);
    if (*arg2 != 0) {
        sp20 = T_80140850;
        var_a0 = D_800EC410.unk00 % 5;
        if (var_a0 >= 3) {
            var_a0 = 5 - var_a0;
        }
        var_s3 = (var_a0 * 255) / 2;
        t = *(u8 *)arg2 - 1;
        *arg2 = t;
        func_80030A50(0x1000 - t * 10, &sp20);
        temp2 = obj->unk14;
        func_8002FF70(temp2, &sp20, temp2);
    } else {
        var_s3 = 0;
    }
    temp = (arg1 << 12) / 10;
    sp10[2] = temp;
    sp10[1] = temp;
    sp10[0] = temp;
    func_80030E80(obj->unk14, sp10);
    Model_PoseBones_800157A0(obj, 3);
    Model_ProjectVerts_80016A80(obj);
    func_80051AC4(&D_800EC410.arr[D_800EC410.unk0C], D_800E7DC0, obj, var_s3);
}
