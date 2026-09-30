#include "ctx.h"
#include "game.h"

typedef struct Arg8013E004 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[8];
    s16 sound;
} Arg8013E004;

typedef struct RoomObj {
    s8 unk0[0x18];
    u16 unk18;
    s8 unk1A[0x32 - 0x1A];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} EntA8013E004;

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s8 unk4[0x14];
} EntB8013E004;

extern Game D_800EC410;
extern void EventCam_Start_8004D3BC(s32);
extern s32 func_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);

s32 func_8013E004(Arg8013E004 *arg0) {
    EntA8013E004 *ent;
    EntB8013E004 *ent2;
    int temp;

    ent = &D_800EC410.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        ent2 = &D_800EC410.spawnEntries[arg0->unk8];
        temp = ent2->unk2;
        if (temp == 2) {
            arg0->unk2 = 1;
            ent->unk18 = (ent->unk18 & 0xFFF0) | 2;
            EventCam_Start_8004D3BC(2);
            arg0->unk6 = 0;
            D_800EC410.unk8100 = 7;
            arg0->sound = func_800879B8(0, 0xB1);
        }
        break;
    case 1:
        if (ent->unk32 >= arg0->unkC * 2) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
            arg0->unk2 = 2;
            Sound_StopSE_80088144(0xB1, arg0->sound);
            D_800EC410.unk8100 = 0;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
