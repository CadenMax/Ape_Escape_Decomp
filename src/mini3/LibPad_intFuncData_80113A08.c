#include "ctx.h"

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0x36 - 0x10];
    u8 unk36;
    u8 pad37[0x3C - 0x37];
    u8 *unk3C;
    u8 pad40[4];
    u8 unk44;
    u8 pad45[0xF0 - 0x45];
} Port;

extern s32 (*D_80118C0C)();
extern s32 D_80118C4C;
extern s32 D_80118C78;
extern s32 D_80118C40;
extern s32 D_80118C58[];
extern Port *D_80118C34_padPorts;
extern s32 (*D_80118C20)();
extern s32 (*D_80118C24)();
extern s32 (*D_80118C08)(Port *, s32);
extern void (*D_80118C00)(s32);
extern u8 *D_80118C7C_sioData;
extern s32 LibPad_padSioRW2_80112B34(Port *, s32);
extern s32 LibPad_padSioRW_8011295C(Port *, s32);
extern void func_80114864(s32);
extern s32 func_80112D68(void);
extern void LibPad_padWaitRXready_80112DF8(void);

// Psy-Q LIBPAD padif.obj internal, same code as main's LIBPAD_PADIF_290 (0.92 op match): the per-port read state machine.
s32 LibPad_intFuncData_80113A08(Port *p) {
    s32 flag;
    s32 i;
    s32 r;
    s32 idx;
    s32 *st;
    s32 addr;
    s32 t;
    s32 *tb;

    D_80118C0C(p);
    flag = 0;
    if (D_80118C4C != 0 && (t = *p->unk3C, (t >> 4) == 8)) {
        flag = p->unk36 == 0;
    }
    if (flag) {
        for (i = -1; i < 4; i++) {
            if (--D_80118C78 <= 0) {
                break;
            }
            if (i >= 0) {
                D_80118C0C(p->unkC + i * 0xF0);
            }
            r = LibPad_padSioRW2_80112B34(p, (u8)D_80118C08(p, 1));
            if (r < 0) {
                return r;
            }
            func_80114864(0x3C);
            if (!func_80112D68()) {
                return -3;
            }
        }
    }
    idx = D_80118C40 == 0;
    if (D_80118C78 >= 2) {
        tb = D_80118C58;
        st = &tb[idx];

        while (1) {
            if (*st < 0) {
                goto out;
            }
            if (*st > 0) {
                addr = D_80118C34_padPorts[idx].unkC + *st * 0xF0 - 0xF0;
                D_80118C20(addr);
            }
            switch (*st) {
            case 4:
                *st = 3;
                break;
            case 3:
                D_80118C20(addr - 0xF0);
                *st = 1;
                break;
            case 0:
            case 1:
                addr = (s32)&D_80118C34_padPorts[idx];
                D_80118C20(addr);
                D_80118C24(addr);
                *st = -1;
                break;
            }
            r = LibPad_padSioRW_8011295C(p, (u8)D_80118C08(p, flag));
            if (r < 0) {
                return r;
            }
            func_80114864(0x3C);
            if (!func_80112D68()) {
                return -3;
            }
            if (--D_80118C78 < 2) {
                break;
            }
        }
    }
out:
    while (--D_80118C78 > 0) {
        r = LibPad_padSioRW_8011295C(p, (u8)D_80118C08(p, flag));
        if (r < 0) {
            return r;
        }
        func_80114864(0x3C);
        if (!func_80112D68()) {
            return -3;
        }
    }
    do { do { do { do { do { do { 
    LibPad_padWaitRXready_80112DF8();
    p->unk3C[p->unk44++] = *D_80118C7C_sioData;
    } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); 

    D_80118C00(0);
    return 0;
}
