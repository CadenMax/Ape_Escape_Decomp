#ifndef MONKEY_H
#define MONKEY_H

#include "gadget.h"

// One monkey: an entry of D_800E55C0_monkeys[8] (stride 0x250, cleared as 0x94
// words by Game_ResetActors_80010B50). The first 0x60 bytes are the object header shared
// with the player and the RC car (model, position, collision shape).
// Fields are named only where the code or a PCSX-Redux check proves the
// meaning (see docs/monkeys.md); the rest keep their offset name, with a
// comment on what the code does with them.
// Monkey.lampClut values (Monkey_LampColour_80039BB0). Monkey_UpdateLamp_80039C58 maps them to glow
// modes 0 / 1 / 2, which Effect_DrawGlow_8006AC50 draws blue / yellow / red. The game's help text:
// blue "all's well", yellow "it's on guard", red "in a panic", and the lamp turns red when the
// monkeys notice Spike (PAL .bin 0x2C52D1 / 0x2C52E8 / 0x2C5304 / 0x2C5340). Red is the alerted value.
#define LAMP_BLUE 0         // calm
#define LAMP_YELLOW 0x1C0   // on guard: flags bit 19, or alerted with the lost-sight count flags.b[1] within 1 of Monkey_LostSightLimit (limit - b[1] < 2; the limit is always 2, so at least one lost-sight check)
#define LAMP_RED 0x380      // alerted

// Monkey.state values watched in PCSX-Redux (docs/monkeys.md, field 0x7A): 4 while the monkey roams, 3 once it is
// caught (Monkey_Think_800412D0 sets 3 on a net hit). Round 20 (Fossil Field, 4 monkeys, 3 near slots; Spike placed
// 400 from each monkey in turn, then the Time Net put in his hand by RAM writes, evidence/exp-r20-mstates-ff): 0 the monkey that has not been in the near set since the
// scene loaded (it went 0 -> 4 when a near-set pass took it in, with Spike 3,128 from it); 1 the active monkey left out of the near set, the farthest
// from Spike, at each Monkeys_SelectNearest_800426E4 pass (4 -> 1, and back to 4 when Spike came near). A netted
// monkey vanished and stayed 3 for 600 VSyncs: it leaves the near set, so Monkey_Think_800412D0 never runs its
// catchFlash -> 2 step; 2 (empty slot, and how Monkeys_SaveStates_800334E8 saves a caught monkey) stays a number.
#define MONKEY_STATE_NOT_YET_NEAR 0
#define MONKEY_STATE_FAR 1
#define MONKEY_STATE_CAUGHT 3
#define MONKEY_STATE_ACTIVE 4

