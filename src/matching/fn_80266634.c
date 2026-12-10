typedef signed int s32;
typedef unsigned int u32;
typedef int BOOL;

typedef void (*SITypeAndStatusCallback)(s32 chan, u32 type);

extern u32 Type_802FC748[4];
extern SITypeAndStatusCallback lbl_8031D868[4][4];
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL enabled);
extern u32 SIGetType(s32 chan);

u32 fn_80266634(s32 chan, SITypeAndStatusCallback callback)
{
    BOOL enabled;
    u32 type;

    enabled = OSDisableInterrupts();
    type = SIGetType(chan);
    if (Type_802FC748[chan] & 0x80) {
        int i;

        for (i = 0; i < 4; ++i) {
            if (lbl_8031D868[chan][i] == callback) {
                break;
            }
            if (lbl_8031D868[chan][i] == 0) {
                lbl_8031D868[chan][i] = callback;
                break;
            }
        }
    } else {
        callback(chan, type);
    }
    OSRestoreInterrupts(enabled);
    return type;
}
