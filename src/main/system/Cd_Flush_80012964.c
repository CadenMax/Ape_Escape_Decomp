#include "ctx.h"
#include "cd.h"

extern CdManager D_800E3950_cd;
extern void Cd_Manage_800125B8(void);
extern void func_8002E540(s32);

void Cd_Flush_80012964(s32 mode) {
    if (D_800E3950_cd.tail != D_800E3950_cd.head) {
        if (mode == -1) {
            D_800E3950_cd.tail = D_800E3950_cd.head;
            return;
        }
        while (D_800E3950_cd.state != 0) {
            Cd_Manage_800125B8();
            if (D_800E3950_cd.state & 0x10000) {
                D_800E3950_cd.state = 0x50000;
            }
            func_8002E540(2);
        }
    }
}
