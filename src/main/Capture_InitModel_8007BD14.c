#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[0xB4];
    u16 unkB4;
    u16 unkB6;
    u16 unkB8;
} Struct103000;

typedef struct {
    u8 pad0[0x18];
    void *unk18;
} StructF5170;

extern Game D_800EC410_game;
extern StructF5170 D_800F5170_captureModel;
extern void *D_800B4E60_captureAnims;

extern void Model_Bind_80015AE0(void *, s32);

void Capture_InitModel_8007BD14(void) {
    Struct103000 *p = (Struct103000 *)0x80103000;

    if (D_800EC410_game.level != 0x20) {
        Model_Bind_80015AE0(&D_800F5170_captureModel, D_800EC410_game.monkeyLods[0]);
        D_800F5170_captureModel.unk18 = (void *)((u32 *)p + p->unkB8);
        D_800B4E60_captureAnims = (void *)((u32 *)p + p->unkB4);
    }
}
