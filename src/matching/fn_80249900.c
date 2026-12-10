typedef unsigned char u8;
typedef unsigned long size_t;

typedef struct Fn80249900Record {
    u8 id[4];
    u8 suffix[2];
} Fn80249900Record;

typedef struct Fn80249900Context {
    char pad_0[0x10c];
    void *source;
} Fn80249900Context;

extern u8 lbl_80318580[];

int fn_8025C6C4(const void *left, const void *right, size_t count);

int fn_80249900(Fn80249900Context *ctx, Fn80249900Record *record) {
    if (record->id[0] == 0xff) {
        return -4;
    }

    if (ctx->source == lbl_80318580 ||
        (fn_8025C6C4(record, ctx->source, 4) == 0 &&
         fn_8025C6C4(record->suffix, (u8 *)ctx->source + 4, 2) == 0)) {
        return 0;
    }

    return -10;
}
