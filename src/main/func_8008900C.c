#include "ctx.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Struct8008900C {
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
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Struct8008900C;

typedef struct Struct4E24 {
    s8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s8 pad18[0x8];
} Struct4E24;

extern Struct4E24 *D_800B4E24;
extern s32 D_800B3448;
extern struct StructEC2A0 {
    s8 pad0[0x30];
    u16 unk30;
    s8 pad32[0x6];
    u16 unk38;
    s8 pad3A[0x36];
    s32 unk70;
} D_800EC2A0_player;
extern struct StructEC410 {
    s8 pad0[0x812E];
    u16 unk812E;
} D_800EC410;

extern void Sound_PlaySE_800878D0(s32);
extern void func_8008AB4C(Struct8008900C *, Vec3s16 *, s16);
extern s16 func_80088ACC(Struct8008900C *);
extern s32 func_8008B484(Struct8008900C *, s16, s16, s16 *);

s32 func_8008900C(Struct8008900C *arg0, s16 arg1) {
    Vec3s16 sp10;
    s16 sp18;
    s16 sp1A;
    s16 dx;
    s16 dz;
    s16 t;

    sp10.z = 0;
    sp10.y = 0;
    sp10.x = 0;

    if (arg0->unk2 >= 0xC01) {
        if (arg0->unkE >= 0) {
            D_800B4E24[arg0->unkE].unk16 = 0;
        }
        arg0->unk18 = (arg0->unk18 & 0x8000) | 1;
        return 0;
    }

    if (D_800B3448 > 0) {
        D_800B3448--;
    }

    if (arg0->unk32 < 0 || (D_800EC2A0_player.unk70 & 0xF0) != 0x70) {
        func_8008B484(arg0, 0, 0, &sp18);
        if ((arg0->unk34 != 0 || arg0->unk36 != 0) &&
            (func_8008B484(arg0, arg0->unk34, arg0->unk36, &sp1A), sp18 < sp1A)) {
            sp10.x = arg0->unk34;
            sp18 = sp1A;
            sp10.z = arg0->unk36;
        } else {
            sp10.z = 0;
            sp10.x = 0;
        }
        t = arg0->unk1C + 0x10;
        arg0->unk1C = t;
        sp10.y = t;
        if (arg0->unk2 + t > sp18) {
            sp10.y = sp18 - arg0->unk2;
            if (sp10.y == 0) {
                sp10.z = 0;
                sp10.x = 0;
            }
            arg0->unk1C = 0;
        }
    } else {
        sp10.x = D_800EC2A0_player.unk30;
        sp10.z = D_800EC2A0_player.unk38;
        while (func_8008B484(arg0, sp10.x, sp10.z, &sp18) != 0) {
            dx = sp10.x / 2;
            dz = sp10.z / 2;
            if (dx == 0 && dz == 0) {
                sp10.z = 0;
                sp10.x = 0;
                break;
            }
            sp10.x -= dx;
            sp10.z -= dz;
        }
        arg0->unk1C = 0x20;
        sp10.y = 0x20;
        if (sp18 < arg0->unk2 + 0x20) {
            sp10.y = sp18 - arg0->unk2;
            arg0->unk1C = 0;
        }
        if (D_800B3448 == 0) {
            D_800B3448 = 0x18;
            if (D_800EC410.unk812E == 0xB) {
                Sound_PlaySE_800878D0(0xAE);
            } else if (D_800EC410.unk812E == 0xF || D_800EC410.unk812E == 0x65) {
                Sound_PlaySE_800878D0(0xB1);
            }
        }
    }

    if (arg0->unkE >= 0) {
        D_800B4E24[arg0->unkE].unk10 += sp10.x;
        D_800B4E24[arg0->unkE].unk12 += sp10.y;
        D_800B4E24[arg0->unkE].unk14 += sp10.z;
    }
    func_8008AB4C(arg0, &sp10, arg1);
    arg0->unk0 += sp10.x;
    arg0->unk2 += sp10.y;
    arg0->unk4 += sp10.z;
    arg0->unk34 = sp10.x;
    arg0->unk36 = sp10.z;
    arg0->unk20 = func_80088ACC(arg0);
    return 0;
}
