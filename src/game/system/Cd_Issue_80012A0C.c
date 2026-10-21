#include "ctx.h"
#include "cd.h"

extern CdManager D_800E3950_cd;

extern s32 CdControl(s32, s32 *, s32);
extern void CdReadyCallback(void *);
extern void Cd_ReadyCallback_800128C8(s32);
extern s32 CdPosToInt(s32 *);
extern s32 VSync(s32);

s32 Cd_Issue_80012A0C(CdCommand *c) {
    CdManager *p;

    if (c->com == 0x20) {
        p = &D_800E3950_cd;
        p->readDst = p->readPtr = c->data[1];
        p->readCount = p->readLeft = c->data[2];
        p->readFlag = c->flag;

        if (CdControl(6, c->param, c->result) == 1) {
            CdReadyCallback(Cd_ReadyCallback_800128C8);
            D_800E3950_cd.state = 0x40000;
            c->com = 9;
            p->issueTime = VSync(-1);
            return 1;
        }
    } else {
        D_800E3950_cd.wait = 0;

        if (CdControl(c->com, c->param, c->result) == 1) {
            switch (c->com) {
            case 2:
                D_800E3950_cd.pos = -1;
                D_800E3950_cd.setlocPos = CdPosToInt(c->param);
                break;
            case 6:
                D_800E3950_cd.state = 0x40000;
                D_800E3950_cd.wait = 2;
                break;
            case 27:
                D_800E3950_cd.state = 0x10000;
                D_800E3950_cd.wait = 0x14;
                D_800E3950_cd.ticks = 0;
                break;
            case 9:
                D_800E3950_cd.state = 0x50000;
                break;
            case 21:
            case 22:
                D_800E3950_cd.state = 0x20000;
                D_800E3950_cd.wait = 2;
                break;
            case 14:
                D_800E3950_cd.modeTail = D_800E3950_cd.tail;
                break;
            }

            p = &D_800E3950_cd;
            p->lastCom = c->com;

            if (c->flag != 0) {
                *c->flag = 1;
            }

            p->tail = (p->tail + 1) % 16;
            p->issueTime = VSync(-1);
            return 1;
        }
    }

    return 0;
}