// Monkey.action values (Monkey_SetAction_80033240, D_800AEA20_monkeyActionInfo index), docs/monkeys.md "Action
// numbers". Action 4 is the edge jump (MonkeyAct_Jump_8003F550, run in action 4 and watched in PCSX-Redux:
// experiments/runtime/verified.tsv, exp-v-m7-monkey-jump). The attack actions are named after the developers' "MON PRM"
// debug window labels of their attack slots (D_800AEC94_monkeyAttackSlots[slot].action; slots 5 and 6, actions 0x38
// and 0x39, have no label). Round 3 (below) adds the actions that one verified function sets.
#define MONKEY_ACTION_JUMP 0x04
#define MONKEY_ACTION_COCONUT 0x1B      // slot 3 "Coconut"
#define MONKEY_ACTION_STONE 0x1C        // slot 4 "Stone"
#define MONKEY_ACTION_MGUN 0x21         // slot 0 "Mgun"
#define MONKEY_ACTION_MISSILE 0x22      // slot 1 "Missile"
#define MONKEY_ACTION_BANANA 0x23       // slot 2 "Banana"
#define MONKEY_ACTION_SCRATCH 0x37      // slot 7 "Scratch"
// Round 3: actions set by one function whose name is verified (experiments/runtime/verified.tsv): code-proof, or
// watched in PCSX-Redux where the line says (game). The rest stay numbers.
#define MONKEY_ACTION_IDLE 0x01         // Monkey_StartIdle_80036320
#define MONKEY_ACTION_NOTICE 0x07       // Monkey_StartNotice_80035800
#define MONKEY_ACTION_RUN_ATTACK 0x08   // the run in which Monkey_PickRunAttack_80037440 throws (game)
#define MONKEY_ACTION_SWIM_TURNING 0x0C // Monkey_StartSwimTurning_80035F74 (game)
#define MONKEY_ACTION_HIDDEN_MOVE 0x1D  // Monkey_StartHiddenMove_80035A10
#define MONKEY_ACTION_FLY 0x1E          // MonkeyAct_Fly_8003CDA4 (game)
#define MONKEY_ACTION_FLY_HIT 0x20      // Monkey_FlyHit_80035EC4 (game)
#define MONKEY_ACTION_SWIM 0x24         // Monkey_StartSwim_80035F3C (game)
#define MONKEY_ACTION_HOP 0x2A          // Monkey_StartHop_80036480
#define MONKEY_ACTION_FALL 0x2F         // Monkey_StartFall_80035D38
#define MONKEY_ACTION_LAND 0x30         // Monkey_Land_80035DF8
#define MONKEY_ACTION_JUMP_UP 0x31      // MonkeyAct_JumpUp_8003FD9C (game)
#define MONKEY_ACTION_NODE_ANIM_START 0x32 // Monkey_StartNodeAnim_80035938
#define MONKEY_ACTION_NODE_ANIM_END 0x34   // Monkey_EndNodeAnim (game, 800335F0)
#define MONKEY_ACTION_FLY_END 0x36      // Monkey_EndFly_80035E8C (game)
#define MONKEY_ACTION_DASH 0x3D         // Monkey_StartDash_800360F8
#define MONKEY_ACTION_DASH_BRAKE 0x3E   // Monkey_StartDashBrake_8003614C
#define MONKEY_ACTION_DASH_STOP 0x3F    // Monkey_StartDashStop_80036194
// Round 18, seen in Fossil Field with Spike placed near the monkey (experiments/runtime/evidence/exp-r18-m8-front2,
// r18-m8-club, r18-m8-spin; counts in VSyncs, the records' rows): the calm walk (2, alerted 0), the alerted run after
// the notice (7 -> 3, alerted 1; it kept 660-860 from Spike); a Stun Club hit: 5 for 30 VSyncs
// (Monkey_TakeHit_80035BF0), 0x25 for 12, then 6 to the end of each record (after 6 the code starts
// Monkey_StartLookAtTarget_800363C4 if calm, else Monkey_Decide_800378E0).
#define MONKEY_ACTION_WALK 0x02
#define MONKEY_ACTION_RUN 0x03
#define MONKEY_ACTION_HIT 0x05
#define MONKEY_ACTION_GET_UP 0x06
#define MONKEY_ACTION_KNOCKED_DOWN 0x25
// Round 19, seen in Fossil Field: a Stun Club spin sphere (attack 0x14, hit power 0x10) gave 0x40, hp 1000 -> 700, for 28
// VSyncs and then a new decision with no knock-down (evidence/exp-r19-m40-spin, Spike placed beside it); a Magic Punch
// (attack 0x836, power 0x30; the punch put in Spike's hand by poking heldGadget) gave 0x41, hp 1000 -> 500, for 30
// VSyncs and then 0x25, still running when the record ends 67 VSyncs later (actionTimer 0x28 in the code)
// (evidence/exp-r19-m41-punch, thrown from Spike placed 250 from it on each of four sides). 0x40 is also what a hit sets on an action whose hit response is 1. Attack words per club move: evidence/exp-r19-club-attack-words.
#define MONKEY_ACTION_HIT_LIGHT 0x40
#define MONKEY_ACTION_HIT_STRONG 0x41

// Monkey.flags.w bits written by one function only, code-proof (monkey.c; names verified): the rest stay numbers.
#define MONKEY_FLAG_TURNED_TO_TARGET 0x2000000  // set only by Monkey_TurnToTarget_8003CC5C, cleared by Monkey_Think each frame
#define MONKEY_FLAG_TARGET_DETECTED 0x10000000  // written only by Monkey_DetectTarget_800405E4: set when it returns 1

