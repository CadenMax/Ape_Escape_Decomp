#include "ctx.h"
#include "player.h"

typedef struct Obj8013D2A0 {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Obj8013D2A0;

extern Player D_800EC2A0_player;
extern u8 *D_800B4E24_roomModels;
extern void RoomModel_BindFromTable_80015CE8(void *, s16);

s32 Gimmick_ZoneModelSwapUpdate_8013D2A0(Obj8013D2A0 *self) {
    s16 state;
    s32 x;
    s32 y;
    s32 z;

    state = self->unk2;
    switch (state) {
    case 0:
        x = D_800EC2A0_player.posX - 0x620;
        if (x < 0) {
            x = -x;
        }
        if (x < 0x3A0) {
            y = D_800EC2A0_player.posY + 0xA00;
            if (y < 0) {
                y = -y;
            }
            if (y < 0x100) {
                z = D_800EC2A0_player.posZ + 0xDC0;
                if (z < 0) {
                    z = -z;
                }
                if (z < 0x1C0) {
                    self->unk2 = 1;
                    RoomModel_BindFromTable_80015CE8(D_800B4E24_roomModels + (self->unkC << 5), self->unkE);
                }
            }
        }
        break;
    case 1:
        x = D_800EC2A0_player.posX - 0x620;
        if (x < 0) {
            x = -x;
        }
        if (x < 0x3A0) {
            y = D_800EC2A0_player.posY + 0xA00;
            if (y < 0) {
                y = -y;
            }
            if (y < 0x100) {
                z = D_800EC2A0_player.posZ + 0xDC0;
                if (z < 0) {
                    z = -z;
                }
                if (z < 0x1C0) {
                    break;
                }
            }
        }
        self->unk2 = 0;
        RoomModel_BindFromTable_80015CE8(D_800B4E24_roomModels + (self->unkC << 5), self->unk10);
        break;
    }
    return 0;
}
