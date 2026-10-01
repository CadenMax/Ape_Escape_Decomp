#include "ctx.h"
#include "cd.h"

extern CdManager D_800E3950_cd;
extern u8 D_800A423C_strCdReadRetryRd[];
extern u8 D_800A425C_strCdManageReadRetry[];
extern u8 D_800A4274_strCdManageDiskError[];
extern u8 D_800A4290_strCdReadRetryEr[];

extern s32 Cd_XAManage_80012110(void);
extern s32 func_8002E540(s32);
extern void func_800A3800();
extern void func_80024098(void *);
extern s32 func_8002431C(s32, void *, void *);
extern s32 func_80024044(s32, s32);
extern s32 func_80023F20(void);
extern s32 func_800240AC(s32, s32, u8 *);
extern void Cd_Issue_80012A0C(CdCommand *);
extern void Cd_ReadyCallback_800128C8(s32);

// CD read state machine in D_800E3950_cd, serviced once per frame: issues reads,
// times out and retries. Its debug messages name it: "CdManage: Read Retry",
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
        if (func_8002E540(-1) - p->issueTime >= 0x259) {
            D_800E3950_cd.state = 0xE0000;
            func_800A3800(D_800A423C_strCdReadRetryRd);
            func_80024098(0);
        }
        break;
    case 0xE0000:
        while (func_8002431C(0xE, &D_800E3950_cd.mode, D_800E3950_cd.result) == 0) {
        }
        D_800E3950_cd.readPtr = D_800E3950_cd.readDst;
        e = &D_800E3950_cd.q[D_800E3950_cd.tail];
        D_800E3950_cd.readLeft = D_800E3950_cd.readCount;
        if (func_8002431C(6, (void *)e->param, (void *)e->result) == 1) {
            D_800E3950_cd.issueTime = func_8002E540(-1);
            D_800E3950_cd.state = 0x40000;
            func_80024098(Cd_ReadyCallback_800128C8);
            func_800A3800(D_800A425C_strCdManageReadRetry);
        }
        break;
    case 0xF0000:
        if (func_80024044(1, 0) == 2 && func_80023F20() == 1) {
            f = p->result[0];
            if (f & 0x10) {
                func_800240AC(1, 0, D_800E3950_cd.result);
            } else if (f & 2) {
                D_800E3950_cd.state = 0x50000;
            } else {
                while (func_8002431C(7, 0, D_800E3950_cd.result) == 0) {
                }
                while (func_8002431C(0xE, &D_800E3950_cd.mode, D_800E3950_cd.result) == 0) {
                }
            }
        } else {
            func_800240AC(1, 0, D_800E3950_cd.result);
        }
        break;
    default:
        switch (func_80024044(1, 0)) {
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
            func_800A3800(D_800A4274_strCdManageDiskError);
            if (D_800E3950_cd.state == 0x40000) {
                D_800E3950_cd.state = 0xE0000;
                func_800A3800(D_800A4290_strCdReadRetryEr);
            } else {
                D_800E3950_cd.state = 0xF0000;
                func_800240AC(1, 0, D_800E3950_cd.result);
            }
            break;
        }
        break;
    }
}
