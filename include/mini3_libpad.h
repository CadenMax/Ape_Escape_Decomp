// mini3_libpad.h: MINI3.EXE's copy of Psy-Q LIBPAD's per-port state, shared by the library functions under
// src/minigames/banana/psyq (MINI3 links the library as code built from the dump, not from Sony's objects). The
// names after a LIBPAD.H constant (InfoAct*, InfoMode*) are what PadInfoAct / PadInfoMode return for that constant.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef MINI3_LIBPAD_H
#define MINI3_LIBPAD_H

// The SIO0 (pad / memory card port) registers at 0x1F801040, as D_80118C64_sioRegs points at them (hardware register
// names: JOY_DATA, JOY_STAT, JOY_MODE, JOY_CTRL, JOY_BAUD).
typedef struct SioRegs {
    volatile u8 data;       // 0x0 JOY_DATA (1F801040h): the byte sent / received
    u8 pad1[3];             // 0x01 SIO0 register gap (hardware)
    volatile u16 stat;      // 0x4 JOY_STAT (1F801044h)
    u16 pad6;               // 0x06 SIO0 register gap (hardware)
    volatile u16 mode;      // 0x8 JOY_MODE (1F801048h)
    volatile u16 ctrl;      // 0xA JOY_CTRL (1F80104Ah)
    u16 padC;               // 0x0C SIO0 register gap (hardware)
    volatile u16 baud;      // 0xE JOY_BAUD (1F80104Eh)
} SioRegs;

// One actuator's info record (5 bytes), PadInfoAct's answer for InfoActFunc .. InfoActSign.
typedef struct PadActInfo {
    u8 func;                // 0x0 InfoActFunc
    u8 sub;                 // 0x1 InfoActSub
    u8 size;                // 0x2 InfoActSize
    u8 curr;                // 0x3 InfoActCurr
    u8 sign;                // 0x4 InfoActSign
} PadActInfo;

// One combination list (PadInfoComb): n bytes at data.
typedef struct PadCombEntry {
    u8 n;                   // 0x0 bytes in the list (PadInfoComb with b < 0)
    u8 pad1[3];             // 0x01 libpad's own table layout (MINI3 links Sony's libpad)
    u8 *data;               // 0x4 the list (PadInfoComb with b >= 0 returns data[b])
} PadCombEntry;

// A port's state block (0xF0 bytes); D_80118C14_padFuncPort2Info returns it for a port number.
typedef struct PadPort {
    u16 *idTable;           // 0x00 the pad's mode IDs (PadInfoMode InfoModeIdTable)
    PadActInfo *actInfo;    // 0x04 actuator records (PadInfoAct)
    PadCombEntry *combInfo; // 0x08 combination lists (PadInfoComb)
    u8 *unkC;               // 0x0C base of further 0xF0-byte port blocks (unkC + n * 0xF0 goes to the send/receive steps); 0 here
    struct PadPort *unk10;  // 0x10 the block's own address; PadGetState compares it with the block
    void (*sendFunc)();     // 0x14 command-sequence send step (0 = the default)
    s32 (*recvFunc)();      // 0x18 command-sequence receive step (0 = LibPad_padRecvAtLoadInfo_80112EE4)
    u8 pad1C[4];            // 0x1C libpad's own state block (MINI3 links Sony's libpad); the linked code never touches
                            //      these bytes by name
    u8 *alignData;          // 0x20 PadSetActAlign data argument
    u8 cmdParam;            // 0x24 one-byte command parameter
    u8 pad25[3];            // 0x25 libpad's own state block (MINI3 links Sony's libpad); the linked code never touches
                            //      these bytes by name
    u8 *actData;            // 0x28 PadSetAct data
    u8 *cmdData;            // 0x2C command data
    u8 *recvBuf;            // 0x30 caller receive buffer (PadInitDirect argument)
    u8 actLen;              // 0x34 PadSetAct length
    u8 cmdLen;              // 0x35 command data length
    u8 cmd;                 // 0x36 pending command byte, 0 = plain read
    u8 lastCmd;             // 0x37 command just completed
    u8 unk38;               // 0x38
    u8 pad39[3];            // 0x39 libpad's own state block (MINI3 links Sony's libpad); the linked code never touches
                            //      these bytes by name
    u8 *rxRaw;              // 0x3C raw received bytes (D_8011CB10_rxrawdata[port])
    u8 *txRaw;              // 0x40 raw sent bytes (D_8011CB58_txrawdata[port])
    u8 rxCount;             // 0x44 bytes received this exchange (0xFF = none yet)
    u8 txCount;             // 0x45 bytes sent this exchange
    u8 step;                // 0x46 command-sequence step: 0 waiting for a pad (curId == 0), 1 start, 2-4 load steps, 0xFE done, 0xFF finished
    u8 entryIndex;          // 0x47 index of the table entry being loaded within the current step (idTable / actInfo / combInfo); reset to 0 between steps
    u8 combBytesLeft;       // 0x48 bytes of the current combination entry still to copy (step 4 of LibPad_recvAtLoadAct_801131E4)
    u8 state;               // 0x49 port state, libpad.h's PadState* values (from the code: PadGetState returns it, but
                            //      FindCTP1 / FindCTP2 as FindPad and Stable as ReqInfo while cmd or lastCmd is
                            //      nonzero, the receive buffer's first byte is not 0, or unk38 is set in a block that
                            //      is not unk10's); the writers: Discon
                            //      when the port info is cleared, FindPad once a pad id is read, FindCTP1 when the
                            //      sequence's step 1 fails a third time or the actuator data needs over 0x80 bytes,
                            //      Stable once the combination lists are loaded
    u8 failCount;           // 0x4A consecutive failed exchanges
    u8 pad4B;               // 0x4B libpad's own state block (MINI3 links Sony's libpad); the linked code never touches
                            //      these bytes by name
    s32 failTotal;          // 0x4C failed exchanges ever (PadInfoMode 100)
    u8 unk50;               // 0x50
    u8 unk51[6];            // 0x51 the command data LibPad_sendAtMainMode_8011363C points cmdData at
    u8 unk57[6];            // 0x57 read by LibPad_getTxByte_80114050
    u8 actAlign[6];         // 0x5D actuator alignment table, 6 bytes, 0xFF = unused
    u8 unk63[0x80];         // 0x63 passed to _padLoadActInfo by LibPad_padRecvAtLoadInfo_80112EE4; libpad's own state
                            //      block; the buffer's address is passed to _padLoadActInfo by
                            //      LibPad_padRecvAtLoadInfo_80112EE4, which fills it
    u8 idCount;             // 0xE3 entries in idTable (PadInfoMode InfoModeIdTable, b < 0)
    u8 curExOffs;           // 0xE4 current mode offset (InfoModeCurExOffs)
    u8 padE5;               // 0xE5 libpad's own state block (MINI3 links Sony's libpad); the linked code never touches
                            //      these bytes by name
    u16 curExId;            // 0xE6 current extended ID (InfoModeCurExID)
    u8 curId;               // 0xE8 current terminal ID (InfoModeCurID)
    u8 actCount;            // 0xE9 actuators (PadInfoAct with act < 0)
    u8 combCount;           // 0xEA combination entries (PadInfoComb with a < 0)
    u8 padEB;               // 0xEB libpad's own state block (MINI3 links Sony's libpad); the linked code never touches
                            //      these bytes by name
    u8 *combSize;           // 0xEC bytes the combination lists need
} PadPort;