// Round 23 (runtime round 23, records experiments/runtime/evidence/exp-r23-mf-*; one record row per VSync, the game
// updates every second VSync). Each record's note states its forced setups. Bits 20, 22, 23, 26, 27 and 29 stay
// numbers (verify/2026-11-15-round23/R0-not-named.md).
// Bit 18. Code-proof: the only reader is Radar_CanTrackMonkey_8009A25C, and Monkey_SetEdge_8003B694 clears it on an
// edge with MONKEY_EDGE_NO_RADAR and sets it on any other edge (from the code). The records show it clear while a
// monkey is on such an edge (exp-r23-mf-06-hide from tick 648; exp-r23-mf-4d-near slots 0 and 2); the radar itself
// was not used in these runs.
#define MONKEY_FLAG_RADAR_TRACKABLE 0x40000
// Bit 19. Set only by Monkey_StartLookAtTarget_800363C4. Seen in Fossil Field (exp-r23-mf-ff-guard: Spike placed 900
// from the monkey at load, camera held on it, cookies held at 5): set at tick 130 in action 1, when the lamp value became LAMP_YELLOW; the
// lamp is yellow in the screenshots from tick 138 to 154 while the monkey ran actions 0x10 and 0x11; at tick 152 the
// notice (action 7) cleared it and the lamp value became LAMP_RED (red in the screenshot at tick 162). An exec watch
// put the call at tick 129, from Monkey_Think (exp-r23-mf-ff-guard-w).
#define MONKEY_FLAG_ON_GUARD 0x80000
// Bit 21. Set when a hit, a fall or a landing plays SE 0x4E (Monkey_TakeHit_80035BF0, Monkey_StartFall_80035D38,
// Monkey_Land_80035DF8), which they skip while it is set; Monkeys_Update_80042E38 clears it once the hit reaction is
// over (from the code). Seen with two Stun Club hits in Fossil Field (exp-r23-mf-ff-club3: the club put in Spike's
// hand by a RAM write, Spike re-placed beside the monkey every 30 VSyncs and the right stick pushed up, cookies held at
// 5): each hit
// played 0x4E once (exec watch, ticks 23 and 143) and set the bit; it stayed set through actions 5, 0x25 and 6 and was
// cleared at tick 128, 2 VSyncs after the monkey was back in action 1.
#define MONKEY_FLAG_HIT_SOUND_PLAYED 0x200000
// Bit 24. Set by MonkeyAct_Fly_8003CDA4 when a flying monkey's hp is 400 or less; cleared by Monkey_StartFly_8003583C
// (from the code). Seen in Specter Land room 0x4F with the first flying monkey's hp poked to 400 at load
// (exp-r23-mf-4f-crash, camera held on it, cookies held at 5): set at tick 4; the saucer flew to a node trailing black smoke, came down
// and exploded at tick 144 (Monkey_EndFly, action MONKEY_ACTION_FLY_END, hp back to 1000), and the monkey went on on
// foot with the bit still set to the end of the record (tick 402).
#define MONKEY_FLAG_FLY_CRASHING 0x1000000
// Bit 30. Monkey_Hide_80036B44's flag (see the flags comment in Monkey). Seen in room 0x06 in Time Attack
// (exp-r23-mf-06-hide: the scene made from the level select by writing its cursor (era 1, level 0) and pressing START;
// cookies held at 5, no other RAM writes, no input, camera held on the monkey from tick 570): it jumped onto a hanging pot, and at tick 648 it took an edge with MONKEY_EDGE_HIDDEN and the bit was
// set; the screenshots at 648 and 652 still show it at the pot's mouth, from 656 it is not drawn and the pot's lid is
// open, and it stayed hidden to the end of the record (tick 734).
#define MONKEY_FLAG_HIDDEN 0x40000000
// Round 24 (records experiments/runtime/evidence/exp-r24-mw-*: one row per VSync with a write watch on one monkey's
// flags.w and edgeFlags, the pc and ra of every store logged). Bits 26 and 29 stayed numbers
// (verify/2026-11-16-round24/R0-not-named.md); round 25 named 26 (below).
// Bit 20. Set by Monkey_EnterNode_80040DB0 whenever one of its node triggers started an action, cleared by
// Monkey_Think_800412D0 each update; while set, the alerted and calm decisions return at once (from the code). Seen in
// exp-r24-mw-06 (scene build/runtime/r23-ta-room06.state, made from the level select by writing its cursor and pressing START; cookies held
// at 5, camera held on monkey slot 0 for the whole run): set at tick 689 by EnterNode's store at 0x80041278 (ra in
// Monkey_SelectNode_8003B094, which calls it for nodeHistory[1], here node 18, with node 30 pushed next) as the monkey
// in the hanging pot stopped in action 0, cleared 2 VSyncs later by Monkey_Think; the screenshot at tick 690 shows
// the pot with its lid open and no monkey drawn.
#define MONKEY_FLAG_NODE_ACTION_STARTED 0x100000
// Bit 22. Cleared on every node arrival and set by the branches of Monkey_EnterNode_80040DB0 for the four wait flags
// (node flags 4, 8, 0x8000, 0x10000, see docs/monkeys.md); while set, Monkey_StartEdgeAction_80036CF0 starts no edge
// action (from the code). Seen in exp-r24-mw-06 (setups above): set at tick 689 by the store at 0x80041248, the
// node-flag-0x10000 branch (from the code; node 18's flags read 0x110000 from RAM at load), as the monkey stopped in
// action 0 inside the pot, and still set when the record ends (tick 762).
#define MONKEY_FLAG_NODE_WAIT 0x400000
// Bit 23. Code-proof: Monkey_SetEdge_8003B694 clears it on an edge with MONKEY_EDGE_NO_ATTACKS and sets it on any
// other edge, and it gates every attack pick (Monkey_PickAttack_800373AC, Monkey_PickRunAttack_80037440,
// Monkey_PickFlyAttack_800374D8). exp-r24-mw-4d1 (scene sl-room4d, Spike placed at monkey slot 0 + (900, 0, 0) at load,
// cookies held at 5) shows only the bit following the edge: slot 1, alerted, was cleared at tick 620 by SetEdge's
// stores on an edge 0x2002 and set again at 682 on an edge 0x2. No attack was looked for.
#define MONKEY_FLAG_ATTACKS_ALLOWED 0x800000
// Bit 27. Code-proof: set by Monkey_SpreadGoalField_8004088C when a spread step reached no new node, cleared by
// Monkey_ClearGoalField_80040810 and by the spread and routing code once the field is used. exp-r24-mw-ff3 (scene
// fossil-field-start, Spike placed at monkey slot 0 + (900, 0, 0) at load, cookies held at 5) shows those writers only:
// slot 3's bit set at ticks 366 and 894 by SpreadGoalField's store at 0x80040B88, cleared at 322 and 1102 by
// ClearGoalField called from Monkeys_SelectNearest_800426E4 and at 846 from Monkey_NextGoal_8003ADBC. Nothing on screen
// shows it.
#define MONKEY_FLAG_GOAL_FIELD_DONE 0x8000000
// Round 25 (records experiments/runtime/evidence/exp-r25-mw-*: the same write watch, no camera hold; scene
// fossil-field-start, Spike placed at the watched monkey + (800, 0, 0) at load, cookies held at 5, no pad input).
// Bit 26. Monkey_EnterNode_80040DB0 sets it on arrival at a node with node flag 0x20 and clears it at any other node;
// with it set, the alerted decision picks MonkeyAct_InPlace (action 0xB) when Spike is 300-1500 away, and the routing
// cone narrows to rcos(0x38) (from the code). exp-r25-mw-ff3-near: slot 3, at node 191 with the bit set at load (as in
// exp-r24-mw-ff3), noticed Spike at tick 33 (action 7) and from tick 57 to the end of the record (702) stayed in
// action 0xB, its position unchanged, 800 from him. exp-r25-mw-ff0-near, the same setup on slot 0 (bit clear): after
// its notice at tick 158 it ran (actions 3, 8, 4, 3) and was 1,350 from him at tick 474. The screenshots, with no
// camera hold, do not show either monkey.
#define MONKEY_FLAG_HOLD_NODE 0x4000000
// Bit 29 stays a number: both round-25 records show it set with MONKEY_FLAG_TARGET_DETECTED at the notice (ticks 33
// and 158) by Monkey_DetectTarget_800405E4's line-of-sight store (pc +0x1CC, ra +0x190), and nothing reads it in C.

