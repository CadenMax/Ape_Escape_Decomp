#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} CdCmd;

extern volatile u8 *D_80138450;
extern volatile u8 *D_80138454;
extern volatile u8 *D_80138458;
extern volatile u8 *D_8013845C;
extern CdCmd D_80138428[];
extern u8 D_80138460[];
extern u8 D_80138468[];

typedef union { volatile s32 *p; float f; } PF;
static inline void wait4(void) { s32 i; PF u; for (i = 0, u.f = 0; i < 4; i++) *u.p = i; }

// Probably reached from the decrypted code in D_80136B70 or not at all: nothing in the module or main references it.
s32 Boot_CdRawCommand_80137D1C(s32 arg0) {
    s32 cmd = arg0;
    s32 i;
    s32 n;
    u8 st;
    u8 cnt;
    s32 ret;
    s32 t;
    s32 u;
    volatile s32 *p;

    *D_80138450 = 1;
    *D_8013845C = 7;
    wait4();
    *D_80138450 = 1;
    *D_80138458 = 0x18;
    *D_80138450 = 0;
    for (i = 0; i < D_80138428[cmd].unk1; i++) {
        *D_80138458 = D_80138460[i];
    }
    *D_80138450 = 0;
    st = 0;
    *D_80138454 = D_80138428[cmd].unk0;
    n = 0;
    cnt = D_80138428[cmd].unk3;
    if (cnt != 0) {
        do {
            *D_80138450 = 1;
            do {
                t = *D_8013845C & 7;
                u = *D_8013845C & 7;
                st = t;
                if (t == u) break;
            } while (1);
            if ((u8)st != 0) {
                n += (u8)st;
                *D_80138450 = 1;
                *D_8013845C = 7;
                wait4();
            }
        } while (n < cnt);
    }
    ret = 0;
    if (st == 5) {
        ret = -1;
    }
    if (ret < 0) {
        *D_80138450 = 1;
        *D_80138458 = 0x1F;
        return -1;
    }
    for (i = 0; i < D_80138428[cmd].unk2; i++) {
        D_80138468[i] = *D_80138454;
    }
    *D_80138450 = 1;
    *D_80138458 = 0x1F;
    return 0;
}