// defined elsewhere; declared here for the prototypes below
struct Pad;

#ifndef DECLARES_PadSetActAlign_80112174
extern void PadSetActAlign_80112174(int port, int data);
#endif
#ifndef DECLARES_PadSetMainMode_801121AC
extern void PadSetMainMode_801121AC(s32 socket, s32 offs, s32 lock);
#endif
extern void PadSetAct_801121F4(s32 port, s32 data, s32 len);
extern void LibPad_padStartCom_80112570(void);
extern s32 LibPad_padInitSioMode_80112680(PadPort *p);
#ifndef DECLARES_LibPad_padSetAct_80112E44
extern void LibPad_padSetAct_80112E44(PadPort *obj, u8 *data, u8 len);
#endif
extern s32 LibPad_padRecvAtLoadInfo_80112EE4(struct Pad *p);
#ifndef DECLARES_LibPad_padGetActSize_80113030
extern u8 *LibPad_padGetActSize_80113030(PadPort *p);
#endif
extern s32 LibPad_padSetActAlign_80113458(PadPort *p, u8 *data);
extern void LibPad_padCmdParaMode_801136F0(PadPort *p, s8 mode);
#ifndef DECLARES_LibPad_cmdPadInfo_80113710
extern void LibPad_cmdPadInfo_80113710(PadPort *p);
#endif
#ifndef DECLARES_LibPad_cmdGetType_80113724
extern void LibPad_cmdGetType_80113724(PadPort *p, s8 val);
#endif
#ifndef DECLARES_LibPad_cmdActInfo_80113744
extern void LibPad_cmdActInfo_80113744(PadPort *port, s8 data);
#endif
#ifndef DECLARES_LibPad_cmdCombList_80113764
extern void LibPad_cmdCombList_80113764(PadPort *port, s8 data);
#endif
extern void LibPad_clrInfo_80113EE4(PadPort *p);
extern void LibPad_dirClrCmdNo_80114040(PadPort *p);
extern s32 LibPad_getTxByte_80114050(PadPort *p);
extern s32 LibPad_ptr2Port_80114388(PadPort *p);
extern s32 LibPad_dirSendAuto_80114418(PadPort *p);
extern void LibPad_dirRecvAuto_801144EC(PadPort *p);
extern s32 LibPad_dirChkEngCmd_8011482C(PadPort *port);

// src/minigames/banana/psyq/LibPad_padWaitRXready_80112DF8.c
extern void LibPad_padWaitRXready_80112DF8(void);

