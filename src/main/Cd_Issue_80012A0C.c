#include "ctx.h"

typedef struct {
    u8 cmd;
    u8 pad1[3];
    s32 data[3];
    s32 arg2;
    u8 *flag;
    s32 *pdata;
} Cmd;

typedef struct Unk800E3950 {
    s32 unk0;
    u8 pad4[0x28];
    s32 unk2C;
    s32 pad30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    u8 pad40[0xC];
    s32 unk4C;
    s32 unk50;
    s32 pad54;
    u8 *unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s32 pad70;
    s16 tail;
    s16 head;
} Unk800E3950;

extern Unk800E3950 D_800E3950_cd;

extern s32 func_800240AC(s32, s32 *, s32);
extern void func_80024098(void *);
extern void Cd_ReadyCallback_800128C8(s32);
extern s32 func_80025D84(s32 *);
extern s32 func_8002E540(s32);

s32 Cd_Issue_80012A0C(Cmd *c) {
    Unk800E3950 *p;

    if (c->cmd == 0x20) {
        p = &D_800E3950_cd;
        p->unk50 = p->unk4C = c->data[1];
        p->unk5C = p->unk60 = c->data[2];
        p->unk58 = c->flag;
        if (func_800240AC(6, c->pdata, c->arg2) == 1) {
            func_80024098(Cd_ReadyCallback_800128C8);
            D_800E3950_cd.unk0 = 0x40000;
            c->cmd = 9;
            p->unk3C = func_8002E540(-1);
            return 1;
        }
    } else {
        D_800E3950_cd.unk34 = 0;
        if (func_800240AC(c->cmd, c->pdata, c->arg2) == 1) {
            switch (c->cmd) {
            case 2:
                D_800E3950_cd.unk68 = -1;
                D_800E3950_cd.unk6C = func_80025D84(c->pdata);
                break;
            case 6:
                D_800E3950_cd.unk0 = 0x40000;
                D_800E3950_cd.unk34 = 2;
                break;
            case 27:
                D_800E3950_cd.unk0 = 0x10000;
                D_800E3950_cd.unk34 = 0x14;
                D_800E3950_cd.unk2C = 0;
                break;
            case 9:
                D_800E3950_cd.unk0 = 0x50000;
                break;
            case 21:
            case 22:
                D_800E3950_cd.unk0 = 0x20000;
                D_800E3950_cd.unk34 = 2;
                break;
            case 14:
                D_800E3950_cd.unk38 = D_800E3950_cd.tail;
                break;
            }
            p = &D_800E3950_cd;
            p->unk64 = c->cmd;
            if (c->flag != 0) {
                *c->flag = 1;
            }
            p->tail = (p->tail + 1) % 16;
            p->unk3C = func_8002E540(-1);
            return 1;
        }
    }
    return 0;
}
