#include "ctx.h"

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    u8 pad14[4];
    s32 unk18;
} Ent;

typedef struct {
    u32 state;
    u8 pad4[0x28];
    s32 unk2C;
    u8 pad30[0xC];
    s32 unk3C;
    u8 pad40[4];
    u8 unk44[8];
    s32 unk4C;
    s32 unk50;
    u8 pad54[8];
    s32 unk5C;
    s32 unk60;
    u8 pad64[4];
    s32 unk68;
    s32 unk6C;
    u8 unk70[4];
    s16 unk74;
    s16 unk76;
    Ent ent[1];
} CardState;

extern CardState D_800E3950_cd;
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
extern void Cd_Issue_80012A0C(Ent *);
extern void Cd_ReadyCallback_800128C8(s32);

// CD read state machine in D_800E3950_cd, serviced once per frame: issues reads,
// times out and retries. Its debug messages name it: "CdManage: Read Retry",
// "Cd ReadRetry started(RD)...".
void Cd_Manage_800125B8(void) {
    CardState *p;
    u8 f;
    Ent *e;

    p = &D_800E3950_cd;
    p->unk2C++;
    switch (D_800E3950_cd.state) {
    case 0x10000:
        if (p->unk2C % 5 == 0) {
            Cd_XAManage_80012110();
        }
        break;
    case 0x40000:
        if (func_8002E540(-1) - p->unk3C >= 0x259) {
            D_800E3950_cd.state = 0xE0000;
            func_800A3800(D_800A423C_strCdReadRetryRd);
            func_80024098(0);
        }
        break;
    case 0xE0000:
        while (func_8002431C(0xE, D_800E3950_cd.unk70, D_800E3950_cd.unk44) == 0) {
        }
        D_800E3950_cd.unk4C = D_800E3950_cd.unk50;
        e = &D_800E3950_cd.ent[D_800E3950_cd.unk74];
        D_800E3950_cd.unk60 = D_800E3950_cd.unk5C;
        if (func_8002431C(6, (void *)e->unk18, (void *)e->unk10) == 1) {
            D_800E3950_cd.unk3C = func_8002E540(-1);
            D_800E3950_cd.state = 0x40000;
            func_80024098(Cd_ReadyCallback_800128C8);
            func_800A3800(D_800A425C_strCdManageReadRetry);
        }
        break;
    case 0xF0000:
        if (func_80024044(1, 0) == 2 && func_80023F20() == 1) {
            f = p->unk44[0];
            if (f & 0x10) {
                func_800240AC(1, 0, D_800E3950_cd.unk44);
            } else if (f & 2) {
                D_800E3950_cd.state = 0x50000;
            } else {
                while (func_8002431C(7, 0, D_800E3950_cd.unk44) == 0) {
                }
                while (func_8002431C(0xE, D_800E3950_cd.unk70, D_800E3950_cd.unk44) == 0) {
                }
            }
        } else {
            func_800240AC(1, 0, D_800E3950_cd.unk44);
        }
        break;
    default:
        switch (func_80024044(1, 0)) {
        case 2:
            if (D_800E3950_cd.unk74 != D_800E3950_cd.unk76) {
                Cd_Issue_80012A0C(&D_800E3950_cd.ent[D_800E3950_cd.unk74]);
            } else {
                if (D_800E3950_cd.state == 0x20000) {
                    D_800E3950_cd.unk68 = D_800E3950_cd.unk6C;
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
                func_800240AC(1, 0, D_800E3950_cd.unk44);
            }
            break;
        }
        break;
    }
}
