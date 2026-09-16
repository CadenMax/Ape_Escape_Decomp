#include "ctx.h"

typedef struct {
    u8 pad0[0x3A2];
    u16 unk3A2;
    u8 pad3A4[0x484];
} Ent;

extern s16 D_800BCF1E;
extern s16 D_800BCF1C;
extern s16 D_800BCF44;
extern s16 D_800BCF48;
extern Ent D_80146380[2];
extern void func_80110464(void);
extern s16 func_8010CE00(s32, s32, s32);
extern s16 func_80116FCC(s32);
extern void func_80112038(s32);

void func_80117D7C(void) {
    s16 r;

    D_800BCF1E = -1;
    D_800BCF1C = -1;
    func_80110464();
    r = func_8010CE00(D_800BCF44, 0, 9);
    if (r >= 0) {
        D_800BCF44 = r;
    }
    D_80146380[0].unk3A2 = D_800BCF44;
    r = func_8010CE00(D_800BCF48, 1, 0xA);
    if (r >= 0) {
        D_800BCF48 = r;
    }
    D_80146380[1].unk3A2 = D_800BCF48;
    while (func_80116FCC(0x1000) == -2) {
        func_80112038(3);
    }
}
