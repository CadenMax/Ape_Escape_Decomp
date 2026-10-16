#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[0xB4];
    u16 captureAnimsOfs;                // 0xB4 word offset of the capture animation ranges (D_800B4E60_captureAnims)
    u16 unkB6;
    u16 captureAnimDataOfs;             // 0xB8 word offset of the capture model's animation data
} Struct103000;

typedef struct {
    u8 pad0[0x18];
    void *animData;                     // 0x18 animation data (object header animData)
} StructF5170;

extern Game D_800EC410_game;
extern StructF5170 D_800F5170_captureModel;
extern void *D_800B4E60_captureAnims;

extern void Model_Bind_80015AE0(void *, s32);

void Capture_InitModel_8007BD14(void) {
    Struct103000 *p = (Struct103000 *)0x80103000;

    if (D_800EC410_game.level != 0x20) {
        Model_Bind_80015AE0(&D_800F5170_captureModel, D_800EC410_game.monkeyLods[0]);
        D_800F5170_captureModel.animData = (void *)((u32 *)p + p->captureAnimDataOfs);
        D_800B4E60_captureAnims = (void *)((u32 *)p + p->captureAnimsOfs);
    }
}
