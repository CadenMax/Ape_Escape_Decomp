#include "ctx.h"
#include "sound.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 pad18;
    s32 unk1C;
    s32 unk20;
} Hdr;

typedef struct {
    s32 unk0;
    Hdr *unk4;
    s32 unk8;
} Ent;

extern Ent D_8017E4C0_sndBanks[];
extern SndCtl D_801806C0_sndCtl;
extern Hdr *D_8017EBB0_sndBankHeader;
extern u16 *D_8017EBAC_sndSEProgramTable;
extern u8 *D_8017EB98_sndProgramTable;
extern u8 *D_8017EBA0_sndVelocityTable;

s32 Snd_FindSETone_80130000(u8 id, u8 prog, u8 key) {
    SndCtl *s;
    Hdr *h;
    u16 *t;
    s32 off;
    s32 ret;

    s = &D_801806C0_sndCtl;
    h = D_8017E4C0_sndBanks[id].unk4;
    s->bank = (u8 *)h;
    D_8017EBB0_sndBankHeader = h;
    off = h->unk20;
    D_8017EBAC_sndSEProgramTable = t = (u16 *)((u8 *)h + h->unk1C);
    if (off != -1 && !(id & 0x80) && s->seVoiceMax != 0 && D_8017E4C0_sndBanks[id].unk0 == 1 && t[0] >= prog) {
        u32 sh = 1;
        u32 hf;
        if (t[prog + 1] != 0xFFFF && t[t[prog + 1] >> sh] >= key) {
            D_8017EB98_sndProgramTable = (u8 *)h + off;
            D_8017EBA0_sndVelocityTable = (u8 *)h + h->unk14;
            hf = t[prog + 1] >> 1;
            ret = (s32)((u8 *)h + h->unk1C) + t[key + hf + 1];
            goto end;
        }
    }
    ret = 0;
end:
    return ret;
}
