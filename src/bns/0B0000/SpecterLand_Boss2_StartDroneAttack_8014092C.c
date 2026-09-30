#include "ctx.h"

typedef struct Actor {
    char pad[0x74];
    s32 unk74;
} Actor;

extern void SpecterLand_Boss2_SetAnim_801406F8(s32);
extern void func_8014081C(void);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, void *);
extern void Sound_PlaySE_800878D0(s32);
extern u8 D_80144BF4;
extern u8 D_80143F18[];
extern u8 D_80144460[];

void SpecterLand_Boss2_StartDroneAttack_8014092C(void) {
    s16 sp[4];
    u8 *p;

    p = D_80144460;
    D_80144BF4 = 2;
    SpecterLand_Boss2_SetAnim_801406F8(1);
    func_8014081C();
    sp[1] = -0x3300;
    sp[0] = 0;
    sp[2] = 0xEB8;
    Effect_SpawnRings_800702E4(sp, D_80143F18, 1, 0, p + 0x60);
    Sound_PlaySE_800878D0(0x81);
    Sound_PlaySE_800878D0(0x82);
}
