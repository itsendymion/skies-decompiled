typedef unsigned int u32;
typedef int BOOL;

__declspec(section ".sdata") extern u32 lbl_80347ABC;
__declspec(section ".sdata") extern u32 lbl_803468F8;
__declspec(section ".sdata") extern u32 lbl_803468F4;

BOOL OSDisableInterrupts(void);
void OSRestoreInterrupts(BOOL enabled);
u32 SIGetType(int channel);
void fn_80265CB0(int channel, u32 command);
void fn_80265CC4(void);

void fn_80240BF8(int channel, u32 command)
{
    BOOL enabled;
    u32 channel_bit;

    enabled = OSDisableInterrupts();
    channel_bit = 0x80000000U >> channel;
    if ((lbl_80347ABC & channel_bit) &&
        !(SIGetType(channel) & 0x20000000U)) {
        if (lbl_803468F8 < 2 && command == 2) {
            command = 0;
        }

        fn_80265CB0(channel, 0x00400000U | lbl_803468F4 |
                                (command & 3U));
        fn_80265CC4();
    }
    OSRestoreInterrupts(enabled);
}