// Monkey.edgeFlags / MonkeyEdge.flags bits (round 23; the other bits stay numbers, table in docs/monkeys.md).
// 0x4000: Monkey_Think hides the monkey while it is on the edge and Monkeys_UpdateNear does not draw it (from the
// code); seen in exp-r23-mf-06-hide (MONKEY_FLAG_HIDDEN above).
#define MONKEY_EDGE_HIDDEN 0x4000
// 0x4000000: Monkey_SetEdge_8003B694 clears MONKEY_FLAG_RADAR_TRACKABLE on it (code-proof; the records show the bit
// clear on such edges, see above).
#define MONKEY_EDGE_NO_RADAR 0x4000000
// 0x200 (round 24, code-proof): Monkey_SetEdge_8003B694 sets Monkey.avoidNode to the node the edge starts from,
// Monkey_PushNode_800350A0 sets it to the previous node on arrival, and Monkey_StartEdgeAction_80036CF0,
// Monkey_DecideAlert_80037570 and Monkey_DecideCalm_80037928 leave it instead of resetting it to -1. The records show only
// SetEdge writing it: set at tick 642 of exp-r24-mw-06 (setups above) on an edge 0x80203 from node 26 to 29, cleared at
// 228 of exp-r24-mw-ff0 (scene fossil-field-start, Spike placed at the monkey + (900, 0, 0) at load, cookies held at 5,
// camera held on the monkey).
#define MONKEY_EDGE_AVOID_FROM_NODE 0x200
// 0x2000 (round 24, code-proof): the only reader is Monkey_SetEdge_8003B694, which clears MONKEY_FLAG_ATTACKS_ALLOWED
// on it (see above, exp-r24-mw-4d1).
#define MONKEY_EDGE_NO_ATTACKS 0x2000


// An entry of Monkey.animTable, 8 bytes per animation id (Anim_SampleTable_80014E54).
typedef struct MonkeyAnim {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame
    u16 framesPerKey;
    u16 firstKey;
} MonkeyAnim;

