typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef int BOOL;

typedef void (*EXICallback)(s32 chan, void *context);

extern s32 lbl_80347C38;
extern u32 lbl_80347C3C;
extern u32 lbl_80347C40;

extern BOOL EXILock(s32 chan, u32 dev, EXICallback callback);
extern BOOL EXIUnlock(s32 chan);
extern BOOL EXISelect(s32 chan, u32 dev, u32 freq);
extern BOOL EXIDeselect(s32 chan);
extern BOOL EXIImm(s32 chan, void *buf, s32 len, u32 mode, EXICallback callback);
extern BOOL EXISync(s32 chan);

static inline s32 queueLength(void)
{
    u32 cmd;

    if (EXISelect(lbl_80347C38, lbl_80347C3C, 3) == 0) {
        return -1;
    }

    cmd = 0x20010000;
    EXIImm(lbl_80347C38, &cmd, 4, 1, 0);
    EXISync(lbl_80347C38);
    EXIImm(lbl_80347C38, &cmd, 1, 0, 0);
    EXISync(lbl_80347C38);
    EXIDeselect(lbl_80347C38);
    return 0x10 - (cmd >> 24);
}

#pragma scheduling on
s32 fn_80264E80(void *buf, u32 len)
{
    u32 cmd;
    s32 xLen;
    s32 qLen;
    char *ptr;
    s32 error;

    if ((lbl_80347C40 - 0xA5FF0000u) != 0x5A) {
        return 2;
    }

    if (EXILock(lbl_80347C38, lbl_80347C3C, 0) == 0) {
        return 0;
    } else {
        ptr = (char *)buf;
    }

    while ((u32)ptr - (u32)buf < len) {
        if (*(s8 *)ptr == 0xA) {
            *ptr = 0xD;
        }
        ptr++;
    }

    error = 0;
    cmd = 0xA0010000;

    while (len != 0) {
        qLen = queueLength();
        if (qLen < 0) {
            error = 3;
            break;
        }

        if (qLen >= 0xC || qLen >= len) {
            if (EXISelect(lbl_80347C38, lbl_80347C3C, 3) == 0) {
                error = 3;
                break;
            }

            EXIImm(lbl_80347C38, &cmd, 4, 1, 0);
            EXISync(lbl_80347C38);

            while (qLen != 0 && len != 0) {
                if (qLen < 4 && qLen < len) {
                    break;
                }

                xLen = len < 4 ? (s32)len : 4;
                EXIImm(lbl_80347C38, buf, xLen, 1, 0);
                (char *)buf += xLen;
                len -= xLen;
                qLen -= xLen;
                EXISync(lbl_80347C38);
            }
            EXIDeselect(lbl_80347C38);
        }
    }

    EXIUnlock(lbl_80347C38);
    return error;
}
#pragma scheduling reset
