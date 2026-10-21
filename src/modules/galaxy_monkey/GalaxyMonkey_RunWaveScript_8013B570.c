#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayState D_8013F420_playState;
extern GalaxyPlayers D_8013FC38_players;
extern GalaxyWaveCmd D_8013F1C0_waveScriptLoop[];

extern s32 GalaxyMonkey_SpawnEnemy_8013A7D4(s32, s16 *);
extern void GalaxyMonkey_SetEdgeWarning_8013C83C(s32, s8);
extern s32 GalaxyMonkey_CountEnemies_8013B538(void);
extern void GalaxyMonkey_SetTextPalette_80138390(s32);
extern void GalaxyMonkey_ShowMessage_80138120(s32, s32, u8 *, s32);

// Commands are 4 bytes {op, a, b, c}: 1 spawn type a at (b*19, c*12), 2 wait for no enemies, 3 direction given to new enemies (spawnDirX/Y = b<<6, c<<6), 4 wait b*c frames, 5 edge warning a for b frames, 6 level +1, 7 show "LEVEL nnn", 0xFF restart (pc = D_8013F1C0_waveScriptLoop, which is D_8013F1C4_waveScript - 4, so the pc++ after the switch lands on the first command).
void GalaxyMonkey_RunWaveScript_8013B570(void) {
    GalaxyWaveCmd *pc = D_8013F420_playState.pc;
    s16 *v = (s16 *)0x1F800000;

    if (D_8013FC38_players.pl[0].state + D_8013FC38_players.pl[1].state == 0) {
        return;
    }

    if (D_8013F420_playState.delay > 0) {
        D_8013F420_playState.delay--;
        return;
    }

    if (D_8013F420_playState.wait > 0) {
        D_8013F420_playState.wait--;
        return;
    }

    switch (pc->op) {
    case 1:
        v[0] = pc->b * 19;
        v[1] = pc->c * 12;

        if (GalaxyMonkey_SpawnEnemy_8013A7D4(pc->a, (s16 *)0x1F800000) == 0) {
            if (pc->b == 0x7F) {
                GalaxyMonkey_SetEdgeWarning_8013C83C(3, 0x1E);
            } else if (pc->b == -0x7F) {
                GalaxyMonkey_SetEdgeWarning_8013C83C(2, 0x1E);
            } else if (pc->c == 0x7F) {
                GalaxyMonkey_SetEdgeWarning_8013C83C(1, 0x1E);
            } else if (pc->c == -0x7F) {
                GalaxyMonkey_SetEdgeWarning_8013C83C(0, 0x1E);
            }
        }
        break;
    case 2:
        if (GalaxyMonkey_CountEnemies_8013B538() != 0) {
            pc--;
        }
        break;
    case 0xFF:
        pc = D_8013F1C0_waveScriptLoop;
        break;
    case 4:
        D_8013F420_playState.wait = pc->b * pc->c;
        break;
    case 3:
        D_8013F420_playState.spawnDirX = pc->b << 6;
        D_8013F420_playState.spawnDirY = pc->c << 6;
        break;
    case 5:
        GalaxyMonkey_SetEdgeWarning_8013C83C(pc->a, pc->b);
        break;
    case 6:
        if (++D_8013F420_playState.level > 100) {
            D_8013F420_playState.level = 101;
        }
        break;
    case 7:
        if (D_8013F420_playState.level != 101) {
            u8 *text;
            GalaxyMonkey_SetTextPalette_80138390(2);
            text = D_8013F420_playState.text;

            if (D_8013F420_playState.level >= 100) {
                text[6] = 'M';
                text[7] = 'A';
                text[8] = 'X';
            } else {
                text[6] = D_8013F420_playState.level / 100 % 10 + '0';
                text[7] = D_8013F420_playState.level / 10 % 10 + '0';
                text[8] = D_8013F420_playState.level % 10 + '0';
            }

            GalaxyMonkey_ShowMessage_80138120(0x88, 0x70, text, 0x8C);
        }
        break;
    case 0:
        break;
    }

    D_8013F420_playState.pc = pc + 1;
}
