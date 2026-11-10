// seids.h: sound effect ids, the index into D_800B2DC8_seTable (src/game/sound/sound.c) that Sound_PlaySE_800878D0,
// Sound_PlaySEAt_80087AF8, Obj_PlaySE_80055424, Sound_PlayLooped_800879B8, Sound_StopSE_80088144, the SE pitch / volume
// calls and Monkey_QueueVoice_80033764 take. Ids 0x00-0xAB are the common bank (SE table bank 0, the Sound Test's
// Common Test range); 0xAC-0xC5 are the stage bank (bank 2), whose sounds change with the stage, so they stay numbers.
//
// No string or table names a sound, so an id is named after the one event that plays it, never after how it sounds.
// An id is named only when every code site of it is in functions whose verified names agree on that event
// (experiments/runtime/verified.tsv), and the name says only that; where it was also seen played by that event in the
// running game the comment says so and cites the record (experiments/runtime/verify/2026-11-05-se-ids-round16/); a
// bare "(game)" or "game" after a function is that function's own ledger level, not a sighting of the sound.
// Ids played from unrelated places (the menu sounds 0x00-0x03, the hit, explosion and debris sounds) stay numbers;
// docs/sound.md "Sound effect ids" lists what stays and why. The numbered names (SE_CAPTURE_n, SE_PROPELLER_n ...)
// are sounds of one event told apart only by when they play.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef SEIDS_H
#define SEIDS_H

// ---- Spike and the stage ----------------------------------------------------------------------------------------
// Seen: r16-E3-ta-countdown / r16-E3-race-countdown (Transition_StageStartUpdate_80095110, game): 0x06 twice in the
// Time Attack record and three times in the race record, 60 VSyncs apart, then 0x07 once 60 VSyncs later.
#define SE_COUNTDOWN_TICK 0x06      // each step of the race / Time Attack start countdown
#define SE_COUNTDOWN_END 0x07       // the countdown's end (with Countdown_SetDigit_80098410(1), from the code)
// Seen: r16-E0-ff-buttons, Spike's state script plays it on the jump take-off (state 8); the code site is
// Monkey_StartJump_80035A9C (stage kinds 3 / 6 / 8 and room 0x46).
#define SE_JUMP 0x11
// PlayerAct_Land_800667D0 (a landing with moveY >= 0x21) and Monkey_StartJump_80035A9C (queued for the last frame
// of the jump animation, stage kinds 3 / 6 / 8 and room 0x46).
#define SE_LAND 0x13
#define SE_DOOR 0x7B                // Game_Transition_8005D130: TRANSITION_DOOR_LOADING and TRANSITION_DOOR_ENTERED
#define SE_MESSAGE_OBJ_ACTIVATE 0x0F // MessageObj_Activate_80071814, every kind it handles
#define SE_SPLASH 0x72              // with effect 0x100 at every site: Player_SplashIn_8006B8A8, Monkey_Splash_80039268 (both game), a slingshot pellet entering water (Projectiles_Move_80084D64), the RC car changing area kind (RCCar_Update_80099588), Mechanism_FallingFloorUpdate_80140D4C
// Spike's hurt kinds: each id goes with one Player_StartHurtEffect_8006C348 kind, from a damaging floor
// (Player_Update_800607E0, surface 1-3) or a contact (Player_HandleContact_80067028, attack 0x300 / 0x200 / 0x400).
#define SE_HURT_KIND_1 0x34
#define SE_HURT_KIND_2 0x33
#define SE_HURT_KIND_3 0x35
// Swimming (Player_Update_800607E0, the HUD oxygen meter D_800F4E70_hudPanels.oxygen).
#define SE_OXYGEN_LOW 0x23          // while swimming, every 25 frames below 0x12C and every 10 frames below 0x96
#define SE_OXYGEN_REFILL 0x40       // at the surface, refilling from below 0x1C2 after the meter drained
#define SE_OXYGEN_FULL 0x41         // at the surface, the meter reaching 0x258 (full)
#define SE_SWIM_BOOST 0x3E          // the swim boost (D_800F5290_swim.boostEffectTimer = 0x1C, Player_SwimBoostWake_8006BF70)
#define SE_LIGHT_COLUMN 0xA7        // Effect_StartLightColumn_8006B37C (game)
#define SE_MACHINE_GUN_SHOT 0x76    // PlayerShot_Spawn_80085324, SHOT_MACHINE_GUN
#define SE_MISSILE_LAUNCH 0x4C      // EnemyShot_Spawn_80059324, enemy shot type 6 (D_800AF8E0_missileLaunchProfiles)

// ---- Gadgets -------------------------------------------------------------------------------------------------------
// Monkey Radar loops (Radar_UpdateGadget_80099E50, Gadget_StopSounds_8007A1E0). Seen: r16-E3-radar-aim, radar in hand in
// Fossil Field: the right stick held up started 0x26, held down stopped it and started 0x25, released stopped 0x25. The
// signal-strength test and the pitch are from the code (the record has no strength column).
#define SE_RADAR_SIGNAL 0x26        // aimed with Radar_SignalStrength_8009A284 > 0; its pitch follows the strength
#define SE_RADAR_NO_SIGNAL 0x25     // aimed with no signal
#define SE_STUN_CLUB 0x3D           // StunClub_Update_8009A8E0 loop, player states 0x8A-0x8D with the club in hand
#define SE_PROPELLER_1 0x1D         // Propeller_Update_8009B2A0 loop, player states 0x80-0x82
#define SE_PROPELLER_2 0x1E         // Propeller_Update_8009B2A0 loop, player states 0x83-0x84
#define SE_DASH_HOOP_1 0x2C         // DashHoop_Update_800987C0 loop from the dash start, its volume following the charge
#define SE_DASH_HOOP_2 0x2D         // DashHoop_Update_800987C0 loop in player state 0x8D while dashing
#define SE_RC_CAR_ENGINE 0x16       // the RC car's engine loop (D_800B21B0_rcCarEngineSe): Collision_Set_80071EA4 starts it with the car's node, RCCar_EngineSound_80072A74 places and pitches it
#define SE_RC_CAR_ENGINE_STOP 0x17  // RCCar_EngineSound_80072A74, when the car stands still and the engine loop is stopped

