#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct800E3940;

extern s16 D_8013AF7E;
extern Struct800E3940 D_800E3940;
extern void func_8013D94C(void);
extern void func_8013DE10(void);
extern void func_8013DED4(void);
extern void func_8013DB68(void);
extern void func_8013DA20(void);
extern void Card_Request_80010000(s32, s32);

void func_8013D784(void) {
    while (1) {
        switch (D_8013AF7E) {
        case 19:
            func_8013D94C();
            if (D_800E3940.unk4 != 13) {
                Card_Request_80010000(11, 0);
            }
            break;
        case 32:
            func_8013DE10();
            break;
        case 33:
            func_8013DED4();
            break;
        case 18:
            func_8013DB68();
            Card_Request_80010000(11, 0);
            break;
        case 29:
        case 30:
        case 31:
        case 34:
        case 36:
        case 40:
        case 49:
            func_8013DA20();
            Card_Request_80010000(11, 0);
            break;
        }
    }
}
