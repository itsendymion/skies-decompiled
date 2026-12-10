typedef void (*Fn802470C8Callback)(int index, int status);

typedef struct Fn802470C8Context {
    char pad_00[0x80];
    char *base_80;
    char pad_84[0x4];
    char *cursor_88;
    char pad_8c[0x44];
    void *completion_d0;
    char pad_d4[0x4];
    Fn802470C8Callback callback_d8;
    char pad_dc[0x34];
} Fn802470C8Context;

extern Fn802470C8Context lbl_80318360[];

void *memcpy(void *dest, const void *src, unsigned long count);
void fn_802458FC(Fn802470C8Context *context, int status);

void fn_802470C8(int index, int status) {
    Fn802470C8Context *context;
    char *base;
    char *cursor;
    char *upper;
    Fn802470C8Callback callback;

    context = &lbl_80318360[index];

    if (status >= 0) {
        base = context->base_80;
        cursor = base + 0x6000;
        upper = base + 0x8000;

        if (context->cursor_88 == cursor) {
            context->cursor_88 = upper;
            memcpy(upper, cursor, 0x2000);
        } else {
            context->cursor_88 = cursor;
            memcpy(cursor, upper, 0x2000);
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
