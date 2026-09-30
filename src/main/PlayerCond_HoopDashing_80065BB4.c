/* PlayerCond_HoopDashing_80065BB4 - verified byte-identical */
extern short D_800F51E4;

// // Player condition 66: D_800F51E4 (D_800F51E0_gadgets.u.dashHoop.dashing) == 1, the Dash Hoop's dashing flag (PlayerAct_Jump and Player_Draw clear it). Hoop list: 2/3/5 -> 0x8D on it, 0x8D -> 5 on its negation.
int PlayerCond_HoopDashing_80065BB4(void) {
    return D_800F51E4 == 1;
}