typedef struct Monkey {
    s32 model;              // 0x00 model header (bone count at +4)
    u8 pad04[0xC];          // 0x04 same bytes as the model slots SkinnedModel.bones/colours/prims (Model_Bind_80015AE0,
                            //      Model_DrawWithClut_80017DB4 get this object as its model)
    u8 *verts;              // 0x10 vertex array, 8 bytes per vertex
    MATRIX *boneMats;           // 0x14 MATRIX * per bone
    s32 animData;           // 0x18 animation data (from D_800EC410_game)
    u8 rootTrans[8];        // 0x1C root-bone translation
    s32 posX;               // 0x24 position (also the start of the collision shape)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    s32 moveX;                  // 0x30 this frame's displacement (shared header, as Player/RCCar); a monkey writes -vel * k during hit actions 5 / 0x41; never read for a monkey (runtime: after a Stun Club hit Monkey_Think wrote it on each of the 9 updates of a 30-VSync record that ends mid-hit, evidence/exp-r19-slide-watch; the value was 0 on every row of evidence/exp-r19-slide-m3; both with Spike placed 120 beside the monkey and the club put in his hand by RAM writes)
    s32 moveY;                  // 0x34 a monkey only zeroes it (Monkey_Init); never read for a monkey
    s32 moveZ;                  // 0x38 as moveX
    SVECTOR dirCopy;              // 0x3C Monkey_Think copies dir here on each pass that gets past its early returns (Monkey_Think_800412D0 in monkey.c) and nothing reads it (runtime evidence/exp-monkey-prevdir-readers.json.gz)
    s16 radius;                 // 0x44 collision radius (0x40), shape+0x20
    s16 height;                 // 0x46 collision height (0x100); the shape centre is posY - height/2, so -0x100 (actions with info bit 4) hangs the body below the position
    s16 attack;                  // 0x48 the collision shape's attack word (shape+0x24, CollisionShape.attack); a monkey only zeroes it
    s16 collFlags;          // 0x4A CollisionShape.flags: bit 15 = pushes the player / RC car, bit 14 = type-8 attacks ignore it
    s16 collNode;           // 0x4C collision node index (Collision_Set); only collision code reads it
    s16 collLife;               // 0x4E collision-shape life (CollisionShape.life, shape+0x2A): Collision_Set writes 0 for this type-3 body; Monkey_Init zeroes it
    s32 contact;            // 0x50 bits 28-31 kind of object touching, low 12 bits collider index
    u8 pad54[8];            // 0x54 the shared object layout's CollisionShape slots (unk30/floorObj); only
                            //      Game_ResetActors_80010B50's clear of the whole slot touches it; no other access in
                            //      retail or the 1999 prototype
    u16 animFrame;          // 0x5C
    s16 animId;                 // 0x5E current animation id (index into animTable)
    SVECTOR dir;            // 0x60 facing direction
    SVECTOR toDest;         // 0x68 direction to dest (0x1000 at spawn)
    SVECTOR vel;            // 0x70 per-frame velocity added to the position
    u8 action;              // 0x78 current action
    u8 alerted;             // 0x79 1 while chasing Spike (the alerted decision sets it, the calm one clears it)
    u8 state;               // 0x7A 0 not yet in the near set, 1 left out of the near set, 2 empty/removed, 3 caught (stays 3 in the game, round 20), 4 active
    u8 nearSlot;            // 0x7B slot in D_800E55B0_nearMonkeys
    u8 id;                  // 0x7C monkey id
    s16 animStart;          // 0x7E animation start frame
    s16 screenX;            // 0x80
    s16 screenY;            // 0x82 screen y of the point 0x190 above the position (Monkey_IsOffscreen_80039404)
    SVECTOR angVel;         // 0x84 turn per frame (RotMatrix'd into dir)
    s16 unk8C;              // 0x8C set 0x64 by Monkey_Init_8003A434; nothing reads it
    s16 hp;                     // 0x8E hit points: 1000 at spawn and fly start; -300/-400/-500 per attack hit (power 0x10/0x20/0x30), -200 when flying; removed below 0 in room 0x46, a flying monkey crashes at <= 400
    u16 catchFlash;         // 0x90 state-3 (caught) countdown; only ever set to 1 (Monkey_Init), so state 3 ends on its first Think
                            //      frame and Monkey_Draw's catchFlash % 3 blink never runs
    s16 actionTimer;            // 0x92 per-action frame counter: counts up during hit actions 5 / 0x41 (the monkey does not move: a Stun Club hit held posX/posZ for all 30 VSyncs of action 5, evidence/exp-r19-slide-m3, Spike placed beside it) and the fall (0x2F: y = hopBaseY + 6t^2), counts down the knock-down (0x25: 5 or 40 frames, from the code)
    s16 turnSteps;              // 0x94 frames left applying the per-frame turn in mat to dir
    s16 actionTime;         // 0x96 frame counter of the current action when it is not clip-timed: 0 at the start, the action ends once it
                            //      passes actionLen (runtime: every monkey jump counted 0 -> actionLen; evidence/exp-monkey-actiontime.json.gz)
    s16 lookTime;               // 0x98 frames left in a look hold (10-29); target checked every 8 frames
    s16 idleWait;               // 0x9A frames of idle (action 1) before the next look
    MATRIX mat;                 // 0x9C per-frame turn step (rotation by +-step about Y, Monkey_PlanTurn), applied to dir while turnSteps > 0
    VECTOR dest;            // 0xBC destination position
    u8 padCC[8];            // 0xCC only Game_ResetActors_80010B50's clear of the whole slot touches it; no other access
                            //      in retail or the 1999 prototype
    s8 ignoreTargetCount;       // 0xD4 calls of Monkey_IgnoreTargetDir left (4 after its 3% roll); while > 0 that returns true and Monkey_AttackChance returns attack 7's chance * 100 (other attacks fall off the end with no return value)
    u8 lod;                 // 0xD5 level of detail
    u8 startNodeCount;      // 0xD6 candidate start nodes
    u8 goalGroupCount;      // 0xD7 goal groups in this monkey's table (the -1-terminated rows of goalNodes[id]) (runtime evidence/exp-monkey-goal-groups.json.gz)
    u8 goalGroup;           // 0xD8 current goal group; the developers' goal debug printf calls it 'grp'
    u8 groupGoalsTaken;      // 0xD9 goals taken from the current group; at groupGoalCount[goalGroup] the group advances
    u8 groupGoalCount[8];    // 0xDA goal nodes in each group: the goal is picked at random among them (runtime evidence/exp-monkey-goal-groups.json.gz)
    u8 hitCooldown;             // 0xE2 frames an attack hit (contact 0xB) is ignored after a hit or fall (30, 90 for action 0x30)
    u8 hopFrame;            // 0xE3
    s16 hopBaseY;               // 0xE4 hop base height; also the fall start height (posY + 0x80, action 0x2F)
    s16 goalNode;           // 0xE6
    s16 groupPickedMask;      // 0xE8 bit per entry of the current group already picked; cleared when the group advances
    s16 goalAge;                // 0xEA goal-field spread passes since the goal was set (> 0xA8C picks the next goal)
    s16 avoidNode;              // 0xEC node routing must not step back to (the node left by a special edge move; -1 = none)
    s16 spreadCount;            // 0xEE qualifying links the last goal-field spread found (a node with several counts more than once); 1 after a new goal
    s16 popStep;                // 0xF0 hide/show scale step: counts up to 1 while flags.h[1]&3 is 1 (show) or 2 (hide); Monkey_Draw scales the bones while it is <= 0; it starts at 0 (Monkey_Init, Monkey_Hide), so the scale lasts one frame
    u16 nodeHistory[6];     // 0xF2
    VECTOR turnFrom;        // 0x100
    VECTOR turnTo;          // 0x110
    s16 turnLeft;           // 0x120 turn steps left
    s16 turnTotal;          // 0x122
    s16 bodyHitCooldown;        // 0x124 frames (120 after a hit or a fall) in which a contact of kind 3 (a type-3 pushing body) does not count as a hit; Monkey_CheckHit tests it only in action 2, idle/looking, or on a 0x8000 edge
    u16 hitKind;            // 0x126 last hit (8 = net -> caught, 0xB = attack)
    u16 actionLen;          // 0x128 length of the current action in frames (jump duration, 0xC for attacks; see actionTime)
    VECTOR jumpStart;       // 0x12C
    VECTOR jumpVel;         // 0x13C
    s32 lampClut;                // 0x14C helmet-lamp colour as a CLUT offset (+ MonParams.variant, Model_DrawWithClut_80017DB4): LAMP_BLUE 0 calm, LAMP_YELLOW 0x1C0 on guard, LAMP_RED 0x380 alerted
    s16 lampFlash;              // 0x150 lamp flash frames (10 after a colour change or a banana throw)
    s32 unk154;                 // 0x154 reset to -1 together with loopSnd0/loopSnd1 and with flags bit 21 (hit-sound latch); nothing stores a real value
    s16 unk158;                 // 0x158 50-frame countdown started with the hit sound 0x4E (flags bit 21); only counted down
    s32 loopSnd0;           // 0x15C looping-sound handle (sound 0x6050)
    s32 loopSnd1;           // 0x160 looping-sound handle (sound 0x602D)
    u16 pad164;             // 0x164 only Game_ResetActors_80010B50's clear of the whole slot touches it; no other
                            //      access in retail or the 1999 prototype
    s16 velDamp;            // 0x166 velocity damping
    s16 shadowSize;         // 0x168
    struct MonkeyAnim *animTable; // 0x16C 8 bytes per animation id: {start, end, framesPerKey, firstKey} (Anim_SampleTable_80014E54)
    s16 animSpan;           // 0x170
    s16 animOfs;            // 0x172
    u16 missileCooldown;        // 0x174 frames before the next missile attack (90 after one)
    s16 linkTargetDot[50];  // 0x176 per link slot i of the current node (i < openLinkCount): XZ dot(to target, to link i)
                            //       (Monkey_ScoreLinks); not per node id: rooms have up to ~200 nodes (Ancient Plain goal node 197,
                            //       runtime evidence/exp-monkey-goal-groups.json.gz)
    u8 linkBlocked[50];     // 0x1DA per link slot: 1 when link i fails Monkey_CanTakeLink (Monkey_MarkBlockedLinks)
    s32 targetDist;         // 0x20C distance to the chase target (D_800B4DB8_monkeyTarget)
    s32 playerDist;         // 0x210 distance to Spike
    s32 destDist;               // 0x214 XZ distance to dest (runtime evidence/exp-monkey-destdist.json.gz)
    s32 destDist3D;             // 0x218 3D distance to dest (Vec_Distance), next to the XZ destDist (runtime evidence/exp-monkey-destdist.json.gz)
    s32 targetAngle;        // 0x21C angle from facing to the target
    s16 speed;                  // 0x220 current move speed (200 at spawn; 50 while jumping); arrival radius
    s8 shotsLeft;               // 0x222 attack repeats left (slot count x MON PRM count); the attack action ends at <= 0
    s16 edgeA;              // 0x224 current edge (node pair)
    s16 edgeB;              // 0x226
    u32 edgeFlags;          // 0x228 from D_800B4DDC_monkeyEdges
    u16 nodeWait;               // 0x22C frames to wait at a flag-4 node (action 0x42), from the node's +0x10
    u8 climbDir;                // 0x22E current edge is near-vertical: 0 no, 1 climbing up, 2 climbing down (y grows downward)
    s32 flyTime;                // 0x230 frames since the fly started (hidden < 30, climbing < 240, hittable > 240)
    s32 flyCenterX;             // 0x234 fly circle centre (the start node's position)
    s32 flyCenterY;             // 0x238 written only (the fly paths use X and Z)
    s32 flyCenterZ;             // 0x23C
    s16 flyRadius;              // 0x240 fly circle radius, from the edge parameter
    s16 nodeAnim;               // 0x242 animation id for the node animation (actions 0x32-0x34), +1 per phase
    s16 nodeAnimEndless;                 // 0x244 node +0x12 / 100; when >= nodeAnimLoops the loop never ends while the target is far
    s16 nodeAnimLoops;          // 0x246 loops of the node animation (node +0x12 % 100), counted in flags.b[0]
    union {
        u32 w;              // bit 30: Monkey_Hide_80036B44's flag (it also turns collision off); func_80036B98 clears it and
                            // turns collision back on; while set Monkey_Think skips its collision-on and hit checks.
                            // bit 31: the first 30 frames of a fly (Monkey_StartFly_8003583C, MonkeyAct_Fly_8003CDA4);
                            // while set Monkeys_UpdateNear_80042B88 skips the monkey's near-monkey update
        u16 h[2];
        u8 b[4];            // b[0] node-animation loop count (code only), b[1] lost-sight count (runtime: counts to
                            // Monkey_LostSightLimit during an alerted search, then 0; evidence/exp-monkey-flags-bytes.json.gz).
                            // One union because the flag bits (>= 0x10000) are read and written as the whole word
    } flags;                // 0x248

    u32 flags2;                 // 0x24C bit 0 speed burst (set at a flag-0x1000 node while alerted, decays over actionLen), bit 1 registered with collision, bit 2 fly with flyChaseMode != 1 (random points around the fly centre; holds the action-0x1E speed at 0x168)
} Monkey;

