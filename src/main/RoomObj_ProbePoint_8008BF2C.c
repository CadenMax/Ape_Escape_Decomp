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

s32 RoomObj_ProbePoint_8008BF2C(Thing *obj, SVECTOR *out) {
    out->vx = obj->unk0;
    out->vy = obj->unk2;
    out->vz = obj->unk4;
    if ((obj->unk10 & 0xF000) != 0x4000) {
        return 0;
    }
    switch (obj->unk10 & 0xF00) {
    case 0x000:
        out->vx += obj->unk6 / 2;
        out->vz += obj->unkA / 2;
        break;
    case 0x400:
        out->vx += obj->unk6 / 2;
        out->vz -= obj->unkA / 2;
        break;
    case 0x800:
        out->vx -= obj->unk6 / 2;
        out->vz -= obj->unkA / 2;
        break;
    case 0xC00:
        out->vx -= obj->unk6 / 2;
        out->vz += obj->unkA / 2;
        break;
    }
    return 0;
}
