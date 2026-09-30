#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct800E3940;

extern s16 D_8013AF7E;
extern Struct800E3940 D_800E3940;
extern void func_8013D854(void);
extern void func_8013DA20(void);
extern void func_8013DC98(void);
extern void func_8013DA9C(void);
extern void func_8013DC10(void);
extern void func_8013DF60(void);
extern void Card_Request_80010000(s32, s32);

void func_8013D6A8(void) {
    while (1) {
        switch (D_8013AF7E) {
        case 19:
            func_8013D854();
            if (D_800E3940.unk4 != 13) {
                Card_Request_80010000(11, 0);
            }
            break;
        case 14:
        case 20:
        case 23:
        case 24:
        case 36:
            func_8013DA20();
            Card_Request_80010000(11, 0);
            break;
        case 26:
        case 37:
        case 39:
        case 48:
            func_8013DC98();
            Card_Request_80010000(11, 0);
            break;
        case 18:
            func_8013DA9C();
            if (D_800E3940.unk4 != 13) {
                Card_Request_80010000(11, 0);
            }
            break;
        case 21:
            func_8013DC10();
            break;
        case 25:
            func_8013DF60();
            break;
        }
    }
}
