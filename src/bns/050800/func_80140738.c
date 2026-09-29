#include "ctx.h"

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
} Thing;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg;

typedef struct Box {
    s16 x0;
    s16 y0;
    s16 z0;
    s16 x1;
    s16 y1;
    s16 z1;
} Box;

extern u8 D_800EC410[];

void Sound_PlaySEAt_80087AF8(s32, Thing *);
void func_80091E04(s32, Box *, s32);

s32 func_80140738(Arg *arg0) {
    Box sp10;
    Thing *ent;
    u8 *base;
    s16 temp_v1;

    base = D_800EC410;
    ent = &(*(Thing **)(base + 0x8214))[arg0->unk4];
    ent->unk18 |= 0x8000;
    if (ent->unk22 == 0x64) {
        Sound_PlaySEAt_80087AF8(0xB7, ent);
    }
    temp_v1 = arg0->unk8;
    if (temp_v1 >= 0) {
        if (temp_v1 < 2) {
            if (ent->unk6 < 0x40) {
                return 0;
            }
        } else if (temp_v1 < 4) {
            if (ent->unkA < 0x40) {
                return 0;
            }
        }
    }
    sp10.x0 = ent->unk0;
    sp10.y0 = ent->unk2 + 0x20;
    sp10.z0 = ent->unk4;
    sp10.x1 = ent->unk6 + 0x60;
    sp10.y1 = ent->unk8 + 0x40;
    sp10.z1 = ent->unkA + 0x60;
    func_80091E04(arg0->unk8, &sp10, 0x80);
    return 0;
}
