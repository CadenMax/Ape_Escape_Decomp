#include "ctx.h"

typedef struct Thing {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u16 unk10;
} Thing;

s32 RoomObj_ProbePoint_8008BF2C(Thing *arg0, SVECTOR *arg1) {
    arg1->vx = arg0->unk0;
    arg1->vy = arg0->unk2;
    arg1->vz = arg0->unk4;
    if ((arg0->unk10 & 0xF000) != 0x4000) {
        return 0;
    }
    switch (arg0->unk10 & 0xF00) {
    case 0x000:
        arg1->vx += arg0->unk6 / 2;
        arg1->vz += arg0->unkA / 2;
        break;
    case 0x400:
        arg1->vx += arg0->unk6 / 2;
        arg1->vz -= arg0->unkA / 2;
        break;
    case 0x800:
        arg1->vx -= arg0->unk6 / 2;
        arg1->vz -= arg0->unkA / 2;
        break;
    case 0xC00:
        arg1->vx -= arg0->unk6 / 2;
        arg1->vz += arg0->unkA / 2;
        break;
    }
    return 0;
}
