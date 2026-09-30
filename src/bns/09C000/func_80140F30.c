#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Actor;

typedef struct RoomObj {
    u8 unk0[0xE];
    s16 unkE;
    u8 unk10[0x8];
    u16 unk18;
    u8 unk1A[0x1E];
} RoomObj;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

extern void func_801402D8(RoomObj *e, s32 idx);
extern void func_801402F8(void);

s32 func_80140F30(Actor *arg0) {
    RoomObj *e;
    s16 idx;

    e = &D_800EC410.roomObjs[arg0->unk4];
    if (D_800EC410.entrance == 0) {
        arg0->unk2 = 0;
        e->unk18 = (e->unk18 & 0xFFF0) | 2;
    } else {
        arg0->unk2 = 5;
        idx = e->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0;
        }
        func_801402D8(e, idx);
        func_801402F8();
    }
    arg0->unk6 = 0;
    return 0;
}
