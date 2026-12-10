typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef int BOOL;

typedef void (*EXICallback)(s32 chan, void *context);

extern BOOL EXIImm(s32 chan, void *buf, s32 len, u32 mode,
                   EXICallback callback);
extern BOOL EXISync(s32 chan);

#pragma scheduling off
BOOL fn_80263884(s32 chan, void *buf, s32 len, u32 mode)
{
    s32 xLen;

    while (len) {
        xLen = (len < 4) ? len : 4;
        if (!EXIImm(chan, buf, xLen, mode, 0)) {
            return 0;
        }
        if (!EXISync(chan)) {
            return 0;
        }
        buf = (u8 *)buf + xLen;
        len -= xLen;
    }
    return 1;
}
#pragma scheduling reset
