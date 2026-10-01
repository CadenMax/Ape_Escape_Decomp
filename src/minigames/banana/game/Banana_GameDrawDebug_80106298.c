#include "ctx.h"

// Field names are the labels of the debug overlay's own format strings (MINI3.EXE D_801000DC_elapsedFmt...D_80100164_sumFmt).
typedef struct {
    u8 pad0[0x85D8];
    s16 elapsed;                // 0x85D8 "ELAPSED"
    s16 loop;                   // 0x85DA "LOOP" (printed + 1)
    u8 pad85DC;
    u8 span;                    // 0x85DD "SPAN"
    s8 timing;                  // 0x85DE "TIMING"
    u8 pad85DF[4];
    u8 match[2];                // 0x85E3 left / right pom-pom check bits (Banana_GameCheckStep): & 4 = "MOVE" OK, & 1 = "POS" OK
    u8 pad85E5;
    s16 sum;                    // 0x85E6 "SUM"
    s16 pointLast;              // 0x85E8 "POINT LAST"
    u8 level;                   // 0x85EA "LEVEL" (printed + 1)
    s8 phase;                   // 0x85EB "PHASE" (printed as 5 - phase)
} Obj;

extern void func_80107910(char *, char *, ...);
extern void Banana_DebugTextPrint_80107338(void *, s32, s32, s32, char *, s32);
extern char D_801000DC_elapsedFmt[];
extern char D_801000E8_loopFmt[];
extern char D_801000F4_levelFmt[];
extern char D_80100100_phaseFmt[];
extern char D_8010010C_spanFmt[];
extern char D_80100118_timingFmt[];
extern char D_80100124_leftMoveFmt[];
extern char D_80100134_posFmt[];
extern char D_80100140_rightMoveFmt[];
extern char D_80100150_pointLastFmt[];
extern char D_80100164_sumFmt[];
extern char D_80118CE4_okStr[];
extern char D_80118CE8_ngStr[];

void Banana_GameDrawDebug_80106298(Obj *o, s32 arg1) {
    char buf[32];

    func_80107910(buf, D_801000DC_elapsedFmt, o->elapsed);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 8, 2, buf, 0);
    func_80107910(buf, D_801000E8_loopFmt, o->loop + 1);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 11, 3, buf, 0);
    func_80107910(buf, D_801000F4_levelFmt, o->level + 1);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 10, 4, buf, 0);
    func_80107910(buf, D_80100100_phaseFmt, 5 - o->phase);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 10, 5, buf, 0);
    func_80107910(buf, D_8010010C_spanFmt, o->span);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 11, 6, buf, 0);
    func_80107910(buf, D_80100118_timingFmt, o->timing);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 9, 7, buf, 0);
    func_80107910(buf, D_80100124_leftMoveFmt, (o->match[0] & 4) ? D_80118CE4_okStr : D_80118CE8_ngStr);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 22, 2, buf, 0);
    func_80107910(buf, D_80100134_posFmt, (o->match[0] & 1) ? D_80118CE4_okStr : D_80118CE8_ngStr);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 29, 3, buf, 0);
    func_80107910(buf, D_80100140_rightMoveFmt, (o->match[1] & 4) ? D_80118CE4_okStr : D_80118CE8_ngStr);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 22, 4, buf, 0);
    func_80107910(buf, D_80100134_posFmt, (o->match[1] & 1) ? D_80118CE4_okStr : D_80118CE8_ngStr);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 29, 5, buf, 0);
    func_80107910(buf, D_80100150_pointLastFmt, o->pointLast);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 22, 7, buf, 0);
    func_80107910(buf, D_80100164_sumFmt, o->sum);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, arg1, 29, 8, buf, 0);
}