// One node of the monkey route graph: an entry of D_800B4DC0_monkeyNodes
// (0x18 bytes, D_800B4DD8_monkeyNodeCount of them). Monkeys_InitRoom_800395AC
// points the table at the room's route block + 0x488 and fills in the link
// list pointers. See docs/monkeys.md.
typedef struct MonkeyNode {
    u32 flags;              // 0x00 arrival triggers and routing rules, table in docs/monkeys.md (4 wait, 0x400 rides a zako vertex, 0x2000 re-entry after a fall, ...)
    s16 x;                  // 0x04 position (an offset from the room object with flag 1)
    s16 y;                  // 0x06
    s16 z;                  // 0x08
    u8 linkCount;           // 0x0A entries in links
    u8 openLinkCount;       // 0x0B links with bit 0x4000 (the ones Monkey_NodeLink counts and the pickers roll over)
    u16 *links;             // 0x0C node index in the low 14 bits, 0x4000 = can be taken; sorted by node index
    s16 param;              // 0x10 flag-dependent: wait frames, trigger distance, room object, zako spawn (x100 with 0x400/0x10000), mechanism id, node animation (anim*100 + dir)
    u16 param2;             // 0x12 second parameter: zako vertex (flag 0x400); with flag 0x80000 two counts, /100 and %100 (Monkey.nodeAnimEndless, nodeAnimLoops)
    u8 goalField[4];        // 0x14 goal-routing field, one byte per near slot (Monkey.nearSlot)
} MonkeyNode;

