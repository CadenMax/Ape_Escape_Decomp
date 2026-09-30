#include "ctx.h"

typedef struct {
    u8 pad[0x1C];
} E;

typedef struct {
    u8 pad[0x78];
    E *unk78;
    E *unk7C;
} Obj;

extern u16 D_800BCEC0;
extern s16 D_800BCE74;
extern s16 D_80179D58[];
extern Obj D_80141E30[];
extern E D_80141D80[];

void Ski_AssignListeners_80112214(void) {
    s16 i;

    if (!(D_800BCEC0 & 0x400)) {
        D_800BCE74 = 5;
        for (i = 0; i < 5; i++) {
            D_80141E30[i].unk7C = &D_80141D80[i];
            D_80141E30[i].unk78 = &D_80141D80[i];
        }
    } else {
        D_800BCE74 = 4;
        for (i = 0; i < 2; i++) {
            D_80141E30[D_80179D58[i]].unk78 = &D_80141D80[i];
            D_80141E30[D_80179D58[i]].unk7C = &D_80141D80[i + 2];
        }
        for (i = 4; i < 5; i++) {
            D_80141E30[i].unk7C = &D_80141D80[4];
            D_80141E30[i].unk78 = &D_80141D80[4];
        }
    }
}
