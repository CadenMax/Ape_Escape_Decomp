#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x18];
    s16 unk32;
    u8 pad34[4];
} Ent;

typedef struct SpawnEntry {
    u8 pad0[0x16];
    s16 unk16;
} Obj;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg;

extern Game D_800EC410;

extern void Sound_PlaySE_800878D0(s32, Ent *);
extern void EventCam_Start_8004D3BC(s32);

s32 func_8013FF40(Arg *arg0) {
    Ent *ent;
    Obj *obj;
    s16 temp;

    ent = D_800EC410.roomObjs + arg0->unk4;
    switch (arg0->unk2) {
    case 0:
        obj = D_800EC410.spawnEntries + arg0->unkA;
        if ((obj->unk16 >= arg0->unkC) && (D_800EC410.unk8158 == 8)) {
            arg0->unk2 = 1;
        }
        break;
    case 1:
        if (D_800EC410.unk8158 == 0) {
            ent->unk18 = (u16) ((ent->unk18 & 0xFFF0) | 2);
            arg0->unk2 = 2;
            Sound_PlaySE_800878D0(0x9C, ent);
            temp = arg0->unkE;
            if (temp > 0) {
                EventCam_Start_8004D3BC(temp - 1);
                D_800EC410.unk8100 = 7;
            }
        }
        break;
    case 2:
        if (ent->unk32 >= ((arg0->unk8 * 2) + 1)) {
            ent->unk18 = (u16) ((ent->unk18 & 0xFFF0) | 1);
            arg0->unk2 = 3;
        }
        break;
    }
    return 0;
}
