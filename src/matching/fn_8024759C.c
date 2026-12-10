typedef void (*Fn8024759CCallback)(int index, int status);

typedef struct Fn8024759CContext {
    char pad_00[0x0C];
    int block_count_0c;
    char pad_10[0x70];
    char *base_80;
    char *cursor_84;
    char pad_88[0x48];
    void *completion_d0;
    char pad_d4[0x4];
    Fn8024759CCallback callback_d8;
    char pad_dc[0x34];
} Fn8024759CContext;

extern unsigned char lbl_80318360[];

int fn_80247044(int index, int offset, int size, char *cursor, void (*callback)(int, int));
void fn_802474CC(int index, int status);
void fn_802458FC(Fn8024759CContext *context, int status);

void fn_8024759C(int index, int status) {
    Fn8024759CContext *context;
    Fn8024759CCallback callback;
    char *cursor;
    char *cursor_arg;
    char *base;
    unsigned int block_index;
    int offset;
    int size;

    context = (Fn8024759CContext *)(lbl_80318360 + index * 0x110);

    if (status >= 0) {
        cursor = context->cursor_84;
        base = context->base_80;
        block_index = ((unsigned int)(cursor - base) >> 13);
        offset = context->block_count_0c * block_index;
        size = 0x2000;
        cursor_arg = cursor;
        status = fn_80247044(
            index,
            offset,
            size,
            cursor_arg,
            fn_802474CC
        );

        if (status >= 0) {
            return;
        }
    }

    if (context->completion_d0 == 0) {
        fn_802458FC(context, status);
    }

    callback = context->callback_d8;
    if (callback != 0) {
        context->callback_d8 = 0;
        callback(index, status);
    }
}