// One attack slot of a MON PRM set (see D_800AEC94_monkeyAttackSlots for the
// action and weapon behind each slot).
typedef struct MonAttack {
    u16 count;              // 0x00 0 = slot off; times the slot's repeat count gives Monkey.shotsLeft
    u16 chance;             // 0x02 percent per roll (Monkey_AttackChance)
    s16 minDist;            // 0x04 target distance range the attack fires in
    s16 maxDist;            // 0x06
} MonAttack;

// A "MON PRM" parameter set: an entry of D_800B4DB0_monParams (0x88 bytes,
// indexed by Monkey.id), which points at the room monkey data + 0x2A. The names
// are the developer's labels from the MON PRM debug window
// (DebugMenu_SetupMonParams_80043110) where it binds the field.
typedef struct MonParams {
    u16 variant;            // 0x00 0/0x40/0xC0/0x140: CLUT offset (added to lampClut in Monkey_Draw_80039EF4), voice set and attached model (>> 6)
    s16 speed1;             // 0x02 "Speed1": move speed (Monkey_UpdateSpeed; both speeds 0 = a monkey that stays in place)
    s16 speed2;             // 0x04 "Speed2": move speed, most Monkey_UpdateSpeed cases; 0 = no foot effects, no walk animation for actions 3/8
    s16 unk06;              // 0x06 file data: no code reads it, in retail or the 1999 prototype
    s16 idleChance;         // 0x08 percent chance of idling after a look (Monkey_DecideCalm)
    s16 idleTime;           // 0x0A idle length base (Monkey_StartIdle: idleWait = 2t - (2 * rand) % t)
    s16 sight[8];           // 0x0C sight distance per target posture: "TO-MEI" "RUN" "WALK" "SEISHI" "HAI+FURI" "HAI" "FUSE" "MARU"
    s16 radarStats;         // 0x1C radar card digits: level*1000 + speed*100 + attack*10 + alert
    MonAttack attacks[8];   // 0x1E "Mgun" "Missile" "Banana" "Coconut" "Stone", two unlabelled, "Scratch"
    char radarName[12];     // 0x5E name shown on the radar card
    char radarText[30];     // 0x6A text line at the bottom of the radar card
} MonParams;

