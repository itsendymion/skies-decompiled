typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef int BOOL;

typedef void (*SICallback)(s32 chan, u32 error, void *context);

typedef struct SIControl {
    s32 chan;
    u32 poll;
    u32 inputBytes;
    void *input;
    SICallback callback;
} SIControl;

typedef struct SIData {
    u8 prefix[0x44];
    SIControl si;
} SIData;

typedef struct SICommBits {
    u32 tcint : 1;
    u32 tcintmsk : 1;
    u32 comerr : 1;
    u32 rdstint : 1;
    u32 rdstintmsk : 1;
    u32 pad0 : 4;
    u32 outlngth : 7;
    u32 pad1 : 1;
    u32 inlngth : 7;
    u32 pad2 : 5;
    u32 channel : 2;
    u32 tstart : 1;
} SICommBits;

typedef union SIComm {
    u32 value;
    SICommBits bits;
} SIComm;

extern SIData lbl_802FC6F0;
extern volatile u32 __SIRegs[64] : 0xCC006400;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);

BOOL fn_80265A28(s32 chan, void *output, u32 outputBytes, void *input,
                 u32 inputBytes, SICallback callback)
{
    BOOL enabled;
    u32 wordCount;
    u32 i;
    u32 status;
    SIComm command;
    SIData *data = &lbl_802FC6F0;

    enabled = OSDisableInterrupts();
    if (data->si.chan != -1) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    status = __SIRegs[14];
    status &= 0x0F000000 >> (8 * chan);
    __SIRegs[14] = status;

    data->si.chan = chan;
    data->si.callback = callback;
    data->si.inputBytes = inputBytes;
    data->si.input = input;

    wordCount = (outputBytes + 3) / 4;
    for (i = 0; i < wordCount; ++i) {
        __SIRegs[32 + i] = ((u32 *)output)[i];
    }

    command.value = __SIRegs[13];
    command.bits.tcint = 1;
    command.bits.tcintmsk = callback ? 1 : 0;
    command.bits.outlngth = (outputBytes == 0x80) ? 0 : outputBytes;
    command.bits.inlngth = (inputBytes == 0x80) ? 0 : inputBytes;
    command.bits.channel = chan;
    command.bits.tstart = 1;
    __SIRegs[13] = command.value;

    OSRestoreInterrupts(enabled);
    return 1;
}
