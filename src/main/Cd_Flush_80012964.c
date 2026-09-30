#include "ctx.h"

typedef struct Struct800E3950 {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    s16 unk74;
    s16 unk76;
} Struct800E3950;

extern Struct800E3950 D_800E3950_cd;
extern void Cd_Manage_800125B8(void);
extern void func_8002E540(s32);

void Cd_Flush_80012964(s32 mode) {
    if (D_800E3950_cd.unk74 != D_800E3950_cd.unk76) {
        if (mode == -1) {
            D_800E3950_cd.unk74 = D_800E3950_cd.unk76;
            return;
        }
        while (D_800E3950_cd.unk00 != 0) {
            Cd_Manage_800125B8();
            if (D_800E3950_cd.unk00 & 0x10000) {
                D_800E3950_cd.unk00 = 0x50000;
            }
            func_8002E540(2);
        }
    }
}
