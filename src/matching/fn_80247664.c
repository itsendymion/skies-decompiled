typedef unsigned char u8;

typedef void (*Fn80247664Callback)(int index, int status);

typedef struct Fn80247664Context {
    int active_00;
    char pad_04[0x8];
    int block_count_0c;
    char pad_10[0x70];
    u8 *base_80;
    u8 *cursor_84;
    char pad_88[0x50];
    Fn80247664Callback callback_d8;
    char pad_dc[0x34];
} Fn80247664Context;

typedef struct Fn80247664Lifetimes {
    u8 *cursor;
    Fn80247664Context *context;
} Fn80247664Lifetimes;

extern u8 lbl_80318360[];

void fn_80247728(u8 *cursor, int size, u8 *sum, u8 *inverse_sum);
void fn_80232E94(u8 *cursor, int size);
int fn_80245678(int index, int offset, Fn80247664Callback callback);
void fn_8024759C(int index, int status);

int fn_80247664(int index, Fn80247664Callback callback) {
    Fn80247664Lifetimes live;
    u8 *checksum;

    live.context = (Fn80247664Context *)(lbl_80318360 + index * 0x110);
    if (live.context->active_00 == 0) {
        return -3;
    }

    live.cursor = live.context->cursor_84;
    (*(short *)(live.cursor + 0x1FFA))++;
    checksum = live.cursor + 0x1FC0;
    fn_80247728(live.cursor, 0x1FFC, checksum + 0x3C, checksum + 0x3E);
    fn_80232E94(live.cursor, 0x2000);

    live.context->callback_d8 = callback;
    return fn_80245678(
        index,
        live.context->block_count_0c *
            ((unsigned int)(live.cursor - live.context->base_80) >> 13),
        fn_8024759C
    );
}
