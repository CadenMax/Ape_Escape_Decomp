#ifndef HUD_H
#define HUD_H

// The HUD panel state: the single object D_800F4E70_hudPanels, 0x24 bytes (the
// last field used is the s32 at 0x20; the next symbol, D_800F4EA0_playerAnimSets,
// starts at +0x30). flags picks the panels Hud_Draw_8005E120 draws each frame;
// the Hud_Show* functions start a panel and its Hud_Draw* function slides it in,
// holds it and slides it out, then clears its bit. Several fields are also
// reached through absolute aliases, which stay as they are:
// D_800F4E72_hudChipPending = chipPending, D_800F4E84_hudLastDamage = lastDamage, D_800F4E88_hudOxygen = oxygen,
// D_800F4E8C = unk1C, D_800F4E8E_playerBlink = playerBlink,
// D_800F4E90_hudPanelFlags = flags. Evidence: docs/hud.md.

// flags bits
#define HUD_CHIPS 0x01    // Game.energyChips counter (Hud_DrawChipCounter_80095A04)
#define HUD_HINTS 0x02    // shoulder-button hints (Hud_DrawButtonHints_80046BE4)
#define HUD_MONKEYS 0x04  // monkey counter (Hud_DrawMonkeyPanel_8009537C)
#define HUD_LIVES 0x08    // lives (Hud_DrawLivesPanel_80095770)
#define HUD_COOKIES 0x10  // cookies (Hud_DrawCookies_8005E4D8)
#define HUD_GADGETS 0x20  // gadget ring (Hud_DrawGadgets_800816F8)

typedef struct HudPanels {
    s16 chipTimer;          // 0x00 chip-counter frame count: 0x4B on show, done at 0x5B (Hud_DrawChipCount_8005FDA0)
    u8 chipPending;         // 0x02 chips not yet counted up; the counter shows Game.energyChips minus this (alias D_800F4E72_hudChipPending)
    u8 chipTickDelay;       // 0x03 frames to the next count-up tick (reset to 3)
    s16 hintsOffsetY;       // 0x04 y shift of the button hints while the lives panel slides (0; slide y - 0x1C in Hud_DrawLivesPanel, -0x14 in Hud_ShowLivesPanel, -0x1C in Pause_Run)
    u8 pad06[2];
    s16 monkeyTimer;        // 0x08 monkey panel slide/hold timer (0x28 per phase)
    s16 monkeyPhase;        // 0x0A monkey panel phase: 0 start, 1 slide in, 2 hold, 3 slide out, 4 done
    s16 livesTimer;         // 0x0C lives panel slide/hold timer (0x28 per phase)
    s16 livesPhase;         // 0x0E lives panel phase, as monkeyPhase
    s16 livesFlash;         // 0x10 extra-life flash timer (0x34 from Hud_ShowLivesPanel_800956E0 arg1)
    u8 pad12[2];
    s16 lastDamage;                  // 0x14 the n (cookies taken) of the last Player_Damage_8005E720 call, nothing reads it (runtime evidence/exp-hud-cookieloss-readers.json.gz); alias D_800F4E84_hudLastDamage
    s16 unk16;                  // 0x16 set to 12 by Player_Damage_8005E720 together with unk14, never read or counted down (same evidence)
    s16 oxygen;             // 0x18 oxygen meter, 0..600 (Player_Update_800607E0; alias D_800F4E88_hudOxygen). The game's help text calls it the "oxygen meter" (PAL .bin 0x29FDB3); at 0 Spike takes Player_Damage(5)
    s16 oxygenDraining;     // 0x1A 1 while oxygen drains, 0 while it refills
    s16 unk1C;                  // 0x1C Hud_ShowCookies_8005E45C zeroes it (or caps it at 0x14 when the cookie panel is already up), Pause_Run sets 0x14; no C reader
    s16 playerBlink;        // 0x1E Spike's blink frames after a hit (alias D_800F4E8E_playerBlink)
    s32 flags;              // 0x20 HUD_* panel bits; 0x32 on room entry (alias D_800F4E90_hudPanelFlags)
} HudPanels;

#endif