// src/minigames/banana/psyq/LibPad_port2PadInfo_801143C0.c
extern u8 *LibPad_port2PadInfo_801143C0(s32 port);

// src/minigames/banana/psyq/PadStartCom_80111DB4.c
extern void PadStartCom_80111DB4(void);

// src/minigames/banana/psyq/LibPad_cmdNext_80113784.c
extern void LibPad_cmdNext_80113784(PadPort *p);

// src/minigames/banana/psyq/PadGetState_80111E40.c
extern s32 PadGetState_80111E40(s32 port);

// src/minigames/banana/psyq/LibPad_padInitDirSeq_801143E4.c
extern void LibPad_padInitDirSeq_801143E4(void);

// src/minigames/banana/psyq/PadStopCom_80111DD4.c
extern void PadStopCom_80111DD4(void);

// src/minigames/banana/psyq/LibPad_isVsync_80112388.c
extern s32 LibPad_isVsync_80112388(void);

// src/minigames/banana/psyq/LibPad_padStopCom_8011263C.c
extern void LibPad_padStopCom_8011263C(void);

// src/minigames/banana/psyq/LibPad_execIntState_80112894.c
extern void LibPad_execIntState_80112894(s32 port);

// src/minigames/banana/psyq/LibPad_padSioRW_8011295C.c
extern s32 LibPad_padSioRW_8011295C(PadPort *p, s32 c);

// src/minigames/banana/psyq/LibPad_padSioRW2_80112B34.c
extern s32 LibPad_padSioRW2_80112B34(PadPort *p, s32 out);

// src/minigames/banana/psyq/LibPad_padSetVsyncParam_8011235C.c
extern void LibPad_padSetVsyncParam_8011235C(void);

// src/minigames/banana/psyq/LibPad_intPad_801123F0.c
extern s32 LibPad_intPad_801123F0(void);

// src/minigames/banana/psyq/LibPad_padSendAtLoadInfo_80112E60.c
extern void LibPad_padSendAtLoadInfo_80112E60(PadPort *p);

// src/minigames/banana/psyq/PadInitDirect_80113D84.c
extern void PadInitDirect_80113D84(u8 *buf0, u8 *buf1);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
#ifndef DECLARES_D_80118C00_padFuncNextPort
extern void (*D_80118C00_padFuncNextPort)(s32);
#endif
extern void (*D_80118C04_padFuncClrInfo)();
#ifndef DECLARES_D_80118C08_padFuncGetTxd
extern s32 (*D_80118C08_padFuncGetTxd)(PadPort *, s32);
#endif
extern s32 (*D_80118C0C_padFuncCurrLimit)();
#ifndef DECLARES_D_80118C14_padFuncPort2Info
extern PadPort *(*D_80118C14_padFuncPort2Info)();
#endif
extern s32 (*D_80118C18_padFuncSendAuto)();
extern s32 (*D_80118C1C_padFuncChkEng)(PadPort *);
#ifndef DECLARES_D_80118C20_padFuncRecvAuto
extern void *D_80118C20_padFuncRecvAuto;
#endif
#ifndef DECLARES_D_80118C24_padFuncClrCmdNo
extern void *D_80118C24_padFuncClrCmdNo;
#endif
#ifndef DECLARES_D_80118C34_padPorts
extern PadPort *D_80118C34_padPorts;
#endif
#ifndef DECLARES_D_80118C38_padIntExec
extern s32 D_80118C38_padIntExec;
#endif
extern s32 D_80118C40_padSioChan;
extern s32 D_80118C44_padSioState;
extern s32 D_80118C4C_padModeMtap;
extern s32 D_80118C50_padChanStart;
extern s32 D_80118C54_padChanStop;
extern s32 D_80118C58_padFixResult[];
#ifndef DECLARES_D_80118C60_intrStat
extern volatile s32 *D_80118C60_intrStat;
#endif
#ifndef DECLARES_D_80118C64_sioRegs
extern SioRegs *D_80118C64_sioRegs;
#endif
extern s32 D_80118C68_padVsyncFlag;
extern s32 D_80118C78_sioBytesLeft;
extern s32 D_80118C80_sendAuto;
#ifndef DECLARES_D_8011CAE0_vsyncParam
extern u8 D_8011CAE0_vsyncParam[];
#endif
extern s32 D_8011CAF0_padRestPeriod[];
#ifndef DECLARES_D_8011CBA0_padPortBufs
extern PadPort D_8011CBA0_padPortBufs[];
#endif
extern s32 D_8011CD80_sioTimerStart;
extern s32 D_8011CD84_sioTimeout;

// Psy-Q internals the library's functions call (no Sony header declares them; the types are the callers').
extern void ChangeClearRCnt(s32, s32);
extern void SysDeqIntRP(s32, void *);
extern s32 _padClrIntSio0(void);
extern s32 chkRC2wait(void);
extern void setRC2wait(s32);

#endif // MINI3_LIBPAD_H
