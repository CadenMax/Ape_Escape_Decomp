#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct Actor {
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
} Actor;

typedef struct SpawnEntry {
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
} StructA;

typedef struct RoomObj {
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
    u16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20[0xC];
} StructB;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

extern void func_80086488(s32, s32);
extern void func_8009B890(s32);
extern s32 func_8009B880(void);
extern void func_8004BD2C(void);

s32 func_80141D94(Actor *arg0) {
    s32 state;
    s32 t1;
    s32 t2;
    s32 t3;
    StructA *a;
    StructB *b;

    if (D_800EC410.gameMode == 0x13) {
        return 0;
    }
    state = arg0->unk2;
    if (state != 4) {
        if (state < 5) {
            if (state >= 0) {
                a = &D_800EC410.spawnEntries[arg0->unk12];
                if (a->unk16 >= arg0->unkE && D_800EC410.unk8158 == 0) {
                    t1 = arg0->unk10;
                    arg0->unk2 = 4;
                    arg0->unk6 = 0;
                    if (t1 >= 0) {
                        a = &D_800EC410.spawnEntries[t1];
                        b = &D_800EC410.roomObjs[a->unk4];
                        t2 = b->unkE;
                        b->unk18 |= 0x8000;
                        if (t2 >= 0) {
                            D_800B4E24[t2].areaMask = 0;
                        }
                    }
                    t3 = arg0->unkC;
                    if (t3 >= 0) {
                        D_800B4E24[t3].areaMask = 0;
                    }
                    func_80086488(2, 0x28);
                    func_8009B890(5);
                }
            }
        }
    } else {
        if (func_8009B880() == 0) {
            arg0->unk2 = 5;
            func_8004BD2C();
            func_80086488(0, 0);
        }
    }
    return 0;
}
