#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct Ent {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Ent;

typedef struct RoomObj {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[2];
    s16 unkE;
    u8 pad10[8];
    u16 unk18;
    u8 pad1A[0x1C];
    s16 unk36;
} ObjA;

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x14];
} ObjB;

typedef struct Scale {
    s16 x;
    s16 y;
    s16 z;
} Scale;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

extern void Sound_PlaySE_800878D0(s32);
extern void EventCam_Start_8004D3BC(s32);
extern void func_800147F0(Scale *, s32);

s32 func_801444E4(Ent *arg0) {
    Scale sp10;
    ObjA *obj;
    ObjB *sub;
    s16 temp;
    s32 lim;
    s32 idx;
    s32 state;

    obj = &D_800EC410.roomObjs[arg0->unk4];
    state = arg0->unk2;
    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                sub = &D_800EC410.spawnEntries[arg0->unk8];
                if (sub->unk2 == 1) {
                    arg0->unk2 = 1;
                    arg0->unk6 = 0;
                    idx = obj->unkE;
                    if (idx >= 0) {
                        D_800B4E24[idx].areaMask = 0xFFFFU;
                    }
                    obj->unk18 = obj->unk18 & 0x7FFF;
                    Sound_PlaySE_800878D0(0x9C);
                    EventCam_Start_8004D3BC(1);
                    D_800EC410.unk8100 = 7;
                }
            }
        }
    } else {
        lim = arg0->unkA;
        temp = arg0->unk6 + 1;
        arg0->unk6 = temp;
        if (lim < temp) {
            arg0->unk2 = 2;
            Sound_PlaySE_800878D0(0x9C);
            obj->unkA = obj->unk36;
        } else {
            obj->unkA = obj->unk36 * temp / lim;
        }
        sp10.y = 0x1000;
        sp10.x = 0x1000;
        sp10.z = (arg0->unk6 << 12) / arg0->unkA;
        idx = obj->unkE;
        if (idx >= 0) {
            func_800147F0(&sp10, D_800B4E24[idx].mtx);
        }
    }
    return 0;
}
