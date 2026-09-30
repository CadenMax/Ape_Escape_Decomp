#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x;
    s16 unk2;
    s16 y;
    s16 unk6;
} Unk8013FE94;

extern Game D_800EC410;

extern void func_8013FA90(s32 arg0, Unk8013FE94 *arg1);
extern s32 Player_WithinXZ_80057114(s32 x, s32 y, s32 r);
extern void func_8013FAF4(s32 arg0, Unk8013FE94 *arg1);
extern void Zako_LoadModel_80052058(s32 arg0, s32 arg1);
extern void func_8013FE4C(s32 arg0);

void func_8013FE94(s32 arg0) {
    Unk8013FE94 sp10;

    func_8013FA90(arg0, &sp10);
    if (Player_WithinXZ_80057114(sp10.x, sp10.y, 0x400) != 0) {
        func_8013FAF4(arg0, &sp10);
        if (D_800EC410.frame & 1) {
            Zako_LoadModel_80052058(arg0, 0x52);
        } else {
            Zako_LoadModel_80052058(arg0, 0x8A);
        }
    } else {
        func_8013FE4C(arg0);
    }
}
