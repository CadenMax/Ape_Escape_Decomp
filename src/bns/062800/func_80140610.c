#include "ctx.h"

typedef struct Unk80140610 {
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
    s16 *unk74;
} Unk80140610;

extern s32 D_80145D24;
extern s16 D_80145D30[3];

extern void func_80140398(s16 *arg0, s32 arg1);

void func_80140610(Unk80140610 *arg0, s32 arg1) {
    s32 t;
    s32 u;
    s16 *p;

    if (arg1 != 0) {
        t = D_80145D24;
        u = 30 - t;
        p = arg0->unk74;
        D_80145D30[0] = (arg0->unk24 * t + p[0] * u) / 30;
        D_80145D30[1] = ((arg0->unk28 - 0x15E) * t + p[1] * u) / 30;
        D_80145D30[2] = (arg0->unk2C * t + p[2] * u) / 30;
    } else {
        D_80145D30[0] = arg0->unk24;
        D_80145D30[1] = arg0->unk28 - 0x15E;
        D_80145D30[2] = arg0->unk2C;
    }
    func_80140398(D_80145D30, 0);
    func_80140398(D_80145D30, 30);
    func_80140398(D_80145D30, 50);
}
