#include "ctx.h"

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad;
} Col4;

typedef struct {
    u8 unk00[0x20];
    Col4 unk20;
} StructEC060;

extern StructEC060 D_800EC060_roomGrid;
extern void func_80031600(s32 r, s32 g, s32 b);

void Cutscene_CmdSetBackColor_8013837C(s32 cmd, Col4 *src) {
    D_800EC060_roomGrid.unk20 = *src;
    func_80031600(D_800EC060_roomGrid.unk20.r, D_800EC060_roomGrid.unk20.g, D_800EC060_roomGrid.unk20.b);
}
