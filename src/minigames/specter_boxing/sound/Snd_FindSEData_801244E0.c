#include "ctx.h"
#include "sound.h"

extern SndBank D_8016ED00_sndBanks[];
extern SndCtl D_80170F00_sndCtl;
extern SndBankHdr *D_8016F3F0_sndBankHeader;
extern u16 *D_8016F3EC_sndSEProgramTable;
extern u8 *D_8016F3D8_sndProgramTable;
extern u8 *D_8016F3E0_sndVelocityTable;

s32 Snd_FindSEData_801244E0(u8 id, u8 prog, u8 key) {
    SndCtl *s;
    SndBankHdr *h;
    u16 *t;
    s32 off;
    s32 ret;

    s = &D_80170F00_sndCtl;
    h = D_8016ED00_sndBanks[id].hdr;
    s->bank = (u8 *)h;
    D_8016F3F0_sndBankHeader = h;
    off = h->seProgOff;
    D_8016F3EC_sndSEProgramTable = t = (u16 *)((u8 *)h + h->seMapOff);
    if (off != -1 && !(id & 0x80) && s->seVoiceMax != 0 && D_8016ED00_sndBanks[id].used == 1 && t[0] >= prog) {
        u32 sh = 1;
        u32 hf;
        if (t[prog + 1] != 0xFFFF && t[t[prog + 1] >> sh] >= key) {
            D_8016F3D8_sndProgramTable = (u8 *)h + off;
            D_8016F3E0_sndVelocityTable = (u8 *)h + h->velOff;
            hf = t[prog + 1] >> 1;
            ret = (s32)((u8 *)h + h->seMapOff) + t[key + hf + 1];
            goto end; // skips the shared ret = 0; an early return or if/else reallocates registers; needed for the byte match
        }
    }
    ret = 0;
end:
    return ret;
}
