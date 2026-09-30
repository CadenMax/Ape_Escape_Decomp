#include "ctx.h"
#include "roommodel.h"

typedef struct Struct80088E58 {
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
} Struct80088E58;

typedef struct Regs {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Regs;

extern RoomModel *D_800B4E24_roomModels;
extern struct StructEC410 {
    s8 pad0[0x82A0];
    s16 unk82A0;
} D_800EC410_game;

extern s32 RoomObj_ProbePoint_8008BF2C(Struct80088E58 *, SVECTOR *);
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

s32 RoomObjKind00_Fall_80088E58(Struct80088E58 *obj) {
    Regs *regs = (Regs *)0x1F8003F0;
    SVECTOR probe;
    s16 h;
    s16 d;
    s16 t;

    if (obj->unk2 >= 0xC01) {
        if (obj->unkE >= 0) {
            D_800B4E24_roomModels[obj->unkE].areaMask = 0;
        }
        return 0;
    }
    RoomObj_ProbePoint_8008BF2C(obj, &probe);
    D_800EC410_game.unk82A0 = 1;
    h = Ground_GetHeight_80043420(probe.vx, probe.vy, probe.vz);
    if (regs->unk8 == 1 && regs->unk0 < 0) {
        h = 0x7FFF;
    }
    if (obj->unk32 > 0) {
        if (obj->unk2 >= h) {
            obj->unk1C = 0;
            obj->unk34 = 0;
            return 0;
        }
        t = --obj->unk32;
        d = (1 - (s16)(t % 2) * 2) * 32;
        if (obj->unkE >= 0) {
            D_800B4E24_roomModels[obj->unkE].posY += d;
        }
        obj->unk2 += d;
        return 0;
    } else {
        u16 e = obj->unk1C + 8;
        obj->unk1C = e;
        if (obj->unk2 + (s16)e > h) {
            d = h - obj->unk2;
            obj->unk1C = 0;
            obj->unk34 = 0;
        } else {
            d = e;
        }
    }
    if (obj->unkE >= 0) {
        D_800B4E24_roomModels[obj->unkE].posY += d;
    }
    obj->unk2 += d;
    return 0;
}
