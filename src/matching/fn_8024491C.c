typedef unsigned char u8;
typedef void (*Callback)(int, int);

extern u8 lbl_80318360[];

void fn_80263C90(int index, int value);
void fn_802327A8(void* arg0);

void fn_8024491C(int index) {
    u8* record = lbl_80318360 + index * 0x110;
    Callback callback;

    if (*(int*)(record + 0x0) != 0) {
        *(int*)(record + 0x0) = 0;
        fn_80263C90(index, 0);
        fn_802327A8(record + 0xE0);

        callback = *(Callback*)(record + 0xCC);
        if (callback != 0) {
            *(Callback*)(record + 0xCC) = 0;
            callback(index, -3);
        }

        if (*(int*)(record + 0x4) != -1) {
            *(int*)(record + 0x4) = -3;
        }

        callback = *(Callback*)(record + 0xC4);
        if (callback != 0 && *(int*)(record + 0x24) >= 7) {
            *(Callback*)(record + 0xC4) = 0;
            callback(index, -3);
        }
    }
}
