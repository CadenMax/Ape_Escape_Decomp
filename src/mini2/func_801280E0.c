#include "ctx.h"

typedef struct Voice {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x12];
    u16 unk1A;
    u8 pad1C[6];
    u16 unk22;
    u8 pad24[0x42];
} Voice;

typedef struct Tone {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0xA];
    s8 unkE;
    u8 padF;
} Tone;

typedef struct Chan {
    u8 pad0[0x10];
    u8 *unk10;
    u8 pad14[0xC];
    u8 unk20;
    u8 pad21[3];
    u8 unk24;
    u8 pad25[0xFB];
} Chan;

extern Chan D_8016F3F8[];
extern Voice D_8016E370[];
extern u8 *D_80170F48;
extern Tone *D_80170F4C;

extern void func_801265A0(u8);
extern s16 func_80126A54(s16, s16, u16, s16);

s16 func_801280E0(s16 arg0, s16 arg1) {
    Chan *p = D_8016F3F8;
    s16 ret;
    s16 i;

    if (arg0 < 0x18 && arg1 < 0x80) {
        p += arg0;
        if (p->unk24 != 0) {
            D_80170F48 = p->unk10;
            ret = *D_80170F48;
            *D_80170F48 = arg1;
            D_80170F4C = (Tone *)(p->unk10 + 0x10);
            for (i = 0; i < 0x10; i++) {
                D_80170F4C->unkE = (D_80170F4C->unk3 * arg1) >> 7;
                D_80170F4C++;
            }
            for (i = 0; i < 0x18; i++) {
                if (D_8016E370[i].unk0 == 1 && D_8016E370[i].unk22 == p->unk20 &&
                    D_8016E370[i].unk1A == 0 && D_8016E370[i].unk6 == arg0) {
                    func_801265A0(i);
                }
            }
        } else {
            ret = -1;
        }
    } else {
        ret = -1;
    }
    return ret;
}

s16 func_8012828C(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    Chan *p = D_8016F3F8;
    s16 ret;

    p += arg0;
    if (p->unk24 != 0) {
        ret = func_80126A54(arg0, arg3, arg1, arg2);
    } else {
        ret = -1;
    }
    return ret;
}
