#include "ctx.h"
#include "sound.h"

extern SndBank D_800E1240_sndBanks[];
extern SndCtl D_800F7680_sndCtl;
extern SndBankHdr *D_800E1930_sndBankHeader;
extern u16 *D_800E192C_sndSEProgramTable;
extern u8 *D_800E1918_sndProgramTable;
extern u8 *D_800E1920_sndVelocityTable;

s32 Snd_FindSETone_8009E90C(u8 id, u8 prog, u8 key) {
    SndCtl *s;
    SndBankHdr *h;
    u16 *t;
    s32 off;
    s32 ret;

    s = &D_800F7680_sndCtl;
    h = D_800E1240_sndBanks[id].hdr;
    s->bank = h;
    D_800E1930_sndBankHeader = h;
    off = h->seProgOff;
    D_800E192C_sndSEProgramTable = t = (u16 *)((u8 *)h + h->seMapOff);
    if (off != -1 && !(id & 0x80) && s->seVoiceMax != 0 && D_800E1240_sndBanks[id].used == 1 && t[0] >= prog) {
        u32 sh = 1;
        u32 hf;
        if (t[prog + 1] != 0xFFFF && t[t[prog + 1] >> sh] >= key) {
            D_800E1918_sndProgramTable = (u8 *)h + off;
            D_800E1920_sndVelocityTable = (u8 *)h + h->velOff;
            hf = t[prog + 1] >> 1;
            ret = (s32)((u8 *)h + h->seMapOff) + t[key + hf + 1];
            // goto end rather than return or an else: both change the code; needed for the byte match
            goto end;
        }
    }
    ret = 0;
end:
    return ret;
}
