typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef int BOOL;

typedef void (*EXICallback)(s32 chan, void *context);
typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback tcCallback;
    EXICallback extCallback;
    volatile u32 state;
    s32 immLen;
    u8 *immBuf;
    u32 dev;
    u32 id;
    s32 idTime;
    s32 items;
    struct { u32 dev; EXICallback callback; } queue[3];
} EXIControl;

extern EXIControl Ecb_8031D648[3];
extern volatile u32 __EXIRegs[15] : 0xCC006800;
extern volatile u16 __OSDeviceCode : 0x800030E6;
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern u32 fn_802323D8(void);

#define EXI_REG(chan, idx) __EXIRegs[(chan) * 5 + (idx)]

static inline void CompleteTransfer(s32 chan)
{
    EXIControl *exi = &Ecb_8031D648[chan];
    u8 *buf;
    u32 data;
    s32 i;
    s32 len;

    if (exi->state & 3) {
        if ((exi->state & 2) && (len = exi->immLen)) {
            buf = exi->immBuf;
            data = EXI_REG(chan, 4);
            for (i = 0; i < len; i++) {
                *buf++ = (u8)((data >> ((3 - i) * 8)) & 0xFF);
            }
        }
        exi->state &= ~3;
    }
}

#pragma scheduling off
BOOL EXISync(s32 chan)
{
    EXIControl *exi = &Ecb_8031D648[chan];
    BOOL rc = 0;
    BOOL enabled;

    while (exi->state & 4) {
        if ((EXI_REG(chan, 3) & 1) == 0) {
            enabled = OSDisableInterrupts();
            if (exi->state & 4) {
                CompleteTransfer(chan);
                if (fn_802323D8() != 0xFF || exi->immLen != 4 ||
                    (EXI_REG(chan, 0) & 0x70) != 0 ||
                    (EXI_REG(chan, 4) != 0x01010000 &&
                     EXI_REG(chan, 4) != 0x05070000 &&
                     EXI_REG(chan, 4) != 0x04220001) ||
                    __OSDeviceCode == 0x8200) {
                    rc = 1;
                }
            }
            OSRestoreInterrupts(enabled);
            break;
        }
    }
    return rc;
}
#pragma scheduling reset
