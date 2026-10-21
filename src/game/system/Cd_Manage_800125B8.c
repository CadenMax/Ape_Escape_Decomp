#include "ctx.h"
#include "cd.h"

extern CdManager D_800E3950_cd;
extern u8 D_800A423C_strCdReadRetryRd[];
extern u8 D_800A425C_strCdManageReadRetry[];
extern u8 D_800A4274_strCdManageDiskError[];
extern u8 D_800A4290_strCdReadRetryEr[];

extern s32 Cd_XAManage_80012110(void);
extern s32 VSync(s32);
extern void printf();
extern void CdReadyCallback(void *);
extern s32 CdControlB(s32, void *, void *);
extern s32 CdSync(s32, s32);
extern s32 CdLastCom(void);
extern s32 CdControl(s32, s32, u8 *);
extern void Cd_Issue_80012A0C(CdCommand *);
extern void Cd_ReadyCallback_800128C8(s32);

// CD command state machine in D_800E3950_cd, called from the per-frame loops and
// from the Cd_Sync_8001256C / Cd_Flush_80012964 wait loops: issues queued commands,
// times out and retries data reads, and runs Cd_XAManage every 5th call while XA
// streams. Its debug messages name it: "CdManage: Read Retry",
// "Cd ReadRetry started(RD)...".
void Cd_Manage_800125B8(void) {
    CdManager *p;
    u8 f;
    CdCommand *e;

    p = &D_800E3950_cd;
    p->ticks++;

    switch (D_800E3950_cd.state) {
    case 0x10000:
        if (p->ticks % 5 == 0) {
            Cd_XAManage_80012110();
        }
        break;
    case 0x40000:
        if (VSync(-1) - p->issueTime >= 0x259) {
            D_800E3950_cd.state = 0xE0000;
            printf(D_800A423C_strCdReadRetryRd);
            CdReadyCallback(0);
        }
        break;
    case 0xE0000:
        while (CdControlB(0xE, &D_800E3950_cd.mode, D_800E3950_cd.result) == 0) {
        }

        D_800E3950_cd.readPtr = D_800E3950_cd.readDst;
        e = &D_800E3950_cd.q[D_800E3950_cd.tail];
        D_800E3950_cd.readLeft = D_800E3950_cd.readCount;

        if (CdControlB(6, (void *)e->param, (void *)e->result) == 1) {
            D_800E3950_cd.issueTime = VSync(-1);
            D_800E3950_cd.state = 0x40000;
            CdReadyCallback(Cd_ReadyCallback_800128C8);
            printf(D_800A425C_strCdManageReadRetry);
        }
        break;
    case 0xF0000:
        if (CdSync(1, 0) == 2 && CdLastCom() == 1) {
            f = p->result[0];
            if (f & 0x10) {
                CdControl(1, 0, D_800E3950_cd.result);
            } else if (f & 2) {
                D_800E3950_cd.state = 0x50000;
            } else {
                while (CdControlB(7, 0, D_800E3950_cd.result) == 0) {
                }
                while (CdControlB(0xE, &D_800E3950_cd.mode, D_800E3950_cd.result) == 0) {
                }
            }
        } else {
            CdControl(1, 0, D_800E3950_cd.result);
        }
        break;
    default:
        switch (CdSync(1, 0)) {
        case 2:
            if (D_800E3950_cd.tail != D_800E3950_cd.head) {
                Cd_Issue_80012A0C(&D_800E3950_cd.q[D_800E3950_cd.tail]);
            } else {
                if (D_800E3950_cd.state == 0x20000) {
                    D_800E3950_cd.pos = D_800E3950_cd.setlocPos;
                }

                D_800E3950_cd.state = 0;
            }
            break;
        case 5:
            printf(D_800A4274_strCdManageDiskError);

            if (D_800E3950_cd.state == 0x40000) {
                D_800E3950_cd.state = 0xE0000;
                printf(D_800A4290_strCdReadRetryEr);
            } else {
                D_800E3950_cd.state = 0xF0000;
                CdControl(1, 0, D_800E3950_cd.result);
            }
            break;
        }
        break;
    }
}
