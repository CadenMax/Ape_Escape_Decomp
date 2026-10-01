#include "ctx.h"
extern void *D_80118C18_padFuncSendAuto;
extern void *D_80118C1C_padFuncChkEng;
extern void *D_80118C20_padFuncRecvAuto;
extern s32 LibPad_dirSendAuto_80114418();
extern s32 LibPad_dirChkEngCmd_8011482C();
extern s32 LibPad_dirRecvAuto_801144EC();
// Psy-Q LIBPAD _padInitDirSeq, op-for-op twin of main 0x8002D990.
void LibPad_padInitDirSeq_801143E4(void) {
    D_80118C18_padFuncSendAuto = LibPad_dirSendAuto_80114418;
    D_80118C1C_padFuncChkEng = LibPad_dirChkEngCmd_8011482C;
    D_80118C20_padFuncRecvAuto = LibPad_dirRecvAuto_801144EC;
}
