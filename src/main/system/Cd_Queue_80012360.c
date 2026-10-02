#include "ctx.h"
#include "cd.h"

extern CdManager D_800E3950_cd;
extern u8 D_800A4220_strCdCurFlowWarning[];

extern void func_800A3800();
extern s32 Cd_Issue_80012A0C(CdCommand *);

s32 Cd_Queue_80012360(u8 cmd, s32 *args, s32 result, u8 *flag) {
    s32 n;
    CdCommand *c;

    { s32 t; s32 q; t = D_800E3950_cd.head + 1; q = t / 16; n = t - q * 16; }
    if (n == D_800E3950_cd.tail) {
        c = &D_800E3950_cd.q[n];
        func_800A3800(D_800A4220_strCdCurFlowWarning);
        while (Cd_Issue_80012A0C(c) == 0) {
        }
    }
    D_800E3950_cd.q[D_800E3950_cd.head].com = cmd;
    if (args == 0) {
        D_800E3950_cd.q[D_800E3950_cd.head].param = 0;
    } else {
        D_800E3950_cd.q[D_800E3950_cd.head].param = D_800E3950_cd.q[D_800E3950_cd.head].data;
        *D_800E3950_cd.q[D_800E3950_cd.head].data = args[0];
        if (cmd == 0x20) {
            ((s32 *)&D_800E3950_cd.q[D_800E3950_cd.head])[2] = args[1];
            ((s32 *)&D_800E3950_cd.q[D_800E3950_cd.head])[3] = args[2];
        }
    }
    D_800E3950_cd.q[D_800E3950_cd.head].result = result;
    D_800E3950_cd.q[D_800E3950_cd.head].flag = flag;
    D_800E3950_cd.head = (D_800E3950_cd.head + 1) % 16;
    if (flag != 0) {
        *flag = 0;
    }
    if (D_800E3950_cd.state == 0) {
        D_800E3950_cd.state = 0x50000;
    }
    return 1;
}