// Per-action info: D_800AEA20_monkeyActionInfo[Monkey.action], 8 bytes each (0x218 bytes, 67
// entries, up to D_800AEC38_monkeyIdDebug). Evidence: docs/monkeys.md.
typedef struct MonkeyActionInfo {
    s32 anim;               // 0x00 animation clip for the action (Monkey_AnimId_80032EA4)
    u32 flags;              // 0x04 bits 0-1 hit response (1 = a hit sets action 0x40, 2+ = damage + Monkey_TakeHit);
                            //      bit 2 ends when the clip ends; bit 3 attack; bit 4 body below the position
                            //      (height -0x100); bit 5 collision registered; bit 6 can react to Spike
} MonkeyActionInfo;

// One attack slot: D_800AEC94_monkeyAttackSlots[8], 8 bytes each (the table in docs/monkeys.md).
// MonParams.attacks[slot] holds the per-monkey count, chance and range of the same slot.
typedef struct MonkeyAttackSlot {
    u8 repeat;              // 0x00 times attacks[slot].count gives Monkey.shotsLeft (Monkey_TryAttack_8003712C)
    u8 action;              // 0x01 Monkey.action the attack starts (Monkey_TryAttack_8003712C)
    s16 model;              // 0x02 D_800F46F0_monkeyAttachModels index Monkey_Draw_80039EF4 draws while attacks[slot].count != 0, -1 = none
    u32 classes;            // 0x04 bit 0 stand (Monkey_PickAttack_800373AC), bit 1 run (Monkey_PickRunAttack_80037440), bit 2 fly (Monkey_PickFlyAttack_800374D8)
} MonkeyAttackSlot;

// src/game/monkeys/monkey.c
#ifndef DECLARES_Monkey_CaughtVariant_80032E78
extern u16 Monkey_CaughtVariant_80032E78(void);
#endif
extern s32 Monkeys_ClearSavedStates_8003319C(void);
extern void Monkeys_SaveStates_800334E8(void);
extern void Monkeys_InitRoom_800395AC(void);
extern s32 Monkeys_Update_80042E38(void);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
#ifndef DECLARES_D_800AEC46_aliveMonkeys
extern s16 D_800AEC46_aliveMonkeys;
#endif
extern u8 D_800AECD8_variantAttachModel[];
extern MonParams *D_800B4DB0_monParams;
extern Monkey D_800E55C0_monkeys[8];
extern GadgetModel D_800F46F0_monkeyAttachModels[16];

#endif
