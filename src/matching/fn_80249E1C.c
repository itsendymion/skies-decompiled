typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef void (*Fn80249E1CCallback)(int index, int status);

typedef struct Fn80249E1CRecord {
    u8 id[4];
    u8 suffix[2];
    char pad_6[2];
    char name[0x20];
    char pad_28[0x10];
    u16 block_count;
    char pad_3a[6];
} Fn80249E1CRecord;

typedef struct Fn80249E1CContext {
    char pad_0[0xc];
    u32 block_size;
    char pad_10[0xa0];
    u16 max_blocks;
    char pad_b2[0xa];
    u16 active_slot;
    u16 field_be;
    void *field_c0;
    char pad_c4[0xc];
    Fn80249E1CCallback callback;
    char pad_d4[0x38];
    void *source;
} Fn80249E1CContext;

typedef struct Fn80249E1COut {
    int index;
    u32 slot;
} Fn80249E1COut;

typedef struct Fn80249E1CDescriptor {
    char pad_0[6];
    u16 max_blocks;
} Fn80249E1CDescriptor;

unsigned long strlen(const char *str);
int fn_80245844(int index, void **out_record);
Fn80249E1CRecord *fn_802474C4(Fn80249E1CContext *ctx);
int fn_8025C6C4(const void *left, const void *right, unsigned long count);
int fn_80249898(Fn80249E1CRecord *record, const char *name);
int fn_802458FC(Fn80249E1CContext *ctx, int status);
Fn80249E1CDescriptor *fn_802470C0(Fn80249E1CContext *ctx);
void fn_8025F0DC(void *dest, const void *src, unsigned long count);
int fn_80247264(int index, u32 block_count, Fn80249E1CCallback callback);
void fn_802448E4(int index, int status);
void fn_80249CEC(int index, int status);

int fn_80249E1C(int index, const char *name, u32 byte_count, Fn80249E1COut *out, Fn80249E1CCallback callback) {
    Fn80249E1CContext *ctx;
    Fn80249E1CDescriptor *desc;
    Fn80249E1CRecord *records;
    Fn80249E1CRecord *record;
    u32 free_slot;
    u32 slot;
    int status;
    Fn80249E1CCallback selected_callback;

    if (strlen(name) > 0x20) {
        return -0xc;
    }

    status = fn_80245844(index, (void **)&ctx);
    if (status < 0) {
        return status;
    }

    if (byte_count == 0 || byte_count % ctx->block_size != 0) {
        return -0x80;
    }

    free_slot = 0xffff;
    records = fn_802474C4(ctx);
    record = records;
    slot = 0;

    while ((u16)slot < 0x7f) {
        if (record->id[0] == 0xff) {
            if ((u16)free_slot == 0xffff) {
                free_slot = slot;
            }
        } else if (fn_8025C6C4(record, ctx->source, 4) == 0 &&
                   fn_8025C6C4(record->suffix, (u8 *)ctx->source + 4, 2) == 0 &&
                   fn_80249898(record, name) != 0) {
            return fn_802458FC(ctx, -7);
        }

        record++;
        slot++;
    }

    if ((u16)free_slot == 0xffff) {
        return fn_802458FC(ctx, -8);
    }

    desc = fn_802470C0(ctx);
    if (ctx->block_size * desc->max_blocks < byte_count) {
        return fn_802458FC(ctx, -9);
    }

    if (callback != 0) {
        selected_callback = callback;
    } else {
        selected_callback = fn_802448E4;
    }
    ctx->callback = selected_callback;

    record = records + (u16)free_slot;
    ctx->active_slot = free_slot;
    record->block_count = byte_count / ctx->block_size;
    fn_8025F0DC(record->name, name, 0x20);

    ctx->field_c0 = out;
    out->index = index;
    out->slot = (u16)free_slot;

    status = fn_80247264(index, byte_count / ctx->block_size, fn_80249CEC);
    if (status < 0) {
        return fn_802458FC(ctx, status);
    }

    return status;
}