// ---- Monkeys -----------------------------------------------------------------------------------------------------
// Seen: r16-E1-radar-buttons, Monkey_StartJump queues it and Monkeys_UpdateVoiceQueue_800337E4 plays it (Fossil Field).
#define SE_MONKEY_JUMP 0x44         // Monkey_StartJump_80035A9C (outside stage kinds 3 / 6 / 8 and room 0x46), Monkey_StartJumpPhased_80036984
#define SE_MONKEY_THROW 0x49        // Monkey_ThrowRunning_800342BC, Monkey_ThrowCoconut_8003442C
// Monkey_LookVoice_80035770 (game; 0x56 seen queued and played, 2026-10-08-ingame-tests-round1/q1-verdicts.tsv), by
// MonParams.variant.
#define SE_MONKEY_LOOK_40 0x55      // variants 0x40 and 0xC0
#define SE_MONKEY_LOOK 0x56         // the other variants
#define SE_MONKEY_LOOK_0 0x57       // variants 0 and 0x140
// The capture: Capture_UpdateEffects_8006C734 (game; timer 30 -> 1) plays 0x36-0x3C in order, and the Final Get
// boss capture (FinalGet_CaptureStart_8013EA24, FinalGet_CaptureSequence_8013EA9C) reuses 0x36-0x39 and 0x3B. 0x37
// and 0x3B are also played by zako handlers, so they stay numbers.
#define SE_CAPTURE_1 0x36           // timer 30, the start
#define SE_CAPTURE_3 0x38           // timer 18
#define SE_CAPTURE_4 0x39           // timer 14
#define SE_CAPTURE_5 0x3A           // timer 1, the end
#define SE_CAPTURE_7 0x3C           // timer 1, the end

// ---- Enemies, mechanisms and bosses (one handler or one handler family each) --------------------------------------
#define SE_ZAKO_START_ATTACK 0x62   // ZAKO types 0x0D, 0x10, 0x13 entering their attack (state 2): the StartAttack / StartWindup / CheckAttack copies that play it (four other type 0x10 copies play 0x6F)
#define SE_ZAKO_TYPE05_21_31_SPOT 0x63   // ZakoAI_Type05_21_31_SpotPlayer_80053D08 (flags bits 24-25 not 2)
#define SE_ZAKO_TYPE05_21_31_CHARGE 0xA1 // ZakoAI_Type05_21_31_ChargeSE_800539D4
#define SE_ZAKO_TYPE06_ALERT 0x9E   // ZakoAI_Type06_CheckAlert_80140FD4 (game)
#define SE_ZAKO_TYPE0A_FRONT_EFFECT 0xA3 // ZakoAI_Type0A_FrontEffect_8013DF04, with effect 0x100
#define SE_ZAKO_TYPE11_SHAKE 0x99   // ZakoAI_Type11_Update_8013D914: ZakoAI_Type11_SticksShaken_8013D000, then every 10 frames of state 4
#define SE_ZAKO_TYPE11_DEATH 0x9A   // ZakoAI_Type11_StartDeath_8013D608 (game)
#define SE_ZAP_BARRIER 0x66         // the looped sound of the Specter Land zap barriers (Mechanism_ZapBarrier* / FlagZapBarrier*) and the room 0x51 shock fence (Mechanism_ShockFenceUpdate_8013F370), all game
#define SE_SHUTTLE 0x7D             // Mechanism_ShuttleUpdate_8013EDD0 loop within 0x1800 (The Great Wall)
#define SE_SHRINK_AWAY 0xAA         // Mechanism_ShrinkAwayUpdate_801421E4, when it starts shrinking
#define SE_RIDE_CAR_LAND 0x19       // SpecterLand_RideStep_80140430, the ride car landing from a hop (with Camera_Shake)
#define SE_ROOM46_BOSS_SEEKER 0x97  // SpecterLand_Room46Boss_SeekersUpdate_8013E2BC (game)
#define SE_TVTOWER_DRONE 0x96       // TVTower_Boss_UpdateDrones_8013F8B8 (game): at random while a drone moves (timer & 0x1F == 0), and when it starts bouncing
#define SE_TVTOWER_DRONE_BURST 0x90 // TVTower_Boss_UpdateDrones_8013F8B8: with TVTower_Boss_DroneBurst_8013F838 (drone state 3)
#define SE_GALAXY_GAME_OVER 0x50    // GalaxyMonkey_GameOver_8013E754 loop ("GAME OVER")
#define SE_GALAXY_MESSAGE_CHAR 0xA4 // GalaxyMonkey_UpdateMessage_80138150, each character typed out

#endif
