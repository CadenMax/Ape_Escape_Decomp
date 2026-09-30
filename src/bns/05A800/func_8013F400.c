#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct EntityA {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 scale;
    s16 step;
    s16 limit;
} EntityA;

typedef struct RoomObj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    char pad10[0x14];
    u16 base;
    s16 unk26;
    char pad28[0x10];
} StructB;

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    char pad4[0x14];
} StructC;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;
extern void Sound_PlaySE_800878D0(s32);

s32 func_8013F400(EntityA *arg0) {
    StructB *sp;
    StructC *cp;
    s16 t;

    sp = &D_800EC410.roomObjs[arg0->unk4];
    switch (arg0->state) {
    case 0:
        cp = &D_800EC410.spawnEntries[arg0->unk8];
        if (cp->unk2 == 1) {
            arg0->state = 1;
            arg0->unk6 = 0;
        }
        break;
    case 1:
        if (arg0->unk6 % (arg0->limit / 4) == 0) {
            Sound_PlaySE_800878D0(0xAE);
        }
        arg0->unk6 += arg0->step;
        if (arg0->limit < arg0->unk6) {
            arg0->state = 2;
            arg0->unk6 = arg0->limit;
        }
        t = sp->base + arg0->scale * (u16)arg0->unk6;
        sp->unk0 = t;
        if (sp->unkE >= 0) {
            D_800B4E24[sp->unkE].posX = t;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
