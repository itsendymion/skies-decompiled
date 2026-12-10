typedef void (*Fn802474CCCallback)(int index, int status);

typedef struct Fn802474CCContext {
    char pad_00[0x80];
    char *base_80;
    char *cursor_84;
    char pad_88[0x48];
    void *completion_d0;
    char pad_d4[0x4];
    Fn802474CCCallback callback_d8;
    char pad_dc[0x34];
} Fn802474CCContext;

extern Fn802474CCContext lbl_80318360[];

void *memcpy(void *dest, const void *src, unsigned long count);
void fn_802458FC(Fn802474CCContext *context, int status);

void fn_802474CC(int index, int status) {
    Fn802474CCContext *context;
    char *base;
    char *cursor;
    char *upper;
    Fn802474CCCallback callback;

    context = &lbl_80318360[index];

    if (status >= 0) {
        base = context->base_80;
        cursor = base + 0x2000;
        upper = base + 0x4000;

        if (context->cursor_84 == cursor) {
            context->cursor_84 = upper;
            memcpy(upper, cursor, 0x2000);
        } else {
            context->cursor_84 = cursor;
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
