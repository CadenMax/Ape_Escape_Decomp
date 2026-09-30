#include "ctx.h"

typedef struct Unk801396E4 {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} Unk801396E4;

typedef struct Vec3s32 {
    s32 x;
    s32 y;
    s32 z;
} Vec3s32;

extern void func_8002FCE0(s16 *, Unk801396E4 *);
extern void func_80030E80(Unk801396E4 *, Vec3s32 *);

void Cutscene_BuildMatrix_801396E4(Unk801396E4 *arg0, s16 *arg1, s32 arg2) {
    Vec3s32 sp10;

    if (arg2 == 1) {
        func_8002FCE0(&arg1[6], arg0);
        sp10.x = arg1[0];
        sp10.y = arg1[1];
        sp10.z = arg1[2];
        func_80030E80(arg0, &sp10);
        arg0->unk14 = arg1[3];
        arg0->unk18 = arg1[4];
        arg0->unk1C = arg1[5];
        return;
    }
    func_8002FCE0(&arg1[3], arg0);
    arg0->unk14 = arg1[0];
    arg0->unk18 = arg1[1];
    arg0->unk1C = arg1[2];
}
