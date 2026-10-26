#include "ctx.h"
#include "ski.h"

// The course data's head: byte offsets of its sections (cell grid, -, course header, BGM sequence).
typedef struct CourseFile {
    s32 cellsOfs;                       // CellGrid (Ski_InitCourseData_8011A034)
    s32 unk4;
    s32 hdrOfs;                         // the course header: nodes, gates, start line (Ski_InitCourseData_8011A034)
    s32 bgmOfs;                         // the course's BGM sequence (Ski_PlayBGM_8011E9FC)
} CourseFile;

extern s16 D_80140372_bgmSeq;
extern s16 D_80140376_bgmIndex;
extern s16 D_8014037A_bgmBank;
extern s16 D_80140420_bgmFadeStep;
extern u16 D_80140430_bgmVolume;
extern u8 *D_8014043C_sndTables;
extern u8 *D_80140440_courseData;
extern void Snd_StopOrPauseSeq_80134340(s16 seq, s16 mode);
extern void VSync(s32);
extern s16 Snd_OpenSeq_801334E0(s16 id, u8 *data);
extern void Snd_PlaySeq_801342A0(s16 seq);

void Ski_PlayBGM_8011E9FC(s16 bgm) {
    s16 r;
    u8 *p;

    if (D_80140372_bgmSeq >= 0) {
        Snd_StopOrPauseSeq_80134340(D_80140372_bgmSeq, 0);

        // Called through a cast where the bytes need it: it passes s32 where the function takes s16; it reads the s16 return value as s32.
        while (((s32 (*)(s32))Snd_CloseSeq_80133714)(D_80140372_bgmSeq) < 0) {
            VSync(0);
        }
    }

    D_80140430_bgmVolume = 0x2000;
    D_80140420_bgmFadeStep = 0;

    if (bgm >= 0) {
        if (bgm == 0) {
            p = D_80140440_courseData + ((CourseFile *)D_80140440_courseData)->bgmOfs;
        } else {
            p = D_8014043C_sndTables + ((s32 *)D_8014043C_sndTables)[bgm + 1];
        }

        D_80140376_bgmIndex = bgm;

        do {
            r = Snd_OpenSeq_801334E0(D_8014037A_bgmBank, p);
            D_80140372_bgmSeq = r;
        } while (r < 0);

        Snd_PlaySeq_801342A0(r);

        // Called through a cast where the bytes need it: it passes s32 where the function takes s16; it reads the s16 return value as s32.
        while (((s32 (*)(s32, s32))Snd_SetSeqVolume_80133C00)(D_80140372_bgmSeq, (s16)D_80140430_bgmVolume >> 7) < 0) {
            VSync(0);
        }
    } else {
        D_80140372_bgmSeq = -1;
        D_80140376_bgmIndex = -1;
    }
}
