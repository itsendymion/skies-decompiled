typedef unsigned char u8;
typedef int s32;

typedef void (*Callback)(s32, s32);

extern u8 lbl_80318360[];

s32 fn_80263E80(s32 channel);

void fn_80244BB4(s32 channel) {
    u8* record = lbl_80318360 + channel * 0x110;
    Callback callback = *(Callback*)(record + 0xDC);
    s32 callback_result;

    if (callback != 0) {
        *(Callback*)(record + 0xDC) = 0;
        if (fn_80263E80(channel) != 0) {
            callback_result = 1;
        } else {
            callback_result = -3;
        }
        callback(channel, callback_result);
    }
}
