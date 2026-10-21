#include "ctx.h"

extern char D_800A5CB0_strTimCount[];
extern char D_800A5CC0_strTimPmode[];

extern void DebugText_Log_8008D144(char *, s32);
extern void LoadImage2(u32 *, void *);
extern void DrawSync(s32);
extern void printf(char *, u32);
extern void exit(s32);
extern void *Tim_UnpackRle4A_80068F6C(u32 *, s32, s32, s32);
extern void *Tim_UnpackRle4B_8006901C(u32 *, s32, s32, s32);
extern void Mem_Sfree_8008C144(void *);

// Uploads a list of TIM images (id 0x10; ids 0x10010 / 0x20010 have 4-bit RLE pixel data unpacked by
// Tim_UnpackRle4A / Tim_UnpackRle4B) to VRAM with LoadImage2 according to their pixel mode; an unknown mode
// prints "Tim Pmode" and exits. Callers: Load_HandleFile_80011970, Load_NowLoading_80011754, the boot module
// (Boot_ShowPadNotice) and the cutscene module (Cutscene_LoadSceneFiles).
void Tim_LoadList_80068D70(u32 *p) {
    s32 n = 0;
    u32 id;
    s32 sz;
    s32 sz2;
    void *q;

    for (;;) {
        id = *p;
        switch (id) {
        default:
            DebugText_Log_8008D144(D_800A5CB0_strTimCount, n);
            return;
        case 0x10:
            p++;
            n++;

            switch (*p & 0xF) {
            case 2:
                p++;
                LoadImage2(p + 1, p + 3);
                p += *p >> 2;
                DrawSync(0);
                continue;
            case 8:
            case 9:
                p++;
                LoadImage2(p + 1, p + 3);
                p += *p >> 2;
                DrawSync(0);
                LoadImage2(p + 1, p + 3);
                p += *p >> 2;
                DrawSync(0);
                continue;
            default:
                printf(D_800A5CC0_strTimPmode, *p);
                exit(1);
            }
            break;
        case 0x10010:
        case 0x20010:
            p++;
            n++;

            if ((*p & 0xF) == 8) {
                p++;
                LoadImage2(p + 1, p + 3);
                p += *p >> 2;
                DrawSync(0);
                sz = ((s16 *)p)[4] * ((s16 *)p)[5];
                sz2 = sz * 2;

                if ((id >> 16) == 1)
                    q = Tim_UnpackRle4A_80068F6C(p + 3, sz2, sz2, sz);
                else
                    q = Tim_UnpackRle4B_8006901C(p + 3, sz2, sz2, sz);
                LoadImage2(p + 1, q);
                Mem_Sfree_8008C144(q);
                break;
            }

            // the error exit sits after the loop body; an inline printf/exit lands here instead.
            // Needed for the byte match
            goto err;
        }

        p += *p >> 2;
        DrawSync(0);
        continue;
    err:
        printf(D_800A5CC0_strTimPmode, *p);
        exit(1);
        return;
    }
}
