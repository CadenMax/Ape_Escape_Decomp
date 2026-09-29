#include "ctx.h"

typedef struct Unk800B4DC8 {
    u8 pad0[0x24];
    u8 unk24[0x22];
    s16 unk46;
    u8 pad48[0x30];
    u8 unk78;
    u8 pad79[0x5C];
    u8 unkD5;
} Unk800B4DC8;

typedef struct Unk800EC410 {
    u8 pad0[0x81AC];
    s32 unk81AC[4];
} Unk800EC410;

extern Unk800B4DC8 *D_800B4DC8_curMonkey;
extern Unk800EC410 D_800EC410;
extern u8 D_800E69C8;
extern u8 D_800F4670_cameraEye[];

extern void func_80015AE0(void *, s32);
extern s32 Vec_DistanceXZ_800345F4(void *, void *);

/* Level of detail for D_800B4DC8_curMonkey: distance to the camera position
 * D_800F4670_cameraEye < 1000 -> 0, < 2000 -> 1, else 2 (0 whenever D_800E69C8 == 1);
 * actions (+0x78) 0x1E / 0x20 force 3. A change swaps in model
 * D_800EC410+0x81AC[lod] and records it at +0xD5. Called every third frame per
 * monkey, staggered by its index. */
void Monkey_SelectLOD_8003A35C(void) {
    s32 temp;
    u8 old;
    s32 mode;
    u8 state;

    state = D_800B4DC8_curMonkey->unk78;
    old = D_800B4DC8_curMonkey->unkD5;
    if ((state == 0x1E) || (state == 0x20)) {
        mode = 3;
        D_800B4DC8_curMonkey->unk46 = 0x100;
    } else {
        temp = Vec_DistanceXZ_800345F4(D_800B4DC8_curMonkey->unk24, D_800F4670_cameraEye);
        if ((D_800E69C8 == 1) || (temp < 0x3E8)) {
            mode = 0;
        } else if (temp < 0x7D0) {
            mode = 1;
        } else {
            mode = 2;
        }
    }
    if (old != mode) {
        func_80015AE0(D_800B4DC8_curMonkey, D_800EC410.unk81AC[mode]);
        D_800B4DC8_curMonkey->unkD5 = mode;
    }
}
