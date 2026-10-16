#include "ctx.h"

typedef struct {
    u32 pc0;                            // struct EXEC.pc0
    u32 gp0;                            // struct EXEC.gp0
    u32 t_addr;                         // struct EXEC.t_addr
    u32 t_size;                         // struct EXEC.t_size
    u32 unk10[11];
} Struct3C;

typedef struct {
    u8 unk0[0x10];
    Struct3C exec;                      // XF_HDR.exec
} StructB7710;

extern StructB7710 D_800B7710_exeHeader;

extern void Cd_ReadSectors_800113CC(s8, s32, u32, void *);
extern void Cd_Sync_8001256C(s32);

// Reads the PS-X EXE header from HED file `file` (its first sector), copies the
// exec info (+0x10) to *exec, then reads the body to its load address.
s32 Cd_LoadExe_80011C1C(s8 file, Struct3C *exec) {
    Cd_ReadSectors_800113CC(file, 0, 1, &D_800B7710_exeHeader);
    Cd_Sync_8001256C(0);
    *exec = D_800B7710_exeHeader.exec;
    Cd_ReadSectors_800113CC(file, 1, (exec->t_size + 0x7FF) >> 11, (void *)exec->t_addr);
    Cd_Sync_8001256C(0);
    return 0;
}
