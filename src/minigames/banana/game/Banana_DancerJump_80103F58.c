#include "ctx.h"

typedef struct {
    s16 x;
    s16 pad;
} Pt;

typedef struct {
    u8 pad0[0x22D];
    u8 unk22D;
    u8 pad22E[2];
    u8 unk230;
    u8 unk231;
    u8 pad232[0x6];
} Sub;

typedef struct {
    u8 pad0[0x1FA];
    Pt pts[6];
    u8 pad212[0x30];
    u8 unk242;
    u8 unk243;
    u8 pad244[4];
    u8 unk248;
    u8 unk249;
} Obj;

extern u8 D_80118CC8_bobFrame;
extern s8 D_80115E0C_bobTable[];
extern s8 D_80115D8C_jumpBodyTable[];
extern s8 D_80115D64_jumpFeetTable[];
extern u8 D_80115DB4_jumpRumble[];

u8 Banana_DancerJump_80103F58(Obj *o, u8 flag, u8 *pkt) {
    u8 ret = o->unk248;
    s32 i;
    s32 j;
    s32 k;
    s32 v;

    switch (o->unk243) {
    case 1:
        o->unk243 = 2;
        k = D_80115E0C_bobTable[D_80118CC8_bobFrame];
        i = 0;
        while (D_80115D8C_jumpBodyTable[i] < k) {
            i++;
        }
        o->unk242 = i;
    case 2:
        for (k = 2; k < 4; k++) {
            o->pts[k].x = D_80115D8C_jumpBodyTable[o->unk242];
        }
        for (j = 4; j < 6; j++) {
            o->pts[j].x += D_80115D8C_jumpBodyTable[o->unk242];
        }
        for (k = 0; k < 2; k++) {
            o->pts[k].x = D_80115D64_jumpFeetTable[o->unk242];
        }
        i = D_80115DB4_jumpRumble[o->unk242];
        pkt[3] = 2;
        pkt[2] = i;
        if (++o->unk242 == 0x1F) {
            if (flag) {
                o->unk242 = 1;
            }
        }
        if (D_80115D8C_jumpBodyTable[o->unk242] == 99 || D_80115D64_jumpFeetTable[o->unk242] == 99) {
            o->unk242 = 0;
            o->unk243 = 0;
            for (v = 0; v < 2; v++) {
                ((Sub *)((u8 *)o + v * 0xB))->unk22D = 1;
                ((Sub *)((u8 *)o + v * 0xB))->unk231 = 0;
                ((Sub *)((u8 *)o + v * 0xB))->unk230 = 2;
            }
            o->unk249 = 0;
            ret = 0;
        }
        break;
    }
    return ret;
}
