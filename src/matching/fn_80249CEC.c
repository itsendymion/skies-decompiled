typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef void (*Fn80249CECCallback)(int index, int status);

typedef struct Fn80249CECRecord {
    u8 id[4];
    u8 suffix[2];
    char pad_6[1];
    u8 byte_7;
    char pad_8[0x20];
    u32 timestamp;
    u32 field_2c;
    u16 field_30;
    u16 flags;
    u8 byte_34;
    u8 byte_35;
    u16 field_36;
    char pad_38[4];
    u32 field_3c;
} Fn80249CECRecord;

typedef struct Fn80249CECContext {
    char pad_0[0xbc];
    u16 active_slot;
    u16 field_be;
    void *field_c0;
    char pad_c4[0xc];
    Fn80249CECCallback callback;
    char pad_d4[0x38];
    void *source;
} Fn80249CECContext;

extern Fn80249CECContext lbl_80318360[];

void *memcpy(void *dest, const void *src, unsigned long count);
Fn80249CECRecord *fn_802474C4(Fn80249CECContext *ctx);
int fn_80247664(int index, Fn80249CECCallback callback);
void fn_802458FC(Fn80249CECContext *ctx, int status);
u64 OSGetTime(void);
u64 fn_8025A41C(u64 time, u64 divisor);

void fn_80249CEC(int index, int status) {
    Fn80249CECContext *ctx = &lbl_80318360[index];
    Fn80249CECRecord *record;
    Fn80249CECCallback callback = ctx->callback;
    u32 bus_clock;

    ctx->callback = 0;

    if (status >= 0) {
        record = fn_802474C4(ctx) + ctx->active_slot;

        memcpy(record, ctx->source, 4);
        memcpy(&record->suffix, (u8 *)ctx->source + 4, 2);

        record->byte_34 = 4;
        record->byte_35 = 0;
        record->field_36 = ctx->field_be;
        record->byte_7 = 0;
        record->field_2c = -1;
        record->field_30 = 0;
        record->flags = 0;
        record->field_3c = -1;
        record->flags = (record->flags & ~3) | 1;

        ((u32 *)ctx->field_c0)[2] = 0;
        *(u16 *)((u8 *)ctx->field_c0 + 0x10) = record->field_36;

        bus_clock = *(u32 *)0x800000F8 >> 2;
        record->timestamp = (u32)fn_8025A41C(OSGetTime(), bus_clock);

        status = fn_80247664(index, callback);
        if (status >= 0) {
            return;
        }
    }

    fn_802458FC(ctx, status);

    if (callback != 0) {
        callback(index, status);
    }
}
