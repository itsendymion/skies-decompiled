typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct SIPacket {
    u8 storage[0x20];
} SIPacket;

typedef struct SIBss {
    SIPacket packet[4];
} SIBss;

typedef struct SIControl {
    s32 chan;
    u32 poll;
    u32 inputBytes;
    void *input;
    void *callback;
} SIControl;

extern SIBss Packet_8031D708;
extern SIControl Si_802FC734;
extern volatile u32 __SIRegs[64] : 0xCC006400;
extern char *__SIVersion;
extern void OSRegisterVersion(char *version);
extern void SISetSamplingRate(u32 rate);
extern void SIInterruptHandler(s32 interrupt, void *context);
extern void *__OSSetInterruptHandler(s32 interrupt, void *handler);
extern u32 __OSUnmaskInterrupts(u32 mask);
extern u32 SIGetType(s32 chan);

#pragma opt_propagation off
void SIInit(void)
{
    SIBss *storage = &Packet_8031D708;

    OSRegisterVersion(__SIVersion);
    *(s32 *)&storage->packet[3] = -1;
    *(s32 *)&storage->packet[2] = -1;
    *(s32 *)&storage->packet[1] = -1;
    *(s32 *)&storage->packet[0] = -1;

    Si_802FC734.poll = 0;
    SISetSamplingRate(0);

    while (__SIRegs[13] & 1) {
    }

    __SIRegs[13] = 0x80000000;
    __OSSetInterruptHandler(0x14, SIInterruptHandler);
    __OSUnmaskInterrupts(0x800);

    SIGetType(0);
    SIGetType(1);
    SIGetType(2);
    SIGetType(3);
}
#pragma opt_propagation reset
