typedef unsigned char u8;
typedef unsigned int u32;

typedef struct OSSramEx {
    u8 flashID[2][12];
    u32 wirelessKeyboardID;
    unsigned short wirelessPadID[4];
    u8 dvdErrorCode;
} OSSramEx;

extern u32 ErrorCode2Num_8023D558(u32 errorCode);
extern OSSramEx *__OSLockSramEx(void);
extern int __OSUnlockSramEx(int commit);

static inline u8 Convert(u32 error)
{
    u32 statusCode;
    u32 errorCode;
    u32 errorNum;

    if (error == 0x01234567) {
        return 255;
    }
    if (error == 0x01234568) {
        return 254;
    }

    statusCode = error >> 24;
    errorCode = error & 0x00FFFFFF;
    errorNum = ErrorCode2Num_8023D558(errorCode);
    if (statusCode >= 6) {
        statusCode = 6;
    }

    return statusCode * 30 + (u8)errorNum;
}

void __DVDStoreErrorCode(u32 error)
{
    u8 num = Convert(error);

    __OSLockSramEx()->dvdErrorCode = num;
    __OSUnlockSramEx(1);
}
